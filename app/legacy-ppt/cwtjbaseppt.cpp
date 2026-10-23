
#include "cwtjbaseppt.h"
#include <QLocale>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <QDateTime>
#include <QtGlobal>
#include "legacypptruntime.h"
#include <QRegularExpression>
#include <QTextStream>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>

QString CWTJ_Base_ppt::RiskContinuationFunctions()
{
    QFile file(QStringLiteral(":/legacy-ppt/riskcontinuations.py"));
    return file.open(QIODevice::ReadOnly)?QString::fromUtf8(file.readAll()):QString();
}

QString CWTJ_Base_ppt::DeletePage(int nIndex)
{
    QString strReturn;

    QString strSlideName;
    strSlideName.sprintf("delete_slide%d", nIndex);
    QString strPage;
    strPage.sprintf("%d", nIndex);
    strReturn = "    " + strSlideName + " = prs.slides[" + strPage + "]\n"
                "    slide_id = " + strSlideName + ".slide_id\n"
                "    sldIdLst = prs.slides._sldIdLst\n"
                "    for sldId in sldIdLst:\n"
                "        if sldId.id == slide_id:\n"
                "            sldIdLst.remove(sldId)\n"
                "            break";

    return strReturn;
}

QString CWTJ_Base_ppt::ReplaceText(QString strSlideName, QString strMapName)
{
    QString strReturn;

    strReturn = "    for shape in " + strSlideName + ".shapes:\n"
                "        if shape.has_text_frame:\n"
                "            text_frame = shape.text_frame\n"
                "            for para in text_frame.paragraphs:\n"
                "                for run in para.runs:\n"
                "                    for old_text, new_text in " + strMapName + ".items():\n"
                "                        if run.text.strip() == old_text:\n"
                "                            run.text = new_text";
    return strReturn;
}

QString CWTJ_Base_ppt::ReplaceTextAndSetSize(QString strSlideName, QString strMapName)
{
    QString strReturn;

#if 0
    strReturn = "    " + strTextBoxName + " = []\n"
                "    for shape in " + strSlideName + ".shapes:\n"
                "        if shape.has_text_frame and shape.text_frame.text.strip() in " + strMapName + ".keys():\n"
                "            " + strTextBoxName + ".append({\"text\": shape.text_frame.text.strip(), \"shape\": shape, \"top\": shape.top, \"left\": shape.left})\n"
                "    " + strTextBoxName + ".sort(key=lambda x: (x[\"top\"], x[\"left\"]))\n"
                "    for tb in " + strTextBoxName + ":\n"
                "        if tb[\"text\"] in " + strMapName + ":\n"
                "            replace_info = " + strMapName + "[tb[\"text\"]]\n"
                "            tb[\"shape\"].text_frame.text = replace_info[\"text\"]\n"
                "            text_frame = tb[\"shape\"].text_frame\n"
                "            for para in text_frame.paragraphs:\n"
                "                for run in para.runs:\n"
                "                    run.font.size = Pt(replace_info[\"font_size\"])";
#endif
    strReturn = "    for shape in " + strSlideName + ".shapes:\n"
                "        if not shape.has_text_frame:\n"
                "            continue\n"
                "        text_frame = shape.text_frame\n"
                "        for para in text_frame.paragraphs:\n"
                "            for run in para.runs:\n"
                "                for key, replace_info in " + strMapName + ".items():\n"
                "                    if run.text.strip() == key:\n"
                "                        run.text = replace_info[\"text\"]\n"
                "                        run.font.size = Pt(replace_info[\"font_size\"])";

    return strReturn;
}

#if 0
QString CWTJ_Base_ppt::InsertTableContent(QString strSlideName, QString strTableParaName, vector<QStringList>& vecTContent, QString strColCount)
{
    QString strReturn;
    if (vecTContent.empty())
        return strReturn;
    QString strFirstRow;
    for (int i=0; i<vecTContent.at(0).count(); ++i)
    {
        strFirstRow += "\"" + vecTContent.at(0).at(i) + "\", ";
    }
    if (strFirstRow.right(2) == ", ")
        strFirstRow = strFirstRow.left(strFirstRow.length()-2);

    strReturn = "    " + strTableParaName + " = None\n"
                "    for shape in " + strSlideName + ".shapes:\n"
                "        if shape.has_table and len(shape.table.columns) == " + strColCount + ":\n"
                "            " + strTableParaName + " = shape.table\n"
                "            break\n"
                "    if " + strTableParaName + ":\n"
                "        existing_data = [[" + strFirstRow + "]]\n"
                "        for row_idx in range(min(len(existing_data), len(" + strTableParaName + ".rows)-1)):\n"
                "            data = existing_data[row_idx]\n"
                "            for col_idx, text in enumerate(data):\n"
                "                " + strTableParaName + ".cell(row_idx + 1, col_idx).text = text";

    if (vecTContent.size() > 1)
    {
        strReturn += "\n";
        strReturn += "        tbl = table._tbl\n"
                     "        last_row_xml = tbl[-1].xml\n"
                     "        new_data = ["杭州", "每月500元", "成都", "每月600元"]
                new_row_xml = last_row_xml
                for col_idx, text in enumerate(new_data):
                    new_row_xml = new_row_xml.replace(f'<a:t></a:t>', f'<a:t>{text}</a:t>', 1)
                new_row = parse_xml(new_row_xml)
                tbl.append(new_row)"
    }

    return strReturn;
}
#endif

QString CWTJ_Base_ppt::InsertPng(QString strSlideName, QString strPngParaName, double dX, double dY, double dHeight)
{
    QString strReturn;

    double dCmHeight    = 12.45*dHeight/500.0f;
    QString strCmHeight = GetCutZeroDouble(dCmHeight);
    double dCmX    = 12.45*dX/500.0f;
    QString strCmX = GetCutZeroDouble(dCmX);
    double dCmY    = 12.45*dY/500.0f;
    QString strCmY = GetCutZeroDouble(dCmY);

    strReturn = "    if os.path.exists(" + strPngParaName + "):\n"
                "        target_height = Cm(" + strCmHeight + ")\n"
                "        from PIL import Image\n"
                "        with Image.open(" + strPngParaName + ") as img:\n"
                "            orig_width, orig_height = img.size\n"
                "            aspect_ratio = orig_width / orig_height\n"
                "        target_width = target_height * aspect_ratio\n"
                "        slide_width = prs.slide_width\n"
                "        img_left = Cm(" + strCmX + ")\n"
                "        img_top = Cm(" + strCmY + ")\n"
                "        " + strSlideName + ".shapes.add_picture(" + strPngParaName + ", "
                "left=img_left, top=img_top, height=target_height)";
    return strReturn;
}

QStringList CWTJ_Base_ppt::SplitFX(QString &strMS)
{
    QStringList lstReturn;
    QString strTemp = strMS;
    QString strFind = "</p>\n                <p class=\"text-gray-600 text-lg\">";
    int nIndex = strTemp.indexOf(strFind);
    while (nIndex > 0)
    {
        lstReturn.append(strTemp.left(nIndex));
        strTemp = strTemp.right(strTemp.length()-nIndex-strFind.length());
        nIndex = strTemp.indexOf(strFind);
    }
    if (!strTemp.isEmpty())
        lstReturn.append(strTemp);

    return lstReturn;
}

void CWTJ_Base_ppt::FXCL(QString strMapName, QString strFx, ENUM_SW_FXDJ efxdj, int nFirstPageIndex, vector<QString> &vecAllLine, vector<int> &vecDeletePage, bool bHaveTwoNoFX)
{
    const QStringList overflow=SplitFX(strFx);
    if((efxdj==efx_dfx || efxdj==efx_gfx) && overflow.size()>5)
    {
        const QString values=QString::fromUtf8(QJsonDocument(QJsonArray::fromStringList(overflow)).toJson(QJsonDocument::Compact));
        vecAllLine.push_back(QStringLiteral("    queue_tax_risk_pages(prs, input_ppt, %1, %2, %3, %4)")
                            .arg(nFirstPageIndex).arg(int(efxdj)).arg(bHaveTwoNoFX?"True":"False").arg(values));
        const int selected=(bHaveTwoNoFX?2:1)+(efxdj==efx_gfx?4:0)+3;
        for(int i=0;i<(bHaveTwoNoFX?10:9);++i)if(i!=selected)vecDeletePage.push_back(nFirstPageIndex+i);
        return;
    }
    QStringList lstFX;
    QString strPage, strTemp;
    switch (efxdj)
    {
    case efx_nofx:
        if (bHaveTwoNoFX)
        {
            strTemp = strFx;
            strTemp.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
            if (strTemp.length() > 250) // 需要用到多的一页
            {
                strFx.replace("</p>\n                <p class=\"text-gray-600 text-lg\">", "\\n");
                strPage.sprintf("%d", nFirstPageIndex+1);
            }
            else
            {
                strFx.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                strPage.sprintf("%d", nFirstPageIndex);
            }
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"suggest\": \"" + strFx + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(strPage.toInt()+((strTemp.length()>250)?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            vecDeletePage.push_back(nFirstPageIndex+9);
        }
        else
        {
            strFx.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
            strPage.sprintf("%d", nFirstPageIndex);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"suggest\": \"" + strFx + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
        }
        break;
    case efx_dfx:
        lstFX = CWTJ_Base_ppt::SplitFX(strFx);
        switch (lstFX.count())
        {
        case 2:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+2);
            else
                strPage.sprintf("%d", nFirstPageIndex+1);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            if (lstFX.at(1).length() <= 150)
            {
                vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"suggest\": \"" + lstFX.at(1) + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            }
            else
            {
                vecAllLine.push_back("    " + strMapName + " = {\"1\": {\"text\": \"" + lstFX.at(0) + "\", \"font_size\": 12},\n"
                                     "        \"suggest\": {\"text\": \"" + lstFX.at(1) + "。\", \"font_size\": 11}}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceTextAndSetSize("slide" + strPage, strMapName));
            }
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        case 3:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+3);
            else
                strPage.sprintf("%d", nFirstPageIndex+2);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\", \"suggest\": \"" + lstFX.at(2) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        case 4:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+4);
            else
                strPage.sprintf("%d", nFirstPageIndex+3);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"suggest\": \"" + lstFX.at(3) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        case 5:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+5);
            else
                strPage.sprintf("%d", nFirstPageIndex+4);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"4\": \"" + lstFX.at(3) + "\", \"suggest\": \"" + lstFX.at(4) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        default:
            break;
        }
        if (lstFX.count() > 5)
        {
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+5);
            else
                strPage.sprintf("%d", nFirstPageIndex+4);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"4\": \"" + lstFX.at(3) + "\", \"suggest\": \"" + lstFX.at(lstFX.count()-1) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
        }
        else if (lstFX.count() == 1)
        {
            if (bHaveTwoNoFX)
            {
                strTemp = strFx;
                strTemp.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                if (strTemp.length() > 250) // 需要用到多的一页
                {
                    strFx.replace("</p>\n                <p class=\"text-gray-600 text-lg\">", "\\n");
                    strPage.sprintf("%d", nFirstPageIndex+1);
                }
                else
                {
                    strFx.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                    strPage.sprintf("%d", nFirstPageIndex);
                }
                vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
                vecAllLine.push_back("    " + strMapName + " = {\"suggest\": \"" + strFx + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
                vecDeletePage.push_back(strPage.toInt()+((strTemp.length()>250)?-1:1));
                vecDeletePage.push_back(nFirstPageIndex+2);
                vecDeletePage.push_back(nFirstPageIndex+3);
                vecDeletePage.push_back(nFirstPageIndex+4);
                vecDeletePage.push_back(nFirstPageIndex+5);
                vecDeletePage.push_back(nFirstPageIndex+6);
                vecDeletePage.push_back(nFirstPageIndex+7);
                vecDeletePage.push_back(nFirstPageIndex+8);
                vecDeletePage.push_back(nFirstPageIndex+9);
            }
            else
            {
                strFx.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                strPage.sprintf("%d", nFirstPageIndex);
                vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
                vecAllLine.push_back("    " + strMapName + " = {\"suggest\": \"" + strFx + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
                vecDeletePage.push_back(nFirstPageIndex+1);
                vecDeletePage.push_back(nFirstPageIndex+2);
                vecDeletePage.push_back(nFirstPageIndex+3);
                vecDeletePage.push_back(nFirstPageIndex+4);
                vecDeletePage.push_back(nFirstPageIndex+5);
                vecDeletePage.push_back(nFirstPageIndex+6);
                vecDeletePage.push_back(nFirstPageIndex+7);
                vecDeletePage.push_back(nFirstPageIndex+8);
            }
        }
        break;
    case efx_gfx:
        lstFX = CWTJ_Base_ppt::SplitFX(strFx);
        switch (lstFX.count())
        {
        case 2:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+6);
            else
                strPage.sprintf("%d", nFirstPageIndex+5);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            if (lstFX.at(1).length() <= 150)
            {
                vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"suggest\": \"" + lstFX.at(1) + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            }
            else
            {
                vecAllLine.push_back("    " + strMapName + " = {\"1\": {\"text\": \"" + lstFX.at(0) + "\", \"font_size\": 12},\n"
                                     "        \"suggest\": {\"text\": \"" + lstFX.at(1) + "。\", \"font_size\": 11}}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceTextAndSetSize("slide" + strPage, strMapName));
            }
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+7);
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        case 3:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+7);
            else
                strPage.sprintf("%d", nFirstPageIndex+6);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\", \"suggest\": \"" + lstFX.at(2) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            vecDeletePage.push_back(nFirstPageIndex+8);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        case 4:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+8);
            else
                strPage.sprintf("%d", nFirstPageIndex+7);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"suggest\": \"" + lstFX.at(3) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(strPage.toInt()+(bHaveTwoNoFX?-1:1));
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+9);
            break;
        case 5:
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+9);
            else
                strPage.sprintf("%d", nFirstPageIndex+8);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"4\": \"" + lstFX.at(3) + "\", \"suggest\": \"" + lstFX.at(4) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+8);
            break;
        default:
            break;
        }
        if (lstFX.count() > 5)
        {
            if (bHaveTwoNoFX)
                strPage.sprintf("%d", nFirstPageIndex+9);
            else
                strPage.sprintf("%d", nFirstPageIndex+8);
            vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
            vecAllLine.push_back("    " + strMapName + " = {\"1\": \"" + lstFX.at(0) + "\", \"2\": \"" + lstFX.at(1) + "\","
                                 " \"3\": \"" + lstFX.at(2) + "\", \"4\": \"" + lstFX.at(3) + "\", \"suggest\": \"" + lstFX.at(lstFX.count()-1) + "。\"}");
            vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
            vecDeletePage.push_back(nFirstPageIndex);
            vecDeletePage.push_back(nFirstPageIndex+1);
            vecDeletePage.push_back(nFirstPageIndex+2);
            vecDeletePage.push_back(nFirstPageIndex+3);
            vecDeletePage.push_back(nFirstPageIndex+4);
            vecDeletePage.push_back(nFirstPageIndex+5);
            vecDeletePage.push_back(nFirstPageIndex+6);
            vecDeletePage.push_back(nFirstPageIndex+7);
            if (bHaveTwoNoFX)
                vecDeletePage.push_back(nFirstPageIndex+8);
        }
        else if (lstFX.count() == 1)
        {
            if (bHaveTwoNoFX)
            {
                strTemp = strFx;
                strTemp.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                if (strTemp.length() > 250) // 需要用到多的一页
                {
                    strFx.replace("</p>\n                <p class=\"text-gray-600 text-lg\">", "\\n");
                    strPage.sprintf("%d", nFirstPageIndex+1);
                }
                else
                {
                    strFx.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                    strPage.sprintf("%d", nFirstPageIndex);
                }
                vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
                vecAllLine.push_back("    " + strMapName + " = {\"suggest\": \"" + strFx + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
                vecDeletePage.push_back(strPage.toInt()+((strTemp.length()>250)?-1:1));
                vecDeletePage.push_back(nFirstPageIndex+2);
                vecDeletePage.push_back(nFirstPageIndex+3);
                vecDeletePage.push_back(nFirstPageIndex+4);
                vecDeletePage.push_back(nFirstPageIndex+5);
                vecDeletePage.push_back(nFirstPageIndex+6);
                vecDeletePage.push_back(nFirstPageIndex+7);
                vecDeletePage.push_back(nFirstPageIndex+8);
                vecDeletePage.push_back(nFirstPageIndex+9);
            }
            else
            {
                strFx.remove("</p>\n                <p class=\"text-gray-600 text-lg\">");
                strPage.sprintf("%d", nFirstPageIndex);
                vecAllLine.push_back("    slide" + strPage + " = prs.slides[" + strPage + "]");
                vecAllLine.push_back("    " + strMapName + " = {\"suggest\": \"" + strFx + "。\"}");
                vecAllLine.push_back(CWTJ_Base_ppt::ReplaceText("slide" + strPage, strMapName));
                vecDeletePage.push_back(nFirstPageIndex+1);
                vecDeletePage.push_back(nFirstPageIndex+2);
                vecDeletePage.push_back(nFirstPageIndex+3);
                vecDeletePage.push_back(nFirstPageIndex+4);
                vecDeletePage.push_back(nFirstPageIndex+5);
                vecDeletePage.push_back(nFirstPageIndex+6);
                vecDeletePage.push_back(nFirstPageIndex+7);
                vecDeletePage.push_back(nFirstPageIndex+8);
            }
        }
        break;
    default:
        break;
    }
    if (!strPage.isEmpty())
        vecAllLine.push_back(QStringLiteral("    set_tax_risk_level(slide%1, %2)").arg(strPage).arg(int(efxdj)));
}

bool CWTJ_Base_ppt::GenMatlibPngPython(vector<QString>& lines, QString& error, QString name, bool whole)
{
    return LegacyPptRuntime::AddMatplotlib(lines, error, name, whole);
}

bool CWTJ_Base_ppt::GenPngPython(vector<QString>&, QString& error, QString, QString)
{
    error = QStringLiteral("The archived PPT generators do not use the ECharts snapshot path.");
    return false;
}

void CWTJ_Base_ppt::DeletePython(QString&) {}

QString CWTJ_Base_ppt::AdjustTableRowHeights()
{
    QString strReturn;
    strReturn = "def adjust_table_row_heights(prs, page_index, new_height_inches):\n"
                "    slide = prs.slides[page_index]\n"
                "    for shape in slide.shapes:\n"
                "        if shape.has_table:\n"
                "            table = shape.table\n"
                "            for row in table.rows:\n"
                "                row.height = Inches(new_height_inches)\n"
                "            return True\n"
                "    return False";

    return strReturn;
}

QString CWTJ_Base_ppt::ModifyRoundedRectangleLength()
{
    QString strReturn;

    strReturn = "def modify_rounded_rectangle_length(prs, slide_index, rect_index, new_width_inches):\n"
                "    if slide_index < 0 or slide_index >= len(prs.slides):\n"
                "        return False\n"
                "    slide = prs.slides[slide_index]\n"
                "\n"
                "    rounded_rects = []\n"
                "    for shape in slide.shapes:\n"
                "        if shape.shape_type not in (MSO_SHAPE.RECTANGLE, MSO_SHAPE.ROUNDED_RECTANGLE):\n"
                "            continue\n"
                "        if shape.shape_type == MSO_SHAPE.ROUNDED_RECTANGLE:\n"
                "            rounded_rects.append(shape)\n"
                "            continue\n"
                "        if shape.shape_type == MSO_SHAPE.RECTANGLE:\n"
                "            if len(shape.adjustments) >= 1 and shape.adjustments[0] > 0:\n"
                "                rounded_rects.append(shape)\n"
                "\n"
                "    if not rounded_rects:\n"
                "        return False\n"
                "    if rect_index < 0 or rect_index >= len(rounded_rects):\n"
                "        return False\n"
                "\n"
                "    target_rect = rounded_rects[rect_index]\n"
                "    original_width = target_rect.width.inches\n"
                "    target_rect.width = Inches(new_width_inches)\n"
                "\n"
                "    return True";

    return strReturn;
}

QString CWTJ_Base_ppt::ReplaceTableContent()
{
    QString strReturn;

    strReturn = "def replace_table_cell_text(prs, slide_idx, table_idx, row_idx, col_idx, new_text, defaultcolor):\n"
                "    slide = prs.slides[slide_idx]\n"
                "    tables = []\n"
                "    for shape in slide.shapes:\n"
                "        if shape.has_table:\n"
                "            tables.append(shape)\n"
                "\n"
                "    if table_idx < 0 or table_idx >= len(tables):\n"
                "        return False\n"
                "\n"
                "    table = tables[table_idx].table\n"
                "    if row_idx < 0 or row_idx >= len(table.rows):\n"
                "        return False\n"
                "    if col_idx < 0 or col_idx >= len(table.columns):\n"
                "        return False\n"
                "\n"
                "    target_cell = table.rows[row_idx].cells[col_idx]\n"
                "    if target_cell.text_frame.paragraphs:\n"
                "        para = target_cell.text_frame.paragraphs[0]\n"
                "        if para.runs:\n"
                "            run = para.runs[0]\n"
                "            font = run.font\n"
                "            name = font.name\n"
                "            size = font.size\n"
                "            bold = font.bold\n"
                "            italic = font.italic\n"
                "            underline = font.underline\n"
                "            alignment = para.alignment\n"
                "            try:\n"
                "                color = font.color.rgb if font.color is not None else RGBColor(0, 0, 0)\n"
                "            except AttributeError:\n"
                "                color = defaultcolor\n"
                "\n"
                "            run.text = new_text\n"
                "\n"
                "            run.font.name = name\n"
                "            run.font.size = size\n"
                "            run.font.bold = bold\n"
                "            run.font.italic = italic\n"
                "            run.font.underline = underline\n"
                "            run.font.color.rgb = color\n"
                "            para.alignment = alignment\n"
                "        else:\n"
                "            run = para.add_run()\n"
                "            run.text = new_text\n"
                "    else:\n"
                "        para = target_cell.text_frame.add_paragraph()\n"
                "        run = para.add_run()\n"
                "        run.text = new_text";
    return strReturn;
}

QString CWTJ_Base_ppt::InsertTableFun()
{
    QString strReturn;

    strReturn = "def insert_table_data(prs, slide_index, table_data, template_row_index=1, table_idx=0, contain_punctuation=False):\n"
                "    if len(prs.slides) <= slide_index:\n"
                "        return False\n"
                "    slide = prs.slides[slide_index]\n"
                "    tables = []\n"
                "    for shape in slide.shapes:\n"
                "        if shape.has_table:\n"
                "            tables.append(shape)\n"
                "\n"
                "    if table_idx < 0 or table_idx >= len(tables):\n"
                "        return False\n"
                "\n"
                "    table = tables[table_idx].table\n"
                "    if not table:\n"
                "        return False\n"
                "    if len(table.rows) <= template_row_index:\n"
                "        return False\n"
                "\n"
                "    template_row = table.rows[template_row_index]\n"
                "    existing_data_rows_count = len(table.rows) - (template_row_index)\n"
                "    new_rows_count = max(0, len(table_data) - existing_data_rows_count)\n"
                "    for row_idx in range(min(len(table_data), existing_data_rows_count)):\n"
                "        data = table_data[row_idx]\n"
                "        target_row = table.rows[template_row_index + row_idx]\n"
                "        for col_idx, text in enumerate(data):\n"
                "            if col_idx >= len(target_row.cells):\n"
                "                continue\n"
                "\n"
                "            target_cell = target_row.cells[col_idx]\n"
                "            text_elements = target_cell._tc.xpath('.//a:t')\n"
                "            for text_element in text_elements:\n"
                "                if text_element != text_elements[0]:\n"
                "                    text_element.getparent().remove(text_element)\n"
                "\n"
                "            if target_cell.text_frame.paragraphs and target_cell.text_frame.paragraphs[0].runs:\n"
                "                target_run = target_cell.text_frame.paragraphs[0].runs[0]\n"
                "                target_run.text = text\n"
                "            else:\n"
                "                template_cell = template_row.cells[col_idx] if col_idx < len(template_row.cells) else None\n"
                "                target_cell.text_frame.clear()\n"
                "                target_paragraph = target_cell.text_frame.add_paragraph()\n"
                "\n"
                "                if template_cell and template_cell.text_frame.paragraphs:\n"
                "                    template_paragraph = template_cell.text_frame.paragraphs[0]\n"
                "                    target_paragraph.alignment = template_paragraph.alignment\n"
                "\n"
                "                    target_run = target_paragraph.add_run()\n"
                "                    if template_paragraph.runs:\n"
                "                        template_run = template_paragraph.runs[0]\n"
                "                        target_run.font.name = template_run.font.name\n"
                "                        target_run.font.size = template_run.font.size\n"
                "                        target_run.font.bold = template_run.font.bold\n"
                "                        target_run.font.italic = template_run.font.italic\n"
                "                        target_run.font.underline = template_run.font.underline\n"
                "\n"
                "                        if template_run.font.color.rgb is not None:\n"
                "                            target_run.font.color.rgb = template_run.font.color.rgb\n"
                "                        else:\n"
                "                            target_run.font.color.rgb = RGBColor(0, 0, 0)\n"
                "                    else:\n"
                "                        target_run.font.color.rgb = RGBColor(0, 0, 0)\n"
                "                else:\n"
                "                    target_run = target_paragraph.add_run()\n"
                "                    target_run.font.color.rgb = RGBColor(0, 0, 0)\n"
                "\n"
                "                target_run.text = text\n"
                "\n"
                "    if new_rows_count > 0:\n"
                "        for i in range(new_rows_count):\n"
                "            data_index = existing_data_rows_count + i\n"
                "            if data_index >= len(table_data):\n"
                "                break\n"
                "\n"
                "            data = table_data[data_index]\n"
                "            template_row_xml = template_row._tr.xml\n"
                "            new_row = parse_xml(template_row_xml)\n"
                "            table._tbl.append(new_row)\n"
                "            new_row_idx = len(table.rows) - 1\n"
                "            new_row_obj = table.rows[new_row_idx]\n"
                "\n"
                "            for col_idx, text in enumerate(data):\n"
                "                if col_idx >= len(new_row_obj.cells):\n"
                "                    continue\n"
                "\n"
                "                new_cell = new_row_obj.cells[col_idx]\n"
                "                text_elements = new_cell._tc.xpath('.//a:t')\n"
                "                for text_element in text_elements:\n"
                "                    if text_element != text_elements[0]:\n"
                "                        text_element.getparent().remove(text_element)\n"
                "\n"
                "                if new_cell.text_frame.paragraphs and new_cell.text_frame.paragraphs[0].runs:\n"
                "                    new_run = new_cell.text_frame.paragraphs[0].runs[0]\n"
                "                    new_run.text = text\n"
                "                else:\n"
                "                    template_cell = template_row.cells[col_idx] if col_idx < len(template_row.cells) else None\n"
                "                    new_cell.text_frame.clear()\n"
                "                    new_paragraph = new_cell.text_frame.add_paragraph()\n"
                "\n"
                "                    if template_cell and template_cell.text_frame.paragraphs:\n"
                "                        template_paragraph = template_cell.text_frame.paragraphs[0]\n"
                "                        new_paragraph.alignment = template_paragraph.alignment\n"
                "\n"
                "                        new_run = new_paragraph.add_run()\n"
                "                        if template_paragraph.runs:\n"
                "                            template_run = template_paragraph.runs[0]\n"
                "                            new_run.font.name = template_run.font.name\n"
                "                            new_run.font.size = template_run.font.size\n"
                "                            new_run.font.bold = template_run.font.bold\n"
                "                            new_run.font.italic = template_run.font.italic\n"
                "                            new_run.font.underline = template_run.font.underline\n"
                "\n"
                "                            if template_run.font.color.rgb is not None:\n"
                "                                new_run.font.color.rgb = template_run.font.color.rgb\n"
                "                            else:\n"
                "                                new_run.font.color.rgb = RGBColor(0, 0, 0)\n"
                "                        else:\n"
                "                            new_run.font.color.rgb = RGBColor(0, 0, 0)\n"
                "                    else:\n"
                "                        new_run = new_paragraph.add_run()\n"
                "                        new_run.font.color.rgb = RGBColor(0, 0, 0)\n"
                "\n"
                "                    new_run.text = text\n"
                "    if contain_punctuation:\n"
                "        for row_index in range(template_row_index, template_row_index + len(table_data)):\n"
                "            for cell in table.rows[row_index].cells:\n"
                "                for paragraph in cell.text_frame.paragraphs:\n"
                "                    paragraph._p.get_or_add_pPr().set('hangingPunct', '0')\n"
                "    return True";

    return strReturn;
}
