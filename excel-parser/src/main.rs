use calamine::{open_workbook_auto, Data, DataType, Reader};
use quick_xml::events::{BytesStart, Event};
use quick_xml::Reader as XmlReader;
use serde::{Deserialize, Serialize};
use std::fs::{self, File};
use std::io::{self, Read, Write};
use std::path::{Path, PathBuf};
use zip::ZipArchive;

const SCHEMA_VERSION: u32 = 1;
const MAX_REQUEST_BYTES: u64 = 1024 * 1024;
const MAX_INPUT_BYTES: u64 = 50 * 1024 * 1024;
const MAX_ARCHIVE_ENTRIES: usize = 4096;
const MAX_ARCHIVE_UNCOMPRESSED_BYTES: u64 = 256 * 1024 * 1024;
const MAX_XML_ENTRY_BYTES: u64 = 64 * 1024 * 1024;
const MAX_SHEETS: usize = 64;
const MAX_ROWS: u32 = 200_000;
const MAX_COLUMNS: u32 = 512;
const MAX_RANGE_CELLS: u64 = 2_000_000;
const MAX_NON_EMPTY_CELLS: usize = 500_000;
const MAX_CELL_TEXT_BYTES: usize = 256 * 1024;
const OLE_COMPOUND_SIGNATURE: [u8; 8] = [0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1];

#[derive(Deserialize)]
#[serde(rename_all = "camelCase")]
struct ParseRequest {
    schema_version: u32,
    request_id: String,
    path: String,
    #[serde(default)]
    include_presentation: bool,
    #[serde(default)]
    payslip_rows: bool,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct ParseResponse {
    schema_version: u32,
    request_id: String,
    status: &'static str,
    #[serde(skip_serializing_if = "Option::is_none")]
    workbook: Option<WorkbookResponse>,
    #[serde(skip_serializing_if = "Option::is_none")]
    error: Option<ErrorResponse>,
}

#[derive(Serialize)]
struct WorkbookResponse {
    sheets: Vec<SheetResponse>,
}

#[derive(Serialize)]
#[serde(rename_all = "camelCase")]
struct SheetResponse {
    name: String,
    last_row: u32,
    last_column: u32,
    cells: Vec<CellResponse>,
    #[serde(skip_serializing_if = "Option::is_none")]
    payslip_rows: Option<Vec<Vec<PayslipValue>>>,
    #[serde(skip_serializing_if = "Option::is_none")]
    presentation: Option<serde_json::Value>,
}

#[derive(Serialize)]
#[serde(untagged)]
enum PayslipValue {
    Empty,
    Number(f64),
    Text(String),
    Boolean(bool),
}

#[derive(Serialize)]
struct CellResponse {
    row: u32,
    column: u32,
    #[serde(rename = "type")]
    cell_type: &'static str,
    #[serde(skip_serializing_if = "Option::is_none")]
    text: Option<String>,
    #[serde(skip_serializing_if = "Option::is_none")]
    number: Option<f64>,
    #[serde(skip_serializing_if = "Option::is_none")]
    boolean: Option<bool>,
}

#[derive(Serialize)]
struct ErrorResponse {
    code: &'static str,
    message: String,
}

#[derive(Debug)]
struct ParserError {
    code: &'static str,
    message: String,
}

impl ParserError {
    fn new(code: &'static str, message: impl Into<String>) -> Self {
        Self {
            code,
            message: message.into(),
        }
    }
}

fn main() {
    let response = handle_stdin();
    let mut stdout = io::stdout().lock();
    if serde_json::to_writer(&mut stdout, &response).is_err() || stdout.write_all(b"\n").is_err() {
        std::process::exit(2);
    }
}

fn handle_stdin() -> ParseResponse {
    let mut input = String::new();
    let request_read = io::stdin()
        .lock()
        .take(MAX_REQUEST_BYTES + 1)
        .read_to_string(&mut input);
    if request_read.is_err() || input.len() as u64 > MAX_REQUEST_BYTES {
        return error_response(
            String::new(),
            ParserError::new("INVALID_REQUEST", "解析请求过大或无法读取"),
        );
    }

    let request_text = input.trim_start_matches('\u{feff}').trim();
    let request: ParseRequest = match serde_json::from_str(request_text) {
        Ok(request) => request,
        Err(_) => {
            return error_response(
                String::new(),
                ParserError::new("INVALID_REQUEST", "解析请求不符合 JSON 契约"),
            )
        }
    };

    let request_id = request.request_id.clone();
    match parse_request(request) {
        Ok(workbook) => ParseResponse {
            schema_version: SCHEMA_VERSION,
            request_id,
            status: "ok",
            workbook: Some(workbook),
            error: None,
        },
        Err(error) => error_response(request_id, error),
    }
}

fn error_response(request_id: String, error: ParserError) -> ParseResponse {
    ParseResponse {
        schema_version: SCHEMA_VERSION,
        request_id,
        status: "error",
        workbook: None,
        error: Some(ErrorResponse {
            code: error.code,
            message: error.message,
        }),
    }
}

fn parse_request(request: ParseRequest) -> Result<WorkbookResponse, ParserError> {
    if request.schema_version != SCHEMA_VERSION {
        return Err(ParserError::new(
            "UNSUPPORTED_SCHEMA",
            format!("不支持的解析契约版本：{}", request.schema_version),
        ));
    }
    if request.request_id.is_empty() || request.request_id.len() > 128 {
        return Err(ParserError::new("INVALID_REQUEST", "requestId 不合法"));
    }

    let path = PathBuf::from(&request.path);
    validate_file(&path)?;
    preflight_ooxml(&path)?;
    parse_workbook_mode(&path, request.include_presentation, request.payslip_rows)
}

fn validate_file(path: &Path) -> Result<(), ParserError> {
    let metadata = fs::metadata(path)
        .map_err(|_| ParserError::new("FILE_NOT_FOUND", "找不到待解析的文件"))?;
    if !metadata.is_file() {
        return Err(ParserError::new("FILE_NOT_FOUND", "待解析路径不是文件"));
    }
    if metadata.len() == 0 {
        return Err(ParserError::new("INVALID_WORKBOOK", "工作簿内容为空"));
    }
    if metadata.len() > MAX_INPUT_BYTES {
        return Err(ParserError::new(
            "RESOURCE_LIMIT",
            "工作簿超过 50 MB 首版解析上限",
        ));
    }

    let extension = path
        .extension()
        .and_then(|value| value.to_str())
        .unwrap_or_default()
        .to_ascii_lowercase();
    if extension != "xls" && extension != "xlsx" {
        return Err(ParserError::new(
            "UNSUPPORTED_FORMAT",
            "当前 Excel 解析器仅支持 XLS/XLSX",
        ));
    }
    Ok(())
}

fn preflight_ooxml(path: &Path) -> Result<(), ParserError> {
    if path
        .extension()
        .and_then(|value| value.to_str())
        .map(|value| value.eq_ignore_ascii_case("xlsx"))
        != Some(true)
    {
        return Ok(());
    }

    let mut signature_file = File::open(path)
        .map_err(|_| ParserError::new("INVALID_WORKBOOK", "无法读取 OOXML 工作簿"))?;
    let mut signature = [0_u8; 8];
    if signature_file.read_exact(&mut signature).is_ok() && signature == OLE_COMPOUND_SIGNATURE {
        return Err(ParserError::new(
            "ENCRYPTED_WORKBOOK",
            "检测到加密的 Excel 工作簿，请先在记账软件或 Excel 中取消打开密码",
        ));
    }

    let file = File::open(path)
        .map_err(|_| ParserError::new("INVALID_WORKBOOK", "无法读取 OOXML 工作簿"))?;
    let mut archive = ZipArchive::new(file)
        .map_err(|_| ParserError::new("INVALID_WORKBOOK", "XLSX 压缩包结构无效"))?;
    if archive.len() > MAX_ARCHIVE_ENTRIES {
        return Err(ParserError::new("RESOURCE_LIMIT", "XLSX 内部文件数量超过上限"));
    }

    let mut total_uncompressed = 0_u64;
    let mut worksheet_count = 0_usize;
    for index in 0..archive.len() {
        let mut entry = archive
            .by_index(index)
            .map_err(|_| ParserError::new("INVALID_WORKBOOK", "XLSX 内部文件无法读取"))?;
        total_uncompressed = total_uncompressed
            .checked_add(entry.size())
            .ok_or_else(|| ParserError::new("RESOURCE_LIMIT", "XLSX 解压大小溢出"))?;
        if total_uncompressed > MAX_ARCHIVE_UNCOMPRESSED_BYTES {
            return Err(ParserError::new("RESOURCE_LIMIT", "XLSX 解压后内容超过上限"));
        }

        let name = entry.name().replace('\\', "/");
        let is_worksheet = name.starts_with("xl/worksheets/") && name.ends_with(".xml");
        let is_shared_strings = name == "xl/sharedStrings.xml";
        if !is_worksheet && !is_shared_strings {
            continue;
        }
        if entry.size() > MAX_XML_ENTRY_BYTES {
            return Err(ParserError::new("RESOURCE_LIMIT", "XLSX XML 内容超过上限"));
        }

        let mut xml = Vec::with_capacity(entry.size() as usize);
        entry
            .read_to_end(&mut xml)
            .map_err(|_| ParserError::new("INVALID_WORKBOOK", "XLSX XML 内容无法读取"))?;
        if is_worksheet {
            worksheet_count += 1;
            if worksheet_count > MAX_SHEETS {
                return Err(ParserError::new("RESOURCE_LIMIT", "工作表数量超过上限"));
            }
            preflight_worksheet_xml(&xml)?;
        } else {
            preflight_shared_strings_xml(&xml)?;
        }
    }
    Ok(())
}

fn preflight_worksheet_xml(xml: &[u8]) -> Result<(), ParserError> {
    let mut reader = XmlReader::from_reader(xml);
    reader.config_mut().trim_text(false);
    let mut max_row = 0_u32;
    let mut max_column = 0_u32;
    let mut min_row = u32::MAX;
    let mut min_column = u32::MAX;
    let mut non_empty_cells = 0_usize;

    loop {
        match reader.read_event() {
            Ok(Event::Start(event)) | Ok(Event::Empty(event)) => {
                let local_name = event.local_name();
                if local_name.as_ref() == b"c" {
                    if let Some(reference) = raw_attribute(&event, b"r") {
                        let (row, column) = parse_cell_reference(&reference)?;
                        min_row = min_row.min(row);
                        min_column = min_column.min(column);
                        max_row = max_row.max(row);
                        max_column = max_column.max(column);
                        non_empty_cells += 1;
                        if non_empty_cells > MAX_NON_EMPTY_CELLS {
                            return Err(ParserError::new("RESOURCE_LIMIT", "工作表非空单元格超过上限"));
                        }
                    }
                } else if local_name.as_ref() == b"dimension" {
                    if let Some(reference) = raw_attribute(&event, b"ref") {
                        let end = reference
                            .rsplit(|byte| *byte == b':')
                            .next()
                            .unwrap_or(&reference);
                        let (row, column) = parse_cell_reference(end)?;
                        enforce_dimensions(row, column, 1)?;
                    }
                }
            }
            Ok(Event::Eof) => break,
            Err(_) => return Err(ParserError::new("INVALID_WORKBOOK", "工作表 XML 无效")),
            _ => {}
        }
    }

    if max_row > 0 && max_column > 0 {
        let height = u64::from(max_row - min_row + 1);
        let width = u64::from(max_column - min_column + 1);
        enforce_dimensions(max_row, max_column, height.saturating_mul(width))?;
    }
    Ok(())
}

fn preflight_shared_strings_xml(xml: &[u8]) -> Result<(), ParserError> {
    let mut reader = XmlReader::from_reader(xml);
    loop {
        match reader.read_event() {
            Ok(Event::Start(event)) | Ok(Event::Empty(event)) => {
                if event.local_name().as_ref() == b"sst" {
                    for name in [b"count".as_slice(), b"uniqueCount".as_slice()] {
                        if let Some(raw) = raw_attribute(&event, name) {
                            let value = parse_ascii_u64(&raw).ok_or_else(|| {
                                ParserError::new("INVALID_WORKBOOK", "sharedStrings 计数无效")
                            })?;
                            if value > MAX_NON_EMPTY_CELLS as u64 {
                                return Err(ParserError::new(
                                    "RESOURCE_LIMIT",
                                    "共享字符串数量超过上限",
                                ));
                            }
                        }
                    }
                    return Ok(());
                }
            }
            Ok(Event::Eof) => return Ok(()),
            Err(_) => return Err(ParserError::new("INVALID_WORKBOOK", "sharedStrings XML 无效")),
            _ => {}
        }
    }
}

fn raw_attribute(event: &BytesStart<'_>, key: &[u8]) -> Option<Vec<u8>> {
    event
        .attributes()
        .with_checks(false)
        .flatten()
        .find(|attribute| attribute.key.local_name().as_ref() == key)
        .map(|attribute| attribute.value.into_owned())
}

fn parse_cell_reference(reference: &[u8]) -> Result<(u32, u32), ParserError> {
    let reference = reference
        .rsplit(|byte| *byte == b'!')
        .next()
        .unwrap_or(reference);
    let mut column = 0_u32;
    let mut row = 0_u32;
    let mut saw_column = false;
    let mut saw_row = false;
    for byte in reference {
        match byte {
            b'$' => {}
            b'A'..=b'Z' | b'a'..=b'z' if !saw_row => {
                saw_column = true;
                let upper = byte.to_ascii_uppercase();
                column = column
                    .checked_mul(26)
                    .and_then(|value| value.checked_add(u32::from(upper - b'A' + 1)))
                    .ok_or_else(|| ParserError::new("RESOURCE_LIMIT", "单元格列号溢出"))?;
            }
            b'0'..=b'9' if saw_column => {
                saw_row = true;
                row = row
                    .checked_mul(10)
                    .and_then(|value| value.checked_add(u32::from(byte - b'0')))
                    .ok_or_else(|| ParserError::new("RESOURCE_LIMIT", "单元格行号溢出"))?;
            }
            _ => return Err(ParserError::new("INVALID_WORKBOOK", "单元格引用无效")),
        }
    }
    if !saw_column || !saw_row || row == 0 || column == 0 {
        return Err(ParserError::new("INVALID_WORKBOOK", "单元格引用无效"));
    }
    Ok((row, column))
}

fn parse_ascii_u64(value: &[u8]) -> Option<u64> {
    let mut result = 0_u64;
    if value.is_empty() {
        return None;
    }
    for byte in value {
        if !byte.is_ascii_digit() {
            return None;
        }
        result = result
            .checked_mul(10)?
            .checked_add(u64::from(byte - b'0'))?;
    }
    Some(result)
}

fn enforce_dimensions(row: u32, column: u32, range_cells: u64) -> Result<(), ParserError> {
    if row > MAX_ROWS || column > MAX_COLUMNS || range_cells > MAX_RANGE_CELLS {
        return Err(ParserError::new(
            "RESOURCE_LIMIT",
            "工作表行列范围超过财务报表解析上限",
        ));
    }
    Ok(())
}

#[cfg(test)]
fn parse_workbook(path: &Path) -> Result<WorkbookResponse, ParserError> {
    parse_workbook_mode(path, false, false)
}

fn parse_workbook_mode(path: &Path, include_presentation: bool, payslip_rows: bool) -> Result<WorkbookResponse, ParserError> {
    let mut workbook = open_workbook_auto(path)
        .map_err(|_| ParserError::new("INVALID_WORKBOOK", "无法识别或打开 Excel 工作簿"))?;
    let sheet_names = workbook.sheet_names();
    let sheet_metadata = workbook.sheets_metadata().to_vec();
    if sheet_names.is_empty() {
        return Err(ParserError::new("INVALID_WORKBOOK", "工作簿不包含工作表"));
    }
    if sheet_names.len() > MAX_SHEETS {
        return Err(ParserError::new("RESOURCE_LIMIT", "工作表数量超过上限"));
    }

    let compact_payroll = payslip_rows && !include_presentation && sheet_names.len() == 1;
    let mut sheets = Vec::with_capacity(sheet_names.len());
    let mut total_cells = 0_usize;
    for name in sheet_names {
        let range = workbook
            .worksheet_range(&name)
            .map_err(|_| ParserError::new("INVALID_WORKBOOK", "工作表内容无法读取"))?;
        let start = range.start().unwrap_or((0, 0));
        let end = range.end();
        if compact_payroll && start == (0, 0) && matches!(end, Some((r, c)) if r <= 1000 && c < 200) {
            if let Some(rows) = compact_payslip_rows(&range) {
                sheets.push(SheetResponse { name, last_row: range.height() as u32, last_column: range.width() as u32,
                    cells: Vec::new(), payslip_rows: Some(rows), presentation: None });
                continue;
            }
        }
        let mut cells = Vec::new();
        for (relative_row, relative_column, data) in range.used_cells() {
            total_cells += 1;
            if total_cells > MAX_NON_EMPTY_CELLS {
                return Err(ParserError::new("RESOURCE_LIMIT", "工作簿非空单元格超过上限"));
            }
            let row = start.0 + relative_row as u32 + 1;
            let column = start.1 + relative_column as u32 + 1;
            // Presentation requests need the Excel serial as well as the date
            // label. The legacy request path intentionally retains its mapping.
            let mapped = match (include_presentation, data) {
                (true, Data::DateTime(date)) => numeric_cell(row, column, date.as_f64()),
                _ => map_cell(row, column, data)?,
            };
            cells.push(mapped);
        }
        let (last_row, last_column) = end
            .map(|(row, column)| (row + 1, column + 1))
            .unwrap_or((0, 0));
        enforce_dimensions(
            last_row,
            last_column,
            u64::from(last_row).saturating_mul(u64::from(last_column)),
        )?;
        let presentation = if include_presentation {
            let visibility = sheet_metadata.iter().find(|sheet| sheet.name == name)
                .map(|sheet| match sheet.visible {
                    calamine::SheetVisible::Visible => "visible",
                    calamine::SheetVisible::Hidden => "hidden",
                    calamine::SheetVisible::VeryHidden => "veryHidden",
                }).unwrap_or("unknown");
            let mut dates = Vec::new();
            for (r, c, value) in range.used_cells() {
                if let Data::DateTime(date) = value {
                    let display = if date.is_datetime() {
                        let (y, m, d, h, min, sec, ms) = date.to_ymd_hms_milli();
                        if h == 0 && min == 0 && sec == 0 && ms == 0 {
                            format!("{y:04}-{m:02}-{d:02}")
                        } else { format!("{y:04}-{m:02}-{d:02} {h:02}:{min:02}:{sec:02}.{ms:03}") }
                    } else { format!("{} 天（时长）", date.as_f64()) };
                    let time = if date.is_datetime() {
                        let (_, _, _, h, min, sec, ms) = date.to_ymd_hms_milli();
                        Some(format!("{h:02}:{min:02}:{sec:02}.{ms:03}"))
                    } else { None };
                    dates.push(serde_json::json!({"row":start.0+r as u32+1,"column":start.1+c as u32+1,"display":display,"time":time}));
                }
            }
            let formulas = workbook.worksheet_formula(&name)
                .map_err(|_| ParserError::new("INVALID_WORKBOOK", "附件公式元数据无法读取"))?;
            let formula_start = formulas.start().unwrap_or((0,0));
            let mut entries = Vec::new();
            for (r,c,formula) in formulas.used_cells() {
                if formula.len() > MAX_CELL_TEXT_BYTES || entries.len() >= MAX_NON_EMPTY_CELLS {
                    return Err(ParserError::new("RESOURCE_LIMIT", "公式元数据超过上限"));
                }
                let row=formula_start.0+r as u32;let column=formula_start.1+c as u32;
                enforce_dimensions(row+1,column+1,u64::from(row+1)*u64::from(column+1))?;
                entries.push(serde_json::json!({"row":row+1,"column":column+1,"formula":formula,
                    "cached":range.get_value((row,column)).map(|value| !matches!(value,Data::Empty)).unwrap_or(false)}));
            }
            Some(serde_json::json!({"visibility":visibility,"dates":dates,"formulas":entries}))
        } else { None };
        sheets.push(SheetResponse { name, last_row, last_column, cells, payslip_rows: None, presentation });
    }
    Ok(WorkbookResponse { sheets })
}

// An eligible payroll sheet has at most 1,001 rows and 200 columns. Keep each
// position, including an empty cell, without repeating row/column in every JSON object.
fn compact_payslip_rows(range: &calamine::Range<Data>) -> Option<Vec<Vec<PayslipValue>>> {
    range.rows().map(|row| row.iter().map(|cell| match cell {
        Data::Empty => Some(PayslipValue::Empty),
        Data::Bool(value) => Some(PayslipValue::Boolean(*value)),
        Data::Int(value) => Some(PayslipValue::Number(*value as f64)),
        Data::Float(value) if value.is_finite() => Some(PayslipValue::Number(*value)),
        Data::String(value) if value.len() <= MAX_CELL_TEXT_BYTES => Some(PayslipValue::Text(value.clone())),
        _ => None,
    }).collect()).collect()
}

fn map_cell(row: u32, column: u32, data: &Data) -> Result<CellResponse, ParserError> {
    let mapped = match data {
        Data::Int(value) => numeric_cell(row, column, *value as f64),
        Data::Float(value) => numeric_cell(row, column, *value),
        Data::String(value) => text_cell(row, column, value.clone())?,
        Data::Bool(value) => CellResponse {
            row,
            column,
            cell_type: "boolean",
            text: None,
            number: None,
            boolean: Some(*value),
        },
        Data::DateTime(_) => numeric_cell(
            row,
            column,
            data.as_f64().ok_or_else(|| {
                ParserError::new("INVALID_WORKBOOK", "Excel 日期数值无效")
            })?,
        ),
        Data::DateTimeIso(value) | Data::DurationIso(value) => {
            text_cell(row, column, value.clone())?
        }
        Data::Error(value) => CellResponse {
            row,
            column,
            cell_type: "error",
            text: Some(value.to_string()),
            number: None,
            boolean: None,
        },
        Data::Empty => {
            return Err(ParserError::new(
                "INVALID_WORKBOOK",
                "解析器返回了意外的空单元格",
            ))
        }
    };
    Ok(mapped)
}

fn numeric_cell(row: u32, column: u32, number: f64) -> CellResponse {
    CellResponse {
        row,
        column,
        cell_type: "number",
        text: None,
        number: Some(number),
        boolean: None,
    }
}

fn text_cell(row: u32, column: u32, text: String) -> Result<CellResponse, ParserError> {
    if text.len() > MAX_CELL_TEXT_BYTES {
        return Err(ParserError::new("RESOURCE_LIMIT", "单元格文本超过上限"));
    }
    Ok(CellResponse {
        row,
        column,
        cell_type: "text",
        text: Some(text),
        number: None,
        boolean: None,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn cell_reference_is_one_based_and_bounded() {
        assert_eq!(parse_cell_reference(b"A1").unwrap(), (1, 1));
        assert_eq!(parse_cell_reference(b"$AZ$42").unwrap(), (42, 52));
        assert!(parse_cell_reference(b"A0").is_err());
        assert!(parse_cell_reference(b"104").is_err());
    }

    #[test]
    fn maps_numeric_and_text_cells_without_vendor_types() {
        let number = map_cell(1, 2, &Data::Float(123.45)).unwrap();
        assert_eq!(number.cell_type, "number");
        assert_eq!(number.number, Some(123.45));

        let text = map_cell(2, 1, &Data::String("匿名科目".to_owned())).unwrap();
        assert_eq!(text.cell_type, "text");
        assert_eq!(text.text.as_deref(), Some("匿名科目"));
    }

    #[test]
    fn payroll_matrix_preserves_empty_positions_boolean_and_numeric_text() {
        let mut range = calamine::Range::new((0, 0), (1, 2));
        range.set_value((0, 0), Data::String("00007".to_owned()));
        range.set_value((0, 2), Data::Bool(false));
        range.set_value((1, 1), Data::Float(-1.25));
        let values = compact_payslip_rows(&range).unwrap();
        assert_eq!(serde_json::to_value(values).unwrap(),
            serde_json::json!([["00007", null, false], [null, -1.25, null]]));
        range.set_value((1, 1), Data::Error(calamine::CellErrorType::Value));
        assert!(compact_payslip_rows(&range).is_none());
    }

    #[test]
    fn rejects_sparse_ranges_that_would_densify_excessively() {
        assert!(enforce_dimensions(1_048_576, 16_384, 17_179_869_184).is_err());
        assert!(enforce_dimensions(200, 50, 10_000).is_ok());
    }
}
