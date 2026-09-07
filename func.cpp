#include "func.h"
#include <QFile>
#include <QDir>
#include <QMutex>
#include <QDateTime>
#include <QCoreApplication>
#include <QTextStream>
#include "md5.h"
#include <string>
#include "aes256.h"
#include "base64.h"
#include <QSettings>
#include "tlsset.h"
#include "countctrl.h"
#include <QMimeData>
#include <QApplication>
#include <QClipboard>
#include <QDebug>
#include <windows.h>
#include <shlobj.h>
#include <tchar.h>
using namespace std;

extern double g_dFJS_YHBL;
extern double g_dGTH_YHBL;

#define TIMER_NORMAL_FLUSH 20

QString GetSetMealName(int eSetMeal)
{
    QString strReturn;
    switch (eSetMeal)
    {
    case eSetMeal_all:
        strReturn = "全功能版";
        break;
    case eSetMeal_ssgj:
        strReturn = "算税工具版";
        break;
    case eSetMeal_bbfx:
        strReturn = "财税体检版";
        break;
    case eSetMeal_pjcl:
        strReturn = "票据处理版";
        break;
    case eSetMeal_kczl:
        strReturn = "课程资料版";
        break;
    default:
        strReturn = "全功能版";
        break;
    }
    return strReturn;
}

// Windows专用：生成CF_HDROP格式数据（核心函数）
bool setHdropToMimeData(QMimeData *mimeData, const QString &filePath)
{
    // 转为Windows绝对路径（确保是本地文件）
    QString absPath = QFileInfo(filePath).absoluteFilePath();
    std::wstring widePath = absPath.toStdWString();

    // 计算DROPFILES结构体+路径所需的内存大小
    // DROPFILES + 宽字符路径（含\0） + 最终结束\0
    DWORD totalSize = sizeof(DROPFILES) + (widePath.size() + 2) * sizeof(wchar_t);

    // 分配全局共享内存（剪贴板必须用GlobalAlloc，不能用new）
    HGLOBAL hGlobal = GlobalAlloc(GHND | GMEM_SHARE, totalSize);
    if (hGlobal == NULL) {
        qDebug() << "Error: 分配剪贴板内存失败";
        return false;
    }

    // 锁定内存并填充数据
    DROPFILES *pDrop = (DROPFILES*)GlobalLock(hGlobal);
    if (pDrop == NULL) {
        GlobalFree(hGlobal);
        qDebug() << "Error: 锁定剪贴板内存失败";
        return false;
    }

    // 初始化DROPFILES结构体
    ZeroMemory(pDrop, sizeof(DROPFILES));
    pDrop->pFiles = sizeof(DROPFILES); // 路径相对于结构体的偏移量
    pDrop->fWide = TRUE; // 使用Unicode宽字符（必须）

    // 写入文件路径（从偏移位置开始）
    wchar_t *pPathBuffer = (wchar_t*)((BYTE*)pDrop + sizeof(DROPFILES));
    wcscpy_s(pPathBuffer, widePath.size() + 1, widePath.c_str());
    // 路径末尾添加双\0（CF_HDROP格式要求）
    pPathBuffer[widePath.size() + 1] = L'\0';

    // 解锁内存
    GlobalUnlock(hGlobal);

    // 将CF_HDROP格式数据写入QMimeData
    QByteArray hdropData((char*)hGlobal, totalSize);
    mimeData->setData("application/x-qt-windows-mime;value=\"CF_HDROP\"", hdropData);

    // 释放全局内存（Qt会复制数据，此处可释放）
    GlobalFree(hGlobal);
    return true;
}

// 复制文件路径到剪贴板
bool copyFilePathToClipboard(const QString &filePath)
{
    WriteLog(filePath);

    // 基础验证：文件是否存在
    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists() || !fileInfo.isFile()) {
        qDebug() << "Error: 文件不存在或不是普通文件 - " << filePath;
        return false;
    }
    QString absPath = fileInfo.absoluteFilePath();

    // 1. 创建MimeData并设置多格式（确保兼容性）
    QMimeData *pData = new QMimeData();
    // 格式1：Qt URL列表（供Qt程序识别）
    pData->setUrls({QUrl::fromLocalFile(absPath)});
    // 格式2：纯文本路径（供文本框粘贴）
    pData->setText(absPath);
    // 格式3：Windows CF_HDROP（核心！供资源管理器识别）
    if (!setHdropToMimeData(pData, absPath)) {
        delete pData;
        return false;
    }

    // 2. 写入剪贴板（强制使用系统剪贴板模式）
    QClipboard *clipboard = QApplication::clipboard();
    if (!clipboard) {
        qDebug() << "Error: 获取剪贴板实例失败";
        delete pData;
        return false;
    }

    // 先清空剪贴板，避免旧数据干扰
    clipboard->clear(QClipboard::Clipboard);
    // 写入数据（Qt会接管pData的所有权，无需手动delete）
    clipboard->setMimeData(pData, QClipboard::Clipboard);

    // 3. 验证写入结果
    const QMimeData *clipData = clipboard->mimeData(QClipboard::Clipboard);
    if (!clipData || clipData->urls().isEmpty() || clipData->text() != absPath) {
        qDebug() << "Error: 剪贴板写入验证失败";
        return false;
    }

    return true;

#if 0
    QUrl url = QUrl::fromLocalFile(filePath);
    if (!url.isValid())
        return false;

    QList<QUrl> urlList;
    urlList.push_back(url);

    QMimeData *pData = new QMimeData();
    pData->setUrls(urlList);

    QClipboard *pClipboard = QApplication::clipboard();
    pClipboard->setMimeData(pData);

    return true;
#endif
}

// 计算严格大于double值的最接近整数
int getNextGreaterInteger(double value)
{
    // 步骤1：判断value是否是整数（取模1的结果为0则是整数）
    double mod = std::fmod(value, 1.0);
    bool isInteger = (mod == 0.0);

    int result;
    if (isInteger)
        result = static_cast<int>(value) + 1;
    else
        result = static_cast<int>(std::ceil(value));

    return result;
}

// 计算严格小于double值的最接近整数
int getNextSmallerInteger(double value)
{
    // 步骤1：判断value是否是整数（取模1的结果为0则是整数）
    double mod = std::fmod(value, 1.0);
    bool isInteger = (mod == 0.0);

    int result;
    if (isInteger)
        result = static_cast<int>(value) - 1;
    else
        result = static_cast<int>(std::floor(value));

    return result;
}

int transformDouble14int(double input)
{
    if (input <= 0)
        return 0;

    // 取1/4并转换为整数
    int intValue = static_cast<int>(input / 4.0);

    if (intValue == 0) {
        return 0;
    }

    // 转换为字符串
    QString numStr = QString::number(intValue);

    // 获取最高位数字
    QChar firstChar = numStr[0];
    int firstDigit = QString(firstChar).toInt();

    // 构建结果：最高位数字后面补0
    QString resultStr = QString::number(firstDigit);
    for (int i = 1; i < numStr.length(); i++) {
        resultStr += "0";
    }

    return resultStr.toInt();
}

int transformNumber1dot1(int input, double dxs/*=1.1*/)
{
    if (input <= 0)
        return 0;

    // 放大1.1倍并取整
    double multiplied = input * dxs;
    int multipliedInt = static_cast<int>(multiplied);

    // 转换为字符串处理
    QString numStr = QString::number(multipliedInt);

    // 如果只有1位数，直接返回该数字
    if (numStr.length() == 1) {
        return numStr.toInt();
    }

    // 获取最高位和次高位
    QString firstTwoDigits = numStr.left(2);

    // 构建结果：前两位数字后面补0
    QString resultStr = firstTwoDigits;
    for (int i = 2; i < numStr.length(); i++) {
        resultStr += "0";
    }

    return resultStr.toInt();
}

int findMinNumberWithSameDigits(int input)
{
    if (input == 0)
        return 0;

    // 处理负数情况
    bool isNegative = input < 0;
    unsigned int num = std::abs(input);

    // 计算数字的位数
    int digitCount = 0;
    unsigned int temp = num;
    while (temp > 0) {
        digitCount++;
        temp /= 10;
    }

    // 构建最小数字：第一位是1，后面都是0
    int result = 1;
    for (int i = 1; i < digitCount; i++) {
        result *= 10;
    }

    // 如果是负数，返回负的最小值
    if (isNegative) {
        // 对于负数，我们需要返回绝对值最大但位数相同的负数
        // 比如输入-2500，应该返回-9999
        result = result * 10 - 1; // 对于n位数，返回-(10^n - 1)
    }

    return isNegative ? -result : result;
}

int findNumberWithSameFirstDigit(int input, int nSaveDigit/*=1*/)
{
    if (input == 0)
        return 0;

    // 处理负数情况
    bool isNegative = input < 0;
    unsigned int num = std::abs(input);

    // 计算数字的位数
    int digitCount = 0; // 总共多少位
    unsigned int temp = num;
    while (temp > 0) {
        digitCount++;
        temp /= 10;
    }

    // 构建最小数字：第一位是1，后面都是0
    QString numStr = QString::number(num);
    if (nSaveDigit > digitCount)
        nSaveDigit = digitCount;
    int result = 0;
    for (int i=0; i<nSaveDigit; ++i)
    {
        result *= 10;
        result += numStr.mid(i, 1).toInt();
    }
    for (int i=nSaveDigit; i<digitCount; ++i)
    {
        result *= 10;
    }

    // 如果是负数，返回负的最小值
    if (isNegative) // 对于负数，我们需要返回绝对值最大但位数相同的负数 // 比如输入-2500，应该返回-9999
        result = result * 10 - 1; // 对于n位数，返回-(10^n - 1)

    return isNegative ? -result : result;

#if 0
    if (input == 0)
        return 0;

    // 处理负数情况
    bool isNegative = input < 0;
    unsigned int num = std::abs(input);

    // 方法1：使用字符串处理（更直观）
    QString numStr = QString::number(num);
    int firstDigit = QString(numStr[0]).toInt();
    int digitCount = numStr.length();

    // 构建结果：最高位相同，其他位为0
    int result = firstDigit;
    for (int i = 1; i < digitCount; i++) {
        result *= 10;
    }

    return isNegative ? -result : result;
#endif
}

QString excelDateToString(int excelDate)
{
    if (excelDate >= 61) // 调整Excel的1900年2月29日错误
        excelDate--;

    int year  = 1900;
    int month = 1;
    int day   = 1;
    int daysRemaining = excelDate;

    // 计算年份
    while (true)
    {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        int daysInYear = (isLeap ? 366 : 365);

        if (daysRemaining <= daysInYear)
            break;

        daysRemaining -= daysInYear;
        year++;
    }

    // 计算月份
    while (true)
    {
        static const int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int dim = monthDays[month - 1];

        // 处理2月闰年
        if (month == 2)
        {
            bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            if (isLeap)
                dim = 29;
        }

        if (daysRemaining <= dim)
            break;

        daysRemaining -= dim;
        month++;
    }

    // 计算日期
    day = daysRemaining;

    // 格式化为字符串
    QString strReturn;
    strReturn.sprintf("%04d%02d%02d", year, month, day);
    return strReturn;
}

bool StepShowPlainText(int &nLineIndex, int &nTimeIndex, QTextBrowser *textBrowser, QStringList &strList)
{
    textBrowser->clear();
    for (int i=0; i<nLineIndex; ++i)
    {
        if (!strList.at(i).isEmpty())
            textBrowser->append(strList.at(i));
        else
            textBrowser->append("");
    }

    QString strTemp = strList.at(nLineIndex);

    if (strTemp.isEmpty()) // 是一个空白行
    {
        textBrowser->append("");
        ++nLineIndex;
        nTimeIndex = 0;
        if (nLineIndex == strList.size())
            return true;
        else
            return false;
    }

    QString strText;
    bool bLeftArrow = false;
    for (int i=0; i<strTemp.size(); ++i)
    {
        if (strTemp.at(i) == '<')
        {
            bLeftArrow = true;
            continue;
        }

        if (bLeftArrow)
        {
            if (strTemp.at(i) == ">")
                bLeftArrow = false;
        }
        else
        {
            strText += strTemp.at(i); // strText中存储的只有文字
        }
    }

    bool bSpace           = false; // 空格的特殊处理
    bLeftArrow            = false;
    ENUM_PLAIN_TYPE eType = ePType;
    int nLeftArrowIndex   = 0;
    int nTextCount        = 0;
    QString strShow;
    for (int i=0; i<strTemp.size(); ++i)
    {
        if (strTemp.at(i) == '<')
        {
            bLeftArrow      = true;
            nLeftArrowIndex = i;
            continue;
        }

        if (bLeftArrow)
        {
            if (strTemp.at(i) == ">")
                bLeftArrow = false;

            if (i-nLeftArrowIndex == 2)
            {
                if (strTemp.at(i) == '>')
                    eType = ePType;
                else if (strTemp.at(i) == 't')
                    eType = eStrongType;
                /*else
                    eType = eSpanType;*/
            }
        }
        else
        {
            ++nTextCount; // 现在是第几个文字了
            if (nTimeIndex+1 == nTextCount)
            {
                if (strText.at(nTimeIndex) == "&")
                {
                    strShow = strTemp.left(i+6);
                    bSpace  = true;
                }
                else
                    strShow = strTemp.left(i+1);

                switch (eType)
                {
                case ePType:
                    strShow += "</p>";
                    break;
                case eStrongType:
                    strShow += "</strong></p>";
                    break;
                case eSpanType:
                    strShow += "</span></p>";
                    break;
                }

                break;
            }
        }
    }

    textBrowser->append(strShow);
    textBrowser->moveCursor(QTextCursor::End);

    if (bSpace)
        nTimeIndex += 6;
    else
        ++nTimeIndex;
    if (nTimeIndex == strText.length())
    {
        ++nLineIndex;
        if (nLineIndex == strList.size())
            return true;
        else
            nTimeIndex = 0;
    }

    return false;
}

bool StepShowPlainText(int &nLineIndex, int &nTimeIndex, QPlainTextEdit *plainTextEdit, QStringList &strList)
{
    plainTextEdit->clear();
    for (int i=0; i<nLineIndex; ++i)
    {
        if (!strList.at(i).isEmpty())
            plainTextEdit->appendHtml(strList.at(i));
        else
            plainTextEdit->appendPlainText("");
    }

    QString strTemp = strList.at(nLineIndex);

    if (strTemp.isEmpty()) // 是一个空白行
    {
        plainTextEdit->appendPlainText("");
        ++nLineIndex;
        nTimeIndex = 0;
        if (nLineIndex == strList.size())
        {
            CountCtrl::GetInstance()->AddCount(); // 增加用户的使用次数的统计
            return true;
        }
        else
            return false;
    }

    QString strText;
    bool bLeftArrow = false;
    for (int i=0; i<strTemp.size(); ++i)
    {
        if (strTemp.at(i) == '<')
        {
            bLeftArrow = true;
            continue;
        }

        if (bLeftArrow)
        {
            if (strTemp.at(i) == ">")
                bLeftArrow = false;
        }
        else
        {
            strText += strTemp.at(i); // strText中存储的只有文字
        }
    }

    bLeftArrow            = false;
    ENUM_PLAIN_TYPE eType = ePType;
    int nLeftArrowIndex   = 0;
    int nTextCount        = 0;
    QString strShow;
    for (int i=0; i<strTemp.size(); ++i)
    {
        if (strTemp.at(i) == '<')
        {
            bLeftArrow      = true;
            nLeftArrowIndex = i;
            continue;
        }

        if (bLeftArrow)
        {
            if (strTemp.at(i) == ">")
                bLeftArrow = false;

            if (i-nLeftArrowIndex == 2)
            {
                if (strTemp.at(i) == '>')
                    eType = ePType;
                else if (strTemp.at(i) == 't')
                    eType = eStrongType;
                else
                    eType = eSpanType;
            }
        }
        else
        {
            ++nTextCount; // 现在是第几个文字了
            if (nTimeIndex+1 == nTextCount)
            {
                strShow = strTemp.left(i+1);
                switch (eType)
                {
                case ePType:
                    strShow += "</p>";
                    break;
                case eStrongType:
                    strShow += "</strong></p>";
                    break;
                case eSpanType:
                    strShow += "</span></p>";
                    break;
                }

                break;
            }
        }
    }

    plainTextEdit->appendHtml(strShow);
    plainTextEdit->moveCursor(QTextCursor::Start);

    ++nTimeIndex;
    if (nTimeIndex == strText.length())
    {
        ++nLineIndex;
        if (nLineIndex == strList.size())
        {
            CountCtrl::GetInstance()->AddCount(); // 增加用户的使用次数的统计
            return true;
        }
        else
            nTimeIndex = 0;
    }

    return false;
}

QString GetZK(double dzk)
{
    QString strZK;
    if (dzk < 0.1)
    {
        int n = dzk*100.0;
        strZK = "零点";
        switch (n)
        {
        case 0:
            strZK = "零";
            break;
        case 1:
            strZK += "一";
            break;
        case 2:
            strZK += "二";
            break;
        case 3:
            strZK += "三";
            break;
        case 4:
            strZK += "四";
            break;
        case 5:
            strZK += "五";
            break;
        case 6:
            strZK += "六";
            break;
        case 7:
            strZK += "七";
            break;
        case 8:
            strZK += "八";
            break;
        case 9:
            strZK += "九";
            break;
        }
    }
    else
    {
        int n = dzk*10.0;
        switch (n)
        {
        case 0:
            break;
        case 1:
            strZK = "一";
            break;
        case 2:
            strZK = "二";
            break;
        case 3:
            strZK = "三";
            break;
        case 4:
            strZK = "四";
            break;
        case 5:
            strZK = "五";
            break;
        case 6:
            strZK = "六";
            break;
        case 7:
            strZK = "七";
            break;
        case 8:
            strZK = "八";
            break;
        case 9:
            strZK = "九";
            break;
        }

        n = dzk*100.0;
        n %= 10;
        switch (n)
        {
        case 0:
            break;
        case 1:
            strZK += "一";
            break;
        case 2:
            strZK += "二";
            break;
        case 3:
            strZK += "三";
            break;
        case 4:
            strZK += "四";
            break;
        case 5:
            strZK += "五";
            break;
        case 6:
            strZK += "六";
            break;
        case 7:
            strZK += "七";
            break;
        case 8:
            strZK += "八";
            break;
        case 9:
            strZK += "九";
            break;
        }
    }

    return strZK;
}

int GetYBNSR_ZZSSL(QString strHY, QString& strMS)
{
    int nsl = 0;
    if (strHY == "畜牧业")
    {
        strMS = "一般纳税人销售非自产的畜牧初级产品，适用9%的增值税税率，如一般纳税人的商贸企业从养殖户手中收购生猪后直接销售，适用9%的税率";
        nsl   = 9;
    }
    else if (strHY == "种植业")
    {
        strMS = "一般纳税人销售非自产的初级农产品，适用9%的增值税税率，如一般纳税人的商贸企业从种植户手中收购水果后直接销售，适用9%的税率";
        nsl   = 9;
    }
    else if (strHY == "水产养殖")
    {
        strMS = "一般纳税人在流通环节销售水产品，适用9%的增值税税率";
        nsl   = 9;
    }
    else if (strHY == "动物医学")
    {
        strMS = "一般纳税人从事动物医学的技术研发、技术转让，增值税税率为6%；提供动物疾病预防、诊断、治疗和动物绝育手术等动物诊疗服务免征增值税；"
                "如果是销售动物药品和医疗器械，请选择“医药及医疗器械制造”这个行业；“动物医学”的增值税税率，这里以6%为准";
        nsl   = 6;
    }
    else if (strHY == "农产品质量检测")
    {
        strMS = "一般纳税人从事农产品质量检测服务，适用的增值税税率是 6%";
        nsl   = 6;
    }
    else if (strHY=="专用设备制造" || strHY=="专用机械制造" || strHY=="造纸及纸制品业" || strHY=="塑料制品业" || strHY=="化学原料制造"
             || strHY=="通用设备制造" || strHY=="电子设备制造" || strHY=="饮料制造" || strHY=="食品制造" || strHY=="农副食品加工"
             || strHY=="木材加工" || strHY=="木/竹/藤/棕/草制品业" || strHY=="工艺品制造" || strHY=="家具制造" || strHY=="建筑材料制造"
             || strHY=="纺织业" || strHY=="金属制品业" || strHY=="非金属矿物制品" || strHY=="废旧材料加工" || strHY=="医药及医疗器械制造"
             || strHY=="电气机械制造" || strHY=="电力、热力生产供应" || strHY=="其他制造业")
    {
        strMS = strHY + "属于制造业，一般纳税人从事制造业的，增值税税率一般为13%；销售自产的农产品适用9%税率；出口货物一般适用0税率；这里将以13%为准";
        nsl   = 13;
    }
    else if (strHY=="技术服务" || strHY=="计算机服务" || strHY=="咨询服务" || strHY=="商务服务")
    {
        strMS = strHY + "属于现代服务，一般纳税人从事现代服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY=="批发业" || strHY=="零售业")
    {
        strMS = "一般纳税人从事批发零售的，增值税税率13%";
        nsl   = 13;
    }
    else if (strHY == "农林牧渔服务业")
    {
        strMS = "一般纳税人从事农、林、牧、渔服务业的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY == "居民生活服务")
    {
        strMS = "一般纳税人从事居民生活服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY == "道路运输")
    {
        strMS = "一般纳税人从事道路运输服务的，增值税税率9%";
        nsl   = 9;
    }
    else if (strHY == "物业服务")
    {
        strMS = "一般纳税人从事物业服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY=="房屋建筑" || strHY=="土木工程" || strHY=="建筑安装")
    {
        strMS = "一般纳税人提供" + strHY + "服务的，增值税税率9%";
        nsl   = 9;
    }
    else if (strHY == "室内设计")
    {
        strMS = "一般纳税人提供室内设计服务的，增值税税率6%";
        nsl   = 6;
    }
    else if (strHY == "动产租赁")
    {
        strMS = "一般纳税人出租动产的，如机械设备、汽车等，增值税税率13%";
        nsl   = 13;
    }
    else if (strHY == "不动产租赁")
    {
        strMS = "一般纳税人出租不动产的，如写字楼、商铺等，增值税税率9%";
        nsl   = 9;
    }
    else if (strHY == "房地产业")
    {
        strMS = "一般纳税人从事房地产业的，增值税税率9%(自2026年1月1日起执行，现行是5%)，这里以9%为准";
        nsl   = 9;
    }
    else if (strHY == "金融业")
    {
        strMS = "一般纳税人从事金融业的，增值税税率6%";
        nsl   = 6;
    }

    return nsl;
}

double GetCZGTH_GS(double dlr)
{
    double dgs = 0.0;
    if (dlr > 0.0)
    {
        if (dlr <= 30000.0)
            dgs = dlr*0.05*g_dGTH_YHBL; // 减半征收
        else if (dlr <= 90000.0)
            dgs = (dlr*0.1-1500.0)*g_dGTH_YHBL;
        else if (dlr <= 300000.0)
            dgs = (dlr*0.2-10500.0)*g_dGTH_YHBL;
        else if (dlr <= 500000.0)
            dgs = (dlr*0.3-40500.0)*g_dGTH_YHBL;
        else if (dlr <= 2000000)
            dgs = (dlr*0.35-65500.0)*g_dGTH_YHBL;
        else
            dgs = (dlr*0.35-65500.0) - (2000000*0.35-65500)*g_dGTH_YHBL;
    }
    return dgs;
}

QString GetCutZeroDouble(double dvalue)
{
    QString strValue;
    strValue.sprintf("%.2f", dvalue);
    CutDoubleStringTailZero(strValue);
    if (strValue == "-0")
        strValue = "0";
    return strValue;
}

int GetLWBC_yjse(double dlwbc, int nfjsdq, double &dynssde, double& dcb, double &dzzs, double &dfjs, double &dyjgs)
{
    dzzs    = 0.0;
    dfjs    = 0.0;
    dyjgs   = 0.0;
    dynssde = 0.0;
    dcb     = 800.0;

    int nyjsl = 0;
    if (dlwbc >= 1010.0) // 附加税中，包含有城市维护建设税(市区7%/县城、镇5%/其他地区1%)、教育费附加3%、地方教育附加2%；从26年开始，增值税的起征点为1000元，陶良升于2026-02-18修改
    {
        dzzs = dlwbc / 1.01*0.01;
        if (dlwbc-dzzs > 100000.0f) // 单次大于10万，附加税才全部交，否则就只交城市维护建设税
        {
            switch (nfjsdq)
            {
            case 0:
                dfjs = dzzs * 0.12 * g_dFJS_YHBL;
                break;
            case 1:
                dfjs = dzzs * 0.1 * g_dFJS_YHBL;
                break;
            case 2:
                dfjs = dzzs * 0.06 * g_dFJS_YHBL;
                break;
            }
        }
        else
        {
            switch (nfjsdq)
            {
            case 0:
                dfjs = dzzs * 0.07 * g_dFJS_YHBL;
                break;
            case 1:
                dfjs = dzzs * 0.05 * g_dFJS_YHBL;
                break;
            case 2:
                dfjs = dzzs * 0.01 * g_dFJS_YHBL;
                break;
            }
        }

        if (dlwbc-dzzs <= 4000.0)
            dcb = 800.0;
        else
            dcb = (dlwbc-dzzs) * 0.2;

        dynssde = dlwbc-dzzs-dcb-dfjs;
        if (dynssde < 0.0)
            dynssde = 0.0;

        // 计算劳务报酬预缴个税
        if (dynssde <= 0.0)
            dyjgs = 0.0;
        else if (dynssde <= 20000.0)
        {
            dyjgs = dynssde * 0.2;
            nyjsl = 20;
        }
        else if (dynssde <= 50000.0)
        {
            dyjgs = dynssde * 0.3 - 2000.0;
            nyjsl = 30;
        }
        else
        {
            dyjgs = dynssde * 0.4 - 7000.0;
            nyjsl = 40;
        }
    }
    else if (dlwbc > 800.0f) // 从26年起，超过800不到1000元，没有增值税但有个税，陶良升于2026-02-18修改
    {
        dcb     = 800.0f;
        dynssde = dlwbc - dcb;
        dyjgs   = dynssde * 0.2;
        //qDebug() << "劳务报酬预缴个税：" << dyjgs;
        nyjsl   = 20;
    }

    return nyjsl;
}

// 返回true表示合并计税，返回false表示单独计税
bool GetMingsGZNZJ(double dzsr, double dAllCKX, int nffyf, double &dygz, double &dnzj, double &dMings, double& dTotalgzgs)
{
    if (dzsr <= dAllCKX)
    {
        dygz = dzsr / nffyf;
        int nygz = dygz;
        if (nygz % 50 != 0) // 往50取整
        {
            nygz += (50-(nygz%50));
            dygz = nygz;
        }

        dnzj       = 0.0;
        dMings     = 0.0;
        dTotalgzgs = 0.0;
        return true;
    }
    else
    {
        double dygzTemp = dAllCKX / nffyf; // 从最低的月工资开始递增，寻求最优的工资和个税组合，这里的月工资起步是能涵盖住每个月的社保和公积金的
        int nygz = dygzTemp;
        if (nygz % 50 != 0) // 往50取整
        {
            nygz += (50-(nygz%50));
            dygzTemp = nygz;
        }
        if (dygzTemp == 0.0)
            dygzTemp = 50.0;

        double dOptygz = 0.0;          // 最优的月工资
        dMings         = 1000000000.0; // 最少的个税，先设置为1个亿
        bool bhbjs     = false;

        if (dygzTemp*nffyf > dzsr)    // 一开始就不可能进入循环
        {
            double dgzynssde  = 0;
            double dnzjynssde = dzsr - dAllCKX;    // 年终奖应纳税所得额，这里也不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);
            bhbjs          = bhbjsTemp;
            dMings         = dyjOptgs;
            dOptygz        = dAllCKX / nffyf;
            dTotalgzgs     = 0.0;
        }

        while (true)
        {
            if (dygzTemp*nffyf > dzsr)
                break;

            double dgzynssde  = dygzTemp*nffyf - dAllCKX; // 工资部分应纳税所得额，这里不会出现负数
            double dnzjynssde = dzsr - dygzTemp*nffyf;    // 年终奖应纳税所得额，这里也不可能为负数
            double dgzgs      = 0.0; // 工资个税
            double dnzjgs     = 0.0; // 年终奖个税
            double dhbgs      = 0.0;
            double dyjOptgs   = 0.0;

            bool bhbjsTemp = GetGZOptgs(dgzynssde, dnzjynssde, dgzgs, dnzjgs, dhbgs, dyjOptgs);

            if (dyjOptgs < dMings)
            {
                dMings     = dyjOptgs;
                dOptygz    = dygzTemp;
                bhbjs      = bhbjsTemp;
                dTotalgzgs = dgzgs;
            }

            dygzTemp += 50.0; // 月工资每次按50递增
        }

        dygz = dOptygz;
        dnzj = dzsr - dygz*nffyf;

        return bhbjs;
    }
}

double GetGZGS(double dgzynssde)
{
    double dgzgs = 0.0;
    if (dgzynssde>=0.0 && dgzynssde<=36000.0)
        dgzgs = dgzynssde * 0.03;
    else if (dgzynssde>36000.0 && dgzynssde<=144000.0)
        dgzgs = dgzynssde * 0.1 - 2520.0;
    else if (dgzynssde>144000.0 && dgzynssde<=300000.0)
        dgzgs = dgzynssde * 0.2 - 16920.0;
    else if (dgzynssde>300000.0 && dgzynssde<=420000.0)
        dgzgs = dgzynssde * 0.25 - 31920.0;
    else if (dgzynssde>420000.0 && dgzynssde<=660000.0)
        dgzgs = dgzynssde * 0.3 - 52920.0;
    else if (dgzynssde>660000.0 && dgzynssde<=960000.0)
        dgzgs = dgzynssde * 0.35 - 85920.0;
    else if (dgzynssde > 960000.0)
        dgzgs = dgzynssde * 0.45 - 181920.0;

    return dgzgs;
}

double GetNZJGS(double dnzjynssde)
{
    double dnzjgs = 0.0;
    if (dnzjynssde>=0.0 && dnzjynssde<=36000.0)
        dnzjgs = dnzjynssde * 0.03;
    else if (dnzjynssde>36000.0 && dnzjynssde<=144000.0)
        dnzjgs = dnzjynssde * 0.1 - 2520.0/12.0;
    else if (dnzjynssde>144000.0 && dnzjynssde<=300000.0)
        dnzjgs = dnzjynssde * 0.2 - 16920.0/12.0;
    else if (dnzjynssde>300000.0 && dnzjynssde<=420000.0)
        dnzjgs = dnzjynssde * 0.25 - 31920.0/12.0;
    else if (dnzjynssde>420000.0 && dnzjynssde<=660000.0)
        dnzjgs = dnzjynssde * 0.3 - 52920.0/12.0;
    else if (dnzjynssde>660000.0 && dnzjynssde<=960000.0)
        dnzjgs = dnzjynssde * 0.35 - 85920.0/12.0;
    else if (dnzjynssde > 960000.0)
        dnzjgs = dnzjynssde * 0.45 - 181920.0/12.0;
    return dnzjgs;
}

// 返回true表示应该合并计税，返回false表示单独计税；返回true的时候，dhbgs是最小的个税值，返回false的时候，看dgzgs和dnzjgs的值
bool GetGZOptgs(double dgzynssde, double dnzjynssde, double &dgzgs, double &dnzjgs, double &dhbgs, double& dyjOptgs, bool bOnlyddjs/*=false*/)
{
    dgzgs  = GetGZGS(dgzynssde);
    dnzjgs = GetNZJGS(dnzjynssde);

    if (bOnlyddjs)
    {
        dhbgs    = dgzgs + dnzjgs;
        dyjOptgs = dhbgs;
        return false;
    }
    else
    {
        // 合并计税看一下
        dhbgs = GetGZGS(dgzynssde+dnzjynssde);

        bool bhbjs = false;

        QString strhbgs, strddgs;
        strhbgs.sprintf("%.2f", dhbgs);
        strddgs.sprintf("%.2f", dgzgs+dnzjgs);
        if (strhbgs == strddgs)
        {
            dyjOptgs = dgzgs + dnzjgs;
            bhbjs    = true;
        }
        else
        {
            if (dhbgs < dgzgs+dnzjgs)
            {
                dyjOptgs = dhbgs;
                bhbjs    = true;
            }
            else
            {
                dyjOptgs = dgzgs + dnzjgs;
                bhbjs    = false;
            }
        }

        return bhbjs;
    }
}

void GetGZSL_KCS(double dgzynssde, int &nsl, int &nkcs)
{
    if (dgzynssde <= 36000)
    {
        nsl  = 3;
        nkcs = 0;
    }
    else if (dgzynssde <= 144000)
    {
        nsl  = 10;
        nkcs = 2520;
    }
    else if (dgzynssde <= 300000)
    {
        nsl  = 20;
        nkcs = 16920;
    }
    else if (dgzynssde <= 420000)
    {
        nsl  = 25;
        nkcs = 31920;
    }
    else if (dgzynssde <= 660000)
    {
        nsl  = 30;
        nkcs = 52920;
    }
    else if (dgzynssde <= 960000)
    {
        nsl  = 35;
        nkcs = 85920;
    }
    else
    {
        nsl  = 45;
        nkcs = 181920;
    }
}

void GetNZJSL_KCS(double dnzj, int &nsl, int &nkcs)
{
    if (dnzj <= 36000)
    {
        nsl  = 3;
        nkcs = 0;
    }
    else if (dnzj <= 144000)
    {
        nsl  = 10;
        nkcs = 210;
    }
    else if (dnzj <= 300000)
    {
        nsl  = 20;
        nkcs = 1410;
    }
    else if (dnzj <= 420000)
    {
        nsl  = 25;
        nkcs = 2660;
    }
    else if (dnzj <= 660000)
    {
        nsl  = 30;
        nkcs = 4410;
    }
    else if (dnzj <= 960000)
    {
        nsl  = 35;
        nkcs = 7160;
    }
    else
    {
        nsl  = 45;
        nkcs = 15160;
    }
}

void GetLWBCSL_KCS(double dlwbcynssde, int &nsl, int &nkcs)
{
    if (dlwbcynssde <= 20000)
    {
        nsl  = 20;
        nkcs = 0;
    }
    else if (dlwbcynssde <= 50000)
    {
        nsl  = 30;
        nkcs = 2000;
    }
    else
    {
        nsl  = 40;
        nkcs = 7000;
    }
}

void GetGTHSL_KCS(double dlr, int &nsl, int &nkcs)
{
    if (dlr <= 30000)
    {
        nsl  = 5;
        nkcs = 0;
    }
    else if (dlr <= 90000)
    {
        nsl  = 10;
        nkcs = 1500;
    }
    else if (dlr <= 300000)
    {
        nsl  = 20;
        nkcs = 10500;
    }
    else if (dlr <= 500000)
    {
        nsl  = 30;
        nkcs = 40500;
    }
    else
    {
        nsl  = 35;
        nkcs = 65500;
    }
}

extern unsigned char IP[]={
                    58, 50, 42, 34, 26, 18, 10, 2,
                    60, 52, 44, 36, 28, 20, 12, 4,
                    62, 54, 46, 38, 30, 22, 14, 6,
                    64, 56, 48, 40, 32, 24, 16, 8,
                    57, 49, 41, 33, 25, 17, 9,  1,
                    59, 51, 43, 35, 27, 19, 11, 3,
                    61, 53, 45, 37, 29, 21, 13, 5,
                    63, 55, 47, 39, 31, 23, 15, 7
                        };

extern	unsigned char IP_1[]={
                        40, 8,  48, 16, 56, 24, 64, 32,
                        39, 7,  47, 15, 55, 23, 63, 31,
                        38, 6,  46, 14, 54, 22, 62, 30,
                        37, 5,  45, 13, 53, 21, 61, 29,
                        36, 4,  44, 12, 52, 20, 60, 28,
                        35, 3,  43, 11, 51, 19, 59, 27,
                        34, 2,  42, 10, 50, 18, 58, 26,
                        33, 1,  41, 9,  49, 17, 57, 25
                        };

extern	unsigned char  S[8][4][16] = {
    {
        {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
        {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
        {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
        {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}
    },
    {
        {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
        {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
        {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
        {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}
    },
    {
        {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
        {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
        {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
        {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}
    },
    {
        {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
        {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
        {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
        {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}
    },
    {
        {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
        {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
        {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
        {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}
    },
    {
        {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
        {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
        {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
        {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}
    },
    {
        {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
        {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
        {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
        {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}
    },
    {
        {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
        {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
        {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
        {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
    }
    };

extern	unsigned char E[] = {
                    32, 1, 2, 3, 4, 5,
                    4, 5, 6, 7, 8, 9,
                    8, 9, 10, 11, 12,13,
                    12, 13, 14, 15, 16, 17,
                    16, 17, 18, 19, 20, 21,
                    20, 21, 22, 23, 24, 25,
                    24, 25, 26, 27, 28, 29,
                    28, 29, 30, 31, 32, 1
                        };

extern	unsigned char P[] = {
                    16, 7, 20, 21,
                    29, 12, 28, 17,
                    1, 15, 23, 26,
                    5, 18, 31, 10,
                    2, 8, 24,  14,
                    32, 27, 3, 9,
                    19, 13, 30, 6,
                    22, 11, 4, 25
                        };
extern	unsigned char PC_1[]={
                    57, 49, 41, 33, 25, 17, 9,
                    1, 58, 50, 42, 34, 26, 18,
                    10, 2, 59, 51, 43, 35, 27,
                    19, 11, 3, 60, 52, 44, 36,
                    63, 55, 47, 39, 31, 23, 15,
                    7, 62, 54, 46, 38, 30, 22,
                    14, 6, 61, 53, 45, 37, 29,
                    21, 13, 5, 28, 20, 12, 4
                        };

extern	unsigned char PC_2[]={
                    14, 17, 11, 24, 1, 5,
                    3, 28, 15, 6, 21, 10,
                    23, 19, 12, 4, 26, 8,
                    16, 7, 27, 20, 13, 2,
                    41, 52, 31, 37, 47, 55,
                    30, 40, 51, 45, 33, 48,
                    44, 49, 39, 56, 34, 53,
                    46, 42, 50, 36, 29, 32
                        };
extern unsigned char rots[]= {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1, 0};
        //unsigned char rots[] = {1, 2, 4, 6, 8, 10, 12, 14, 15, 17, 19, 21, 23, 25, 27, 28};
//20090619GBA算法置换矩阵
extern	unsigned char replacematrix[5][32] = {
        {0x00,0x08,0x1D,0x01,0x0D,0x02,0x17,0x10,0x19,0x14,0x05,0x1A,0x18,0x1F,0x1E,0x12,0x0C,0x13,0x11,0x0E,0x1B,0x0B,0x1C,0x16,0x15,0x0A,0x0F,0x07,0x03,0x04,0x06,0x09},
        {0x13,0x02,0x1B,0x0B,0x17,0x1E,0x1F,0x09,0x19,0x10,0x0F,0x1D,0x0D,0x01,0x11,0x18,0x06,0x0C,0x12,0x14,0x0A,0x16,0x15,0x03,0x0E,0x1C,0x07,0x04,0x05,0x00,0x08,0x1A},
        {0x0F,0x18,0x1E,0x08,0x19,0x01,0x06,0x15,0x13,0x04,0x03,0x0C,0x0E,0x09,0x1A,0x1B,0x0D,0x12,0x0B,0x05,0x1F,0x0A,0x14,0x10,0x1D,0x11,0x00,0x16,0x1C,0x07,0x02,0x17},
        {0x04,0x18,0x1D,0x16,0x07,0x17,0x1C,0x1A,0x06,0x00,0x1F,0x14,0x0D,0x01,0x15,0x09,0x1E,0x11,0x0C,0x0A,0x08,0x03,0x19,0x0F,0x05,0x13,0x12,0x1B,0x10,0x02,0x0B,0x0E},
        {0x07,0x12,0x0B,0x0E,0x08,0x16,0x1F,0x0C,0x0F,0x15,0x06,0x14,0x03,0x11,0x1C,0x05,0x01,0x10,0x1A,0x0A,0x0D,0x1E,0x18,0x04,0x13,0x19,0x02,0x17,0x1B,0x09,0x00,0x1D}
    };

int HexToAscii(unsigned char * pHex, unsigned char * pAscii, int nLen)
{
    unsigned char Nibble[2];
    int m = 0;
    int i = 0, j = 0;
    for (i=0; i<nLen; ++i)
    {
        Nibble[0] = (pHex[i] & 0xF0) >> 4;
        Nibble[1] = pHex[i] & 0x0F;
        for (j=0; j<2; ++j)
        {
            if (Nibble[j] < 10)
                Nibble[j] += 0x30;
            else
            {
                if (Nibble[j] < 16)
                    Nibble[j] = Nibble[j] - 10 + 'A';
            }
            *pAscii++ = Nibble[j];
            ++m;
        }
    }
    return m;
}

int AsciiToHex(unsigned char * pAscii, unsigned char * pHex, int nLen)
{
    int nHexLen;
    int m = 0;
    int i = 0, j = 0;

    if (nLen % 2)
        return -1;

    nHexLen = nLen / 2;
    unsigned char Nibble[2] = {0};
    for (i=0; i<nHexLen; ++m,++i)
    {
        Nibble[0] = *pAscii++;
        if(Nibble[0]==' ')
        {
            continue;
        }
        Nibble[1] = *pAscii++;

        for (j=0; j<2; ++j)
        {
            if (Nibble[j] <= 'F' && Nibble[j] >= 'A')
                Nibble[j] = Nibble[j] - 'A' + 10;
            else
            {
                if (Nibble[j] <= 'f' && Nibble[j] >= 'a')
                    Nibble[j] = Nibble[j] - 'a' + 10;
                else
                {
                    if (Nibble[j] >= '0' && Nibble[j] <= '9')
                        Nibble [j] = Nibble[j] - '0';
                }
            }
        }
        pHex[m] = Nibble[0] << 4;
        pHex[m] |= Nibble[1];
    }

    return m;
}

QString GetMD5(const QString &strSrc)
{
    char chTemp[128]   = {0};
    char chTemp2x[256] = {0};

    string strTemp = strSrc.toStdString();
    MD5_CTX md5;
    MD5Init(&md5);
    MD5Update(&md5, (unsigned char*)(strTemp.c_str()), strTemp.length());
    MD5Final((unsigned char*)chTemp, &md5);

    HexToAscii((unsigned char*)chTemp, (unsigned char*)chTemp2x, 16);
    QString strReturn;
    strReturn.sprintf("%s", chTemp2x);
    return strReturn;
}

QString EncodeContent(QString& strQSQL, char* pKey)
{
    QString strUTF8SQL = strQSQL.toUtf8();
    string strSQL = strUTF8SQL.toStdString();
    int nCount = strSQL.length()/16;
    if (strSQL.length()%16 != 0)
    {
        int nAddCount = 16 - strSQL.length()%16;
        for (int i=0; i<nAddCount; ++i)
        {
            strSQL += ' ';
        }
        ++nCount;
    }

    aes256_context aes;
    aes256_init(&aes, (unsigned char*)pKey);
    char chOut[256] = {0};
    string strEncrypt;
    for (int i=0; i<nCount; ++i)
    {
        memset(chOut, 0x00, sizeof(chOut));
        string strData = strSQL.substr(i*16, 16);
        memcpy(chOut, strData.c_str(), strData.length());
        aes256_encrypt_ecb(&aes, (unsigned char*)chOut);
        strEncrypt += string(chOut, 16);
    }
    aes256_done(&aes);
    string strTemp = base64_encode((unsigned char*)strEncrypt.c_str(), strEncrypt.length());
    QString strBase64 = QString::fromLocal8Bit(strTemp.c_str());
    return strBase64;
}

QString EncodeBase64(QString &strContent)
{
    string strEncrypt = strContent.toUtf8().toStdString();
    string strTemp    = base64_encode((unsigned char*)strEncrypt.c_str(), strEncrypt.length());
    QString strBase64 = QString::fromLocal8Bit(strTemp.c_str());
    return strBase64;
}

QString DecodeContent(QString& strRow, char* pKey)
{
    string strDecrypt;
    string strEncrypt = base64_decode(strRow.toStdString());
    aes256_context aes;
    aes256_init(&aes, (unsigned char*)pKey);
    char chData[128] = {0};
    for (size_t i=0; i<strEncrypt.length()/16; ++i)
    {
        memset(chData, 0x00, sizeof(chData));
        memcpy(chData, strEncrypt.substr(i*16, 16).c_str(), 16);
        aes256_decrypt_ecb(&aes, (unsigned char*)chData);
        strDecrypt += string(chData, 16);
    }
    aes256_done(&aes);
    QString strReturn = QString::fromUtf8(strDecrypt.c_str(), strDecrypt.length()).trimmed(); // 去除了末尾的空格
    return strReturn;
}

QString DecodeBase64(QString &strContent)
{
    string strEncrypt = base64_decode(strContent.toStdString());
    QString strReturn = QString::fromUtf8(strEncrypt.c_str(), strEncrypt.length()).trimmed(); // 去除了末尾的空格
    return strReturn;
}

void SaveIni(QString strKey, QString strValue)
{
    QString strIniFile  = QCoreApplication::applicationDirPath() + "/bsyycw.ini";
    QSettings* settings = new QSettings(strIniFile, QSettings::IniFormat);

    settings->beginGroup("soft");
    settings->setValue(strKey, strValue);
    settings->endGroup();
    settings->sync();

    settings->deleteLater();
}

char* g_logInfo = NULL;
void WriteLog(char* szFormat, ...)
{
    static QMutex mutex;
    mutex.lock();

    QDateTime curDateTime = QDateTime::currentDateTime();
    QString strFileName;
    strFileName.sprintf("%04d%02d%02d_bsyycw.log", curDateTime.date().year(), curDateTime.date().month(), curDateTime.date().day());

    QString strFilePath = QCoreApplication::applicationDirPath();
    strFilePath += "/syylog";
    QFileInfo dirinfo(strFilePath);
    if (!dirinfo.isDir())
    {
        QDir dir(strFilePath);
        dir.mkdir(strFilePath);
    }
    QString strFileFullName = strFilePath;
    strFileFullName += "/";
    strFileFullName += strFileName;

    if (g_logInfo == NULL)
        g_logInfo = new char[81920];
    memset(g_logInfo, 0x00, 81920);
    int nListCount = 0;
    int nMaxLength = 81920;
    va_list pArgList;
    va_start(pArgList, szFormat);
    nListCount += _vsnprintf(g_logInfo+nListCount, nMaxLength-nListCount, szFormat, pArgList);
    va_end(pArgList);

    QString strLog = g_logInfo;
    strLog = strLog.toUtf8();

    QString strTime;
    strTime.sprintf("[%02d:%02d:%02d]", curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second());
    QFile file(strFileFullName);
    file.open(QIODevice::WriteOnly | QIODevice::Append);
    QTextStream text_stream(&file);
    text_stream << strTime << strLog << "\r\n";
    file.flush();
    file.close();

    mutex.unlock();
}

void movram(unsigned char* source, unsigned char* target, unsigned char length)
{
    unsigned char i;
    for(i = 0;i < length;i ++)	/*移动数据块*/
        target[i] = source[i];
}

void setbit(unsigned char* dataddr, unsigned char pos, unsigned char b0)
{
    unsigned char byte_count, bit_count, temp = 1;
    byte_count = (pos - 1) / 8;
    bit_count = 7 - ((pos - 1) % 8);
    temp <<= bit_count;
    if (b0)
        dataddr[byte_count] |= temp;
    else{
        temp = ~temp;
        dataddr[byte_count] &= temp;
    }
}

unsigned char getbit(unsigned char *dataddr, unsigned char pos)
{
    unsigned char byte_count, bit_count, temp = 1;
    byte_count = (pos - 1) / 8;
    bit_count = 7 - ((pos - 1) % 8);
    temp <<= bit_count;
    if (dataddr[byte_count] & temp)
        return 1;
    else
        return 0;
}

void selectbits(unsigned char* source, unsigned char* table, unsigned char* target, unsigned char count)
{
    unsigned char i;
    for (i = 0; i < count; i ++)
        setbit(target, i + 1, getbit(source, table[i]));

}

void shlc(unsigned char *dat)
{
    unsigned char i, b0;
    b0 = getbit(dat, 1);
    for (i = 0; i < 7; i ++){
        dat[i] <<= 1;
        if (i != 6)
            setbit(& dat[i], 8, getbit(&dat[i + 1],1));
    }
    setbit(dat, 56, getbit(dat, 28));
    setbit(dat, 28, b0);
}

void strans(unsigned char *index, unsigned char *target)
{
    unsigned char row , line , t , i, j, b0, b1;
    for (i = 0; i < 4; i ++){
        row = line = t = 0;
        setbit(&line, 7, b0 = getbit(index, i * 12 + 1));
        setbit(&line, 8, b1 = getbit(index, i * 12 + 6));
        for (j = 2; j < 6; j ++){
            setbit(&row, 3 + j, getbit(index, i * 12 + j));
        }
        t = S[i * 2][line][row];
        t <<= 4;
        line = row = 0;
        setbit(&line, 7, getbit(index, i * 12 + 7));
        setbit(&line, 8, getbit(index, i * 12 + 12));
        for (j = 2; j < 6; j ++){
            setbit(&row, 3 + j, getbit(index, i * 12 + 6 + j));
        }
        t |= S[i * 2 + 1][line][row];
        target[i] = t;
    }
}

void shrc(unsigned char *dat)
{
    unsigned char b0;
    b0 = getbit(dat, 56);
    for (int i = 6; i >= 0; i --){
        dat[i] >>= 1;
        if (i != 0)
            setbit(& dat[i], 1, getbit(&dat[i - 1], 8));
    }
    setbit(dat, 1, getbit(dat, 29));
    setbit(dat, 29, b0);
}

void des(unsigned char* dat, unsigned char* key1, unsigned char mode)
{
    unsigned char tempbuf[12], key[7];
    unsigned char i,j, count;
    void (* f)(unsigned char * dat);
    selectbits(dat, IP, tempbuf, 64);	/* 初始变换 */
    movram(tempbuf, dat, 8);
    selectbits(key1, PC_1, key, 56);	/* KEY的初始变换 */
    for (i = 0; i < 16; i ++){
        selectbits(dat + 4, E, tempbuf, 48);	/* 膨胀变换 */
        if(mode == 0){
            f = shlc;
            count = i;
        }
        else{
            count = 16 - i;
            f = shrc;
        }
        for (j = 0; j < rots[count]; j ++)	/* KEY 的移位 */
            f(key);
        selectbits(key, PC_2, tempbuf + 6, 48);	/* KEY 压缩变换 */
        XOR(tempbuf, tempbuf + 6, 6);
        strans(tempbuf, tempbuf + 6);
        selectbits(tempbuf + 6, P, tempbuf, 32);
        XOR(tempbuf, dat, 4);
        if (i < 15){
        movram(dat + 4, dat, 4);
        movram(tempbuf, dat + 4, 4);
        }
    }
    movram(tempbuf, dat, 4);
    selectbits(dat, IP_1, tempbuf, 64);
    movram(tempbuf, dat, 8);
}

void tri_des(unsigned char* dat, unsigned char* key1, unsigned char* key2, unsigned char mode)
{
    des(dat, key1, mode);
    des(dat, key2, 1 - mode);
    des(dat, key1, mode);
}

void XOR(unsigned char *sourceaddr, unsigned char *targetaddr, unsigned char length)
{
    unsigned char i;
    for (i = 0; i < length; i ++)	/* 求异或 */
        sourceaddr[i] ^= targetaddr[i];
}

unsigned char ASCHex2Hex(unsigned char bASCHex)
{
    if ((bASCHex >= '0')&& (bASCHex <= '9'))
        return bASCHex - '0';
    else if ((bASCHex >= 'a')&& (bASCHex <= 'z'))
        return bASCHex - 'a' + 0x0a;
    else if ((bASCHex >= 'A')&& (bASCHex <= 'Z'))
        return bASCHex - 'A' + 0x0a;
    return 0;
}

void AsciiToHex(unsigned char * ASCHex,int nLen, unsigned char *pHex)
{
    for (int i=0; i<nLen/2; i++)
    {
        pHex[i] = (ASCHex2Hex(ASCHex[i*2])<<4) + ASCHex2Hex(ASCHex[i*2+1]);
    }
}

QString desjs(QString& dkey, QString& jmdata, int mode)
{
    QString ret;
    unsigned char key[16],*keyasc,*mac_data;
    int keylen,jmlen;
    dkey.trimmed();
    jmdata.trimmed();
    keylen=dkey.length();
    jmlen=jmdata.length();

    keyasc=(unsigned char*)malloc((jmlen>32)?(jmlen+1):33);
    memset(keyasc, 0x00, (jmlen>32)?(jmlen+1):33);
    mac_data=(unsigned char*)malloc(jmlen/2);
    memset(mac_data, 0x00, jmlen/2);
    strcpy((char*)keyasc, dkey.toLocal8Bit().data());
    AsciiToHex(keyasc,keylen,key);     //key为密钥
    strcpy((char*)keyasc, jmdata.toLocal8Bit().data());
    AsciiToHex(keyasc,jmlen,mac_data);  //mac_data为报文
    for (int i=0;i<jmlen/16;i++) {
        if (keylen==16)   //ascii长度为16，实际为8             //for(int i=0;i<datalen/8;i++)
            des(mac_data+i*8,key,mode);                        //{
        else if (keylen==32)   //3des using 2 keys                  if (keylen==8)
            tri_des(mac_data+i*8,key,key+8,mode);              //               des(dat+i*8,key,mode);
        else {   //3des using 3 keys                                           else
            if (mode==0){                                      //                  tri_des(dat+i*8,key,key+8,mode);
                des(mac_data+i*8,key,0);
                des(mac_data+i*8,key+8,1);
                des(mac_data+i*8,key+16,0);
            }
            else{
                des(mac_data+i*8,key+16,1);
                des(mac_data+i*8,key+8,0);
                des(mac_data+i*8,key,1);
            }
        }
        HexToAscii(mac_data+i*8,keyasc+i*16,8);
    }
    keyasc[jmlen]=0x00;
    ret.sprintf("%s",keyasc);
    free(keyasc);
    free(mac_data);
    return ret;
}

//srcPath源文件文件路径，dstPath目的文件路径，coverFileIfExist文件存在是否覆盖
bool copyFile(QString srcPath, QString dstPath, bool coverFileIfExist)
{
    srcPath.replace("\\", "/");
    dstPath.replace("\\", "/");
    if (srcPath == dstPath)
        return true;

    if (!QFile::exists(srcPath)) // 源文件不存在
        return false;

    if (QFile::exists(dstPath))
        if (coverFileIfExist)
            QFile::remove(dstPath);

    if (!QFile::copy(srcPath, dstPath))
        return false;

    return true;
}

//删除文件夹
bool deleteDir(const QString &path)
{
    if (path.isEmpty())
        return false;
    QDir dir(path);
    if(!dir.exists())
        return true;

    dir.setFilter(QDir::AllEntries | QDir::NoDotAndDotDot); //设置过滤
    QFileInfoList fileList = dir.entryInfoList(); // 获取所有的文件信息
    foreach (QFileInfo file, fileList) // 遍历文件信息
    {
        if (file.isFile()) // 是文件，删除
        {
            file.dir().remove(file.fileName());
        }
        else // 递归调用函数，删除子文件夹
        {
            deleteDir(file.absoluteFilePath());
        }
    }
    return dir.rmpath(dir.absolutePath()); // 这时候文件夹已经空了，再删除文件夹本身
}

bool isDigitStr(QString src)
{
    for (QChar c : src)
    {
        if (!c.isDigit())
            return false;
    }

    return true;
}

bool isJEStr(QString& src)
{
    for (QChar c : src)
    {
        if (c.isDigit() || c=='.' || c=='-' || c=='—') // 有记账软件导出的数字带有,号
            continue;
        else
            return false;
    }

    return true;
}

bool isDateFormat(const char* formatStr)
{
    // 简单示例，判断格式字符串中是否包含日期相关的符号
    std::string format(formatStr);
    return format.find("y") != std::string::npos ||
           format.find("m") != std::string::npos ||
           format.find("d") != std::string::npos;
}


bool IsStringContentEqual(QString strA, QString strB)
{
    QString specialChars = "\n\r\t!@#$%^&*()_+-=[]{};:'\"<>,.?/ ";
    for (QChar ch : specialChars)
    {
        strA.remove(ch);
    }

    return strA == strB;
}

bool isValidEmail(const QString &email)
{
    QRegularExpression regex(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})"); // 定义邮箱地址的正则表达式
    QRegularExpressionMatch match = regex.match(email); // 执行匹配操作
    return match.hasMatch(); // 返回匹配结果
}

QStringList findTextInParentheses(const QString& input)
{
    QStringList results;
    QRegularExpression regex(R"([（(][^）)]*[）)])"); // 正则表达式，匹配英文括号和中文括号及其内的内容
    QRegularExpressionMatchIterator i = regex.globalMatch(input);

    while (i.hasNext())
    {
        QRegularExpressionMatch match = i.next();
        if (match.hasMatch())
            results.append(match.captured(0)); // 提取括号及括号内的完整内容
    }
    return results;
}

// 全角转半角函数
QString FullWidthToHalfWidth(const QString& fullWidthStr)
{
    QString halfWidthStr;
    for (const QChar& ch : fullWidthStr)
    {
        ushort code = ch.unicode();
        if (code >= 0xFF01 && code <= 0xFF5E)
            halfWidthStr.append(QChar(code - 0xFEE0)); // 全角字符（除空格）转半角字符
        else if (code == 0x3000)
            halfWidthStr.append(QChar(0x0020)); // 全角空格转半角空格
        else
            halfWidthStr.append(ch); // 其他字符保持不变
    }
    return halfWidthStr;
}

// 得到指定天数后的日期
QString GetDaysAfter(QString &currentDateStr, int nSep) // 该算法经过了验证，跨月、跨年都没问题
{
    // 检查输入格式是否正确（8位数字）
    if (currentDateStr.length() != 8)
        return ""; // 格式错误返回空字符串

    // 解析年、月、日
    int year  = currentDateStr.mid(0, 4).toInt();
    int month = currentDateStr.mid(4, 2).toInt();
    int day   = currentDateStr.mid(6, 2).toInt();

    // 创建QDate对象并检查日期有效性
    QDate currentDate(year, month, day);
    if (!currentDate.isValid())
        return ""; // 无效日期返回空字符串

    // 计算days天后的日期
    QDate futureDate = currentDate.addDays(nSep);

    // 格式化为"yyyyMMdd"字符串并返回
    return futureDate.toString("yyyyMMdd");
}

// 得到3天后的时间
QString Get3DaysAfter(QString &strCurrentDate)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nNextYear  = 0;
    int nNextMonth = 0;
    int nNextDay   = 0;
    if (nMonth==12 && (nDate==31||nDate==30||nDate==29))
    {
        nNextYear  = nYear + 1;
        nNextMonth = 1;
        switch (nDate)
        {
        case 31:
            nNextDay = 3;
            break;
        case 30:
            nNextDay = 2;
            break;
        case 29:
            nNextDay = 1;
            break;
        default:
            break;
        }
    }
    else
    {
        nNextYear = nYear;
        if (nMonth == 2)
        {
            if (nDate <= 25)
            {
                nNextMonth = nMonth;
                nNextDay   = nDate + 3;
            }
            else if (nDate == 26) // 往后3天是29号了
            {
                if (nYear%4==0 && (nYear%100!=0 || nYear%400==0)) // 是闰年
                {
                    nNextMonth = nMonth;
                    nNextDay   = nDate + 3; // 就是29号
                }
                else
                {
                    nNextMonth = nMonth+1;
                    nNextDay   = 1; // 就是下个月1号
                }
            }
            else // 27、28、29号的情况
            {
                if (nYear%4==0 && (nYear%100!=0 || nYear%400==0)) // 是闰年
                {
                    nNextMonth = nMonth+1;
                    nNextDay   = (nDate + 3) % 29;
                }
                else
                {
                    nNextMonth = nMonth+1;
                    nNextDay   = (nDate + 3) % 28;
                }
            }
        }

        if ((nMonth<=7&&nMonth%2==1&&nDate>=29) || (nMonth>=8&&nMonth%2==0&&nDate>=29))
        {
            nNextMonth = nMonth + 1;
            nNextDay   = (nDate+3)%31;
        }
        else if ((nMonth<=7&&nMonth%2==0&&nDate>=28) || (nMonth>=8&&nMonth%2==1&&nDate>=28))
        {
            nNextMonth = nMonth + 1;
            nNextDay   = (nDate+3)%30;
        }
        else
        {
            nNextMonth = nMonth;
            nNextDay   = nDate + 3;
        }
    }

    QString strNext;
    strNext.sprintf("%04d%02d%02d", nNextYear, nNextMonth, nNextDay);
    return strNext;
}

QString GetMonthLastDay(QString &strCurrentDate)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(5, 2).toInt();
    int nDate  = strCurrentDate.mid(8, 2).toInt();

    if (nMonth == 2)
    {
        if (nYear%4==0 && (nYear%100!=0 || nYear%400==0)) // 是闰年
            nDate = 29;
        else
            nDate = 28;
    }
    else
    {
        if (((nMonth<=7)&&(nMonth%2==1)) || ((nMonth>=8)&&(nMonth%2==0)))
            nDate = 31;
        else
            nDate = 30;
    }

    QString strReturn;
    strReturn.sprintf("%04d-%02d-%02d", nYear, nMonth, nDate);
    return strReturn;
}

// 得到下一天
QString GetNextDay(QString& strCurrentDate)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nNextYear  = 0;
    int nNextMonth = 0;
    int nNextDay   = 0;
    if (nMonth==12 && nDate==31)
    {
        nNextYear  = nYear + 1;
        nNextMonth = 1;
        nNextDay   = 1;
    }
    else
    {
        nNextYear = nYear;
        if (nMonth == 2)
        {
            if (nDate == 28)
            {
                if (nYear%4==0 && (nYear%100!=0 || nYear%400==0)) // 是闰年
                {
                    nNextMonth = nMonth;
                    nNextDay = nDate + 1;
                }
                else
                {
                    nNextMonth = nMonth + 1;
                    nNextDay   = 1;
                }
            }
            else if (nDate == 29)
            {
                nNextMonth = nMonth + 1;
                nNextDay   = 1;
            }
            else
            {
                nNextMonth = nMonth;
                nNextDay   = nDate + 1;
            }
        }
        if ((nMonth<=7&&nMonth%2==1&&nDate==31) || (nMonth<=7&&nMonth%2==0&&nDate==30) || (nMonth>=8&&nMonth%2==0&&nDate==31) || (nMonth>=8&&nMonth%2==1&&nDate==30))
        {
            nNextMonth = nMonth + 1;
            nNextDay   = 1;
        }
        else
        {
            nNextMonth = nMonth;
            nNextDay   = nDate + 1;
        }
    }

    QString strNext;
    strNext.sprintf("%04d%02d%02d", nNextYear, nNextMonth, nNextDay);
    return strNext;
}

QString GetTriple365DaysAfter(QString &strCurrentDate)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nNextYear  = 0;
    int nNextMonth = 0;
    int nNextDay   = 0;
    if (nDate == 1)
    {
        if (nMonth == 1)
        {
            nNextYear  = nYear+2;
            nNextMonth = 12;
            nNextDay   = 31;
        }
        else
        {
            nNextYear  = nYear + 3;
            nNextMonth = nMonth - 1;
            if (nNextMonth == 2)
            {
                if (nNextYear%4==0 && (nNextYear%100!=0 || nNextYear%400==0)) // 是闰年
                    nNextDay = 29;
                else
                    nNextDay = 28;
            }
            else if ((nNextMonth<=7&&nNextMonth%2==1) || (nNextMonth>=8&&nNextMonth%2==0))
                nNextDay = 31;
            else
                nNextDay = 30;
        }
    }
    else
    {
        nNextYear  = nYear + 3;
        nNextMonth = nMonth;
        nNextDay   = nDate - 1;
    }

    QString strNext;
    strNext.sprintf("%04d%02d%02d", nNextYear, nNextMonth, nNextDay);
    return strNext;
}

// 时间延长365天
QString Get365DaysAfter(QString& strCurrentDate)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nNextYear  = 0;
    int nNextMonth = 0;
    int nNextDay   = 0;
    if (nDate == 1)
    {
        if (nMonth == 1)
        {
            nNextYear  = nYear;
            nNextMonth = 12;
            nNextDay   = 31;
        }
        else
        {
            nNextYear  = nYear + 1;
            nNextMonth = nMonth - 1;
            if (nNextMonth == 2)
            {
                if (nNextYear%4==0 && (nNextYear%100!=0 || nNextYear%400==0)) // 是闰年
                    nNextDay = 29;
                else
                    nNextDay = 28;
            }
            else if ((nNextMonth<=7&&nNextMonth%2==1) || (nNextMonth>=8&&nNextMonth%2==0))
                nNextDay = 31;
            else
                nNextDay = 30;
        }
    }
    else
    {
        nNextYear  = nYear + 1;
        nNextMonth = nMonth;
        nNextDay   = nDate - 1;
    }

    QString strNext;
    strNext.sprintf("%04d%02d%02d", nNextYear, nNextMonth, nNextDay);
    return strNext;
}

QString GetXMonthLastDay(QString &strCurrentDate, int nMonthAfter)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();

    int nNextYear  = 0;
    int nNextMonth = 0;
    int nNextDate  = 0;

    if ((nMonth+nMonthAfter-1)/12 > 0) // 到下一年了
    {
        nNextYear  = nYear + (nMonth+nMonthAfter-1)/12;
        nNextMonth = nMonth+nMonthAfter-1-12*((nMonth+nMonthAfter-1)/12);
        if (nNextMonth == 0)
        {
            --nNextYear;
            nNextMonth = 12;
        }
    }
    else // 还是当年
    {
        nNextYear  = nYear;
        nNextMonth = nMonth+nMonthAfter-1;
    }

    if (nNextMonth == 2)
    {
        if (nNextYear%4==0 && (nNextYear%100!=0 || nNextYear%400==0)) // 是闰年
            nNextDate = 29;
        else
            nNextDate = 28;
    }
    else
    {
        if ((nNextMonth<=7&&nNextMonth%2==1) || (nNextMonth>=8&&nNextMonth%2==0))
            nNextDate = 31;
        else
            nNextDate = 30;
    }

    QString strDate;
    strDate.sprintf("%04d%02d%02d", nNextYear, nNextMonth, nNextDate);
    return strDate;
}

QString GetXYearBefore(QString& strCurrentDate, int nYearBefore)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nBeforeYear  = nYear - nYearBefore;
    int nBeforeMonth = nMonth;
    int nBeforeDate  = nDate;
    if (nBeforeMonth==2 && nBeforeDate==29) // 闰年的29号
    {
        if (nBeforeYear%4==0 && (nBeforeYear%100!=0 || nBeforeYear%400==0)) // 是闰年
            nBeforeDate = 29;
        else
            nBeforeDate = 28;
    }

    QString strBefore;
    strBefore.sprintf("%04d%02d%02d", nBeforeYear, nBeforeMonth, nBeforeDate);
    return strBefore;
}

// 得到指定延长月份的某一天
QString GetXMonthAfter(QString& strCurrentDate, int nMonthAfter)
{
    int nYear  = strCurrentDate.mid(0, 4).toInt();
    int nMonth = strCurrentDate.mid(4, 2).toInt();
    int nDate  = strCurrentDate.mid(6, 2).toInt();

    int nNextYear  = 0;
    int nNextMonth = 0;
    int nNextDate  = 0;
    if (nDate == 1) // 是1号，那么1一个月之后，还是在本月，是本月的最后一天
    {
        if ((((nMonth+nMonthAfter-1)) % 12) != 0) // 到下一年了
        {
            nNextYear  = nYear + (nMonth+nMonthAfter-1)/12;
            nNextMonth = (nMonth+nMonthAfter-1)%12;
        }
        else
        {
            nNextYear  = nYear + (nMonth+nMonthAfter-1)/12 - 1;
            nNextMonth = 12;
        }

        if (nNextMonth == 2)
        {
            if (nNextYear%4==0 && (nNextYear%100!=0 || nNextYear%400==0)) // 是闰年
                nNextDate = 29;
            else
                nNextDate = 28;
        }
        else
        {
            if ((nNextMonth<=7&&nNextMonth%2==1) || (nNextMonth>=8&&nNextMonth%2==0))
                nNextDate = 31;
            else
                nNextDate = 30;
        }
    }
    else
    {
        if (((nMonth+nMonthAfter) % 12) != 0) // 到下一年了
        {
            nNextYear  = nYear + (nMonth+nMonthAfter)/12;
            nNextMonth = (nMonth+nMonthAfter)%12;
        }
        else // 还是当年
        {
            nNextYear  = nYear + (nMonth+nMonthAfter)/12 - 1;
            nNextMonth = 12;
        }

        if (nNextMonth == 2)
        {
            if (nDate-1 > 28) // 30、31号的特殊处理
            {
                if (nNextYear%4==0 && (nNextYear%100!=0 || nNextYear%400==0)) // 是闰年
                    nNextDate = 29;
                else
                    nNextDate = 28;
            }
            else
                nNextDate = nDate - 1;
        }
        else
            nNextDate = nDate - 1;
    }


    QString strNext;
    strNext.sprintf("%04d%02d%02d", nNextYear, nNextMonth, nNextDate);
    return strNext;
}

bool IsValidNsrsbh(QString strSBH)
{
    if (strSBH.length() != 18)
        return false;

    QString strCheck = "0123456789ABCDEFGHJKLMNPQRTUWXY";
    int nBit[] = {1, 3, 9, 27, 19, 26, 16, 17, 20, 29, 25, 13, 8, 24, 10, 30, 28};

    int nSum = 0;
    unsigned char chTemp[8] = {0};
    QString strThisSBH = strSBH;
    strThisSBH.toUpper();
    for (int i=0; i<17; ++i)
    {
        nSum += nBit[i] * strCheck.indexOf(strThisSBH.mid(i, 1));
    }

    int n18 = 31 - (nSum%31);
    if (n18 == 31)
        n18 = 0;

    QString str18 = strCheck;
    str18 = str18.mid(n18, 1);
    return str18 == strThisSBH.mid(17, 1);
}

bool IsValidSFZ(QString strSFZ)
{
    if (strSFZ.length()!=18 && strSFZ.length()!=20)
        return false;

    QString strCheck = "10X98765432";
    int nBitSFZ[] = {7, 9, 10, 5, 8, 4, 2, 1, 6, 3, 7, 9, 10, 5, 8, 4, 2};

    QString strThisSFZ = strSFZ.left(18);
    strThisSFZ.toUpper();
    int nSum = 0;
    for (int i=0; i<17; ++i)
    {
        nSum += nBitSFZ[i] * strThisSFZ.mid(i, 1).toInt();
    }

    nSum %= 11;
    QString str18 = strCheck;
    str18 = str18.mid(nSum, 1);
    return str18 == strThisSFZ.mid(17, 1);
}

QString GetAreaName(QString& strAreaId)
{
    QString strAreaName;

    if (strAreaId.isEmpty())
        strAreaName = "";
    else
    {
        if (strAreaId.length() >= 7)
        {
            int nMid = strAreaId.mid(1, 6).toInt();
            switch (nMid)
            {
            case 230102:
                strAreaName = "黑龙江哈尔滨道里区";
                break;
            case 230103:
                strAreaName = "黑龙江哈尔滨南岗区";
                break;
            case 230104:
                strAreaName = "黑龙江哈尔滨道外区";
                break;
            case 230108:
                strAreaName = "黑龙江哈尔滨平房区";
                break;
            case 230109:
                strAreaName = "黑龙江哈尔滨松北区";
                break;
            case 230110:
                strAreaName = "黑龙江哈尔滨香坊区";
                break;
            case 230111:
                strAreaName = "黑龙江哈尔滨呼兰区";
                break;
            case 230112:
                strAreaName = "黑龙江哈尔滨阿城区";
                break;
            case 230123:
                strAreaName = "黑龙江哈尔滨依兰县";
                break;
            case 230124:
                strAreaName = "黑龙江哈尔滨方正县";
                break;
            case 230125:
                strAreaName = "黑龙江哈尔滨宾县";
                break;
            case 230126:
                strAreaName = "黑龙江哈尔滨巴彦县";
                break;
            case 230127:
                strAreaName = "黑龙江哈尔滨木兰县";
                break;
            case 230128:
                strAreaName = "黑龙江哈尔滨通河县";
                break;
            case 230129:
                strAreaName = "黑龙江哈尔滨延寿县";
                break;
            case 230182:
                strAreaName = "黑龙江哈尔滨双城市";
                break;
            case 230183:
                strAreaName = "黑龙江哈尔滨尚志市";
                break;
            case 230184:
                strAreaName = "黑龙江哈尔滨五常市";
                break;
            case 230202:
                strAreaName = "黑龙江齐齐哈尔龙沙区";
                break;
            case 230203:
                strAreaName = "黑龙江齐齐哈尔建华区";
                break;
            case 230204:
                strAreaName = "黑龙江齐齐哈尔铁峰区";
                break;
            case 230205:
                strAreaName = "黑龙江齐齐哈尔昂昂溪区";
                break;
            case 230206:
                strAreaName = "黑龙江齐齐哈尔富拉尔基区";
                break;
            case 230207:
                strAreaName = "黑龙江齐齐哈尔碾子山区";
                break;
            case 230208:
                strAreaName = "黑龙江齐齐哈尔梅里斯达斡尔族区";
                break;
            case 230221:
                strAreaName = "黑龙江齐齐哈尔龙江县";
                break;
            case 230223:
                strAreaName = "黑龙江齐齐哈尔依安县";
                break;
            case 230224:
                strAreaName = "黑龙江齐齐哈尔泰来县";
                break;
            case 230225:
                strAreaName = "黑龙江齐齐哈尔甘南县";
                break;
            case 230227:
                strAreaName = "黑龙江齐齐哈尔富裕县";
                break;
            case 230229:
                strAreaName = "黑龙江齐齐哈尔克山县";
                break;
            case 230230:
                strAreaName = "黑龙江齐齐哈尔克东县";
                break;
            case 230231:
                strAreaName = "黑龙江齐齐哈尔拜泉县";
                break;
            case 230281:
                strAreaName = "黑龙江齐齐哈尔呐河市";
                break;
            case 230302:
                strAreaName = "黑龙江鸡西鸡冠区";
                break;
            case 230303:
                strAreaName = "黑龙江鸡西恒山区";
                break;
            case 230304:
                strAreaName = "黑龙江鸡西滴道区";
                break;
            case 230305:
                strAreaName = "黑龙江鸡西梨树区";
                break;
            case 230306:
                strAreaName = "黑龙江鸡西城子河区";
                break;
            case 230307:
                strAreaName = "黑龙江鸡西麻山区";
                break;
            case 230321:
                strAreaName = "黑龙江鸡西鸡东县";
                break;
            case 230381:
                strAreaName = "黑龙江鸡西虎林市";
                break;
            case 230382:
                strAreaName = "黑龙江鸡西密山市";
                break;
            case 230402:
                strAreaName = "黑龙江鹤岗向阳区";
                break;
            case 230403:
                strAreaName = "黑龙江鹤岗工农区";
                break;
            case 230404:
                strAreaName = "黑龙江鹤岗南山区";
                break;
            case 230405:
                strAreaName = "黑龙江鹤岗兴安区";
                break;
            case 230406:
                strAreaName = "黑龙江鹤岗东山区";
                break;
            case 230407:
                strAreaName = "黑龙江鹤岗兴山区";
                break;
            case 230421:
                strAreaName = "黑龙江鹤岗萝北县";
                break;
            case 230422:
                strAreaName = "黑龙江鹤岗绥滨县";
                break;
            case 230502:
                strAreaName = "黑龙江双鸭山尖山区";
                break;
            case 230503:
                strAreaName = "黑龙江双鸭山岭东区";
                break;
            case 230505:
                strAreaName = "黑龙江双鸭山四方台区";
                break;
            case 230506:
                strAreaName = "黑龙江双鸭山宝山区";
                break;
            case 230521:
                strAreaName = "黑龙江双鸭山集贤县";
                break;
            case 230522:
                strAreaName = "黑龙江双鸭山友谊县";
                break;
            case 230523:
                strAreaName = "黑龙江双鸭山宝清县";
                break;
            case 230524:
                strAreaName = "黑龙江双鸭山饶河县";
                break;
            case 230602:
                strAreaName = "黑龙江大庆萨尔图区";
                break;
            case 230603:
                strAreaName = "黑龙江大庆萨龙凤区";
                break;
            case 230604:
                strAreaName = "黑龙江大庆让胡路区";
                break;
            case 230605:
                strAreaName = "黑龙江大庆红岗区";
                break;
            case 230606:
                strAreaName = "黑龙江大庆大同区";
                break;
            case 230621:
                strAreaName = "黑龙江大庆肇州县";
                break;
            case 230622:
                strAreaName = "黑龙江大庆肇源县";
                break;
            case 230623:
                strAreaName = "黑龙江大庆林甸县";
                break;
            case 230624:
                strAreaName = "黑龙江大庆尔伯特蒙古族自治县";
                break;
            case 230702:
                strAreaName = "黑龙江伊春伊春区";
                break;
            case 230703:
                strAreaName = "黑龙江伊春南岔区";
                break;
            case 230704:
                strAreaName = "黑龙江伊春友好区";
                break;
            case 230705:
                strAreaName = "黑龙江伊春西林区";
                break;
            case 230706:
                strAreaName = "黑龙江伊春翠峦区";
                break;
            case 230707:
                strAreaName = "黑龙江伊春新青区";
                break;
            case 230708:
                strAreaName = "黑龙江伊春美溪区";
                break;
            case 230709:
                strAreaName = "黑龙江伊春金山屯区";
                break;
            case 230710:
                strAreaName = "黑龙江伊春五营区";
                break;
            case 230711:
                strAreaName = "黑龙江伊春乌马河区";
                break;
            case 230712:
                strAreaName = "黑龙江伊春汤旺河区";
                break;
            case 230713:
                strAreaName = "黑龙江伊春带岭区";
                break;
            case 230714:
                strAreaName = "黑龙江伊春乌伊岭区";
                break;
            case 230715:
                strAreaName = "黑龙江伊春红星区";
                break;
            case 230716:
                strAreaName = "黑龙江伊春上甘岭区";
                break;
            case 230722:
                strAreaName = "黑龙江伊春嘉荫区";
                break;
            case 230781:
                strAreaName = "黑龙江伊春铁力市";
                break;
            case 230803:
                strAreaName = "黑龙江佳木斯向阳区";
                break;
            case 230804:
                strAreaName = "黑龙江佳木斯前进区";
                break;
            case 230805:
                strAreaName = "黑龙江佳木斯东风区";
                break;
            case 230811:
                strAreaName = "黑龙江佳木斯郊区";
                break;
            case 230822:
                strAreaName = "黑龙江佳木斯桦南县";
                break;
            case 230826:
                strAreaName = "黑龙江佳木斯桦川县";
                break;
            case 230828:
                strAreaName = "黑龙江佳木斯汤原县";
                break;
            case 230833:
                strAreaName = "黑龙江佳木斯抚远县";
                break;
            case 230881:
                strAreaName = "黑龙江佳木斯同江市";
                break;
            case 230882:
                strAreaName = "黑龙江佳木斯富锦市";
                break;
            case 230902:
                strAreaName = "黑龙江七台河市新兴区";
                break;
            case 230903:
                strAreaName = "黑龙江七台河市桃山区";
                break;
            case 230904:
                strAreaName = "黑龙江七台河市茄子河区";
                break;
            case 230921:
                strAreaName = "黑龙江七台河市勃利县";
                break;
            case 231002:
                strAreaName = "黑龙江牡丹江东安区";
                break;
            case 231003:
                strAreaName = "黑龙江牡丹江阳明去";
                break;
            case 231004:
                strAreaName = "黑龙江牡丹江爱民区";
                break;
            case 231005:
                strAreaName = "黑龙江牡丹江西安区";
                break;
            case 231024:
                strAreaName = "黑龙江牡丹江东宁县";
                break;
            case 231025:
                strAreaName = "黑龙江牡丹江林口县";
                break;
            case 231081:
                strAreaName = "黑龙江牡丹江绥芬河市";
                break;
            case 231083:
                strAreaName = "黑龙江牡丹江海林市";
                break;
            case 231084:
                strAreaName = "黑龙江牡丹江宁安市";
                break;
            case 231085:
                strAreaName = "黑龙江牡丹江穆棱市";
                break;
            case 231102:
                strAreaName = "黑龙江黑河爱辉区";
                break;
            case 231121:
                strAreaName = "黑龙江黑河嫩江县";
                break;
            case 231123:
                strAreaName = "黑龙江黑河逊克县";
                break;
            case 231124:
                strAreaName = "黑龙江黑河孙吴县";
                break;
            case 231181:
                strAreaName = "黑龙江黑河北安市";
                break;
            case 231182:
                strAreaName = "黑龙江黑河五大连池市";
                break;
            case 231202:
                strAreaName = "黑龙江绥化北林区";
                break;
            case 231221:
                strAreaName = "黑龙江绥化望奎县";
                break;
            case 231222:
                strAreaName = "黑龙江绥化兰西县";
                break;
            case 231223:
                strAreaName = "黑龙江绥化青冈县";
                break;
            case 231224:
                strAreaName = "黑龙江绥化庆安县";
                break;
            case 231225:
                strAreaName = "黑龙江绥化明水县";
                break;
            case 231226:
                strAreaName = "黑龙江绥化绥棱县";
                break;
            case 231281:
                strAreaName = "黑龙江绥化安达市";
                break;
            case 231282:
                strAreaName = "黑龙江绥化肇东市";
                break;
            case 231283:
                strAreaName = "黑龙江绥化海伦市";
                break;
            case 232721:
                strAreaName = "黑龙江大兴安岭地区呼玛县";
                break;
            case 232722:
                strAreaName = "黑龙江大兴安岭地区塔河县";
                break;
            case 232723:
                strAreaName = "黑龙江大兴安岭地区漠河县";
                break;
            case 420102:
                strAreaName = "湖北武汉江岸区";
                break;
            case 420103:
                strAreaName = "湖北武汉江汉区";
                break;
            case 420104:
                strAreaName = "湖北武汉硚口区";
                break;
            case 420105:
                strAreaName = "湖北武汉汉阳区";
                break;
            case 420106:
                strAreaName = "湖北武汉武昌区";
                break;
            case 420107:
                strAreaName = "湖北武汉青山区";
                break;
            case 420110:
                strAreaName = "湖北武汉经济开发区";
                break;
            case 420111:
                strAreaName = "湖北武汉洪山区";
                break;
            case 420112:
                strAreaName = "湖北武汉东西湖区";
                break;
            case 420113:
                strAreaName = "湖北武汉汉南区";
                break;
            case 420114:
                strAreaName = "湖北武汉蔡甸区";
                break;
            case 420115:
                strAreaName = "湖北武汉江夏区";
                break;
            case 420116:
                strAreaName = "湖北武汉黄陂区";
                break;
            case 420117:
                strAreaName = "湖北武汉新洲区";
                break;
            case 420120:
                strAreaName = "湖北武汉东湖生态旅游风景区";
                break;
            case 420181:
                strAreaName = "湖北武汉化学工业区";
                break;
            case 420202:
                strAreaName = "湖北黄石黄石港区";
                break;
            case 420203:
                strAreaName = "湖北黄石西寨山区";
                break;
            case 420204:
                strAreaName = "湖北黄石下陆区";
                break;
            case 420205:
                strAreaName = "湖北黄石铁山区";
                break;
            case 420222:
                strAreaName = "湖北黄石阳新县";
                break;
            case 420281:
                strAreaName = "湖北黄石大冶市";
                break;
            case 420301:
                strAreaName = "湖北十堰张湾区";
                break;
            case 420302:
                strAreaName = "湖北十堰茅箭区";
                break;
            case 420303:
                strAreaName = "湖北十堰张湾区";
                break;
            case 420321:
                strAreaName = "湖北十堰郧县";
                break;
            case 420322:
                strAreaName = "湖北十堰郧西县";
                break;
            case 420323:
                strAreaName = "湖北十堰竹山县";
                break;
            case 420324:
                strAreaName = "湖北十堰竹溪县";
                break;
            case 420325:
                strAreaName = "湖北十堰房县";
                break;
            case 420381:
                strAreaName = "湖北十堰丹江口市";
                break;
            case 420393:
                strAreaName = "湖北十堰茅箭区";
                break;
            case 420502:
                strAreaName = "湖北宜昌西陵区";
                break;
            case 420503:
                strAreaName = "湖北宜昌伍家岗区";
                break;
            case 420504:
                strAreaName = "湖北宜昌点军区";
                break;
            case 420505:
                strAreaName = "湖北宜昌猇亭区";
                break;
            case 420506:
                strAreaName = "湖北宜昌夷陵区";
                break;
            case 420525:
                strAreaName = "湖北宜昌远安县";
                break;
            case 420526:
                strAreaName = "湖北宜昌兴山县";
                break;
            case 420527:
                strAreaName = "湖北宜昌秭归县";
                break;
            case 420528:
                strAreaName = "湖北宜昌长阳土家族自治县";
                break;
            case 420529:
                strAreaName = "湖北宜昌五峰土家族自治县";
                break;
            case 420581:
                strAreaName = "湖北宜昌宜都市";
                break;
            case 420582:
                strAreaName = "湖北宜昌当阳市";
                break;
            case 420583:
                strAreaName = "湖北宜昌枝江市";
                break;
            case 420597:
                strAreaName = "湖北宜昌高新区";
                break;
            case 420602:
                strAreaName = "湖北襄阳襄城区";
                break;
            case 420606:
                strAreaName = "湖北襄阳樊城区";
                break;
            case 420607:
                strAreaName = "湖北襄阳襄州区";
                break;
            case 420624:
                strAreaName = "湖北襄阳南漳县";
                break;
            case 420625:
                strAreaName = "湖北襄阳谷城县";
                break;
            case 420626:
                strAreaName = "湖北襄阳保康县";
                break;
            case 420682:
                strAreaName = "湖北襄阳老河口市";
                break;
            case 420683:
                strAreaName = "湖北襄阳枣阳市";
                break;
            case 420684:
                strAreaName = "湖北襄阳宜城市";
                break;
            case 420691:
                strAreaName = "湖北襄阳东津新区（经开区）";
                break;
            case 420702:
                strAreaName = "湖北鄂州梁子湖区";
                break;
            case 420703:
                strAreaName = "湖北鄂州华容区";
                break;
            case 420704:
                strAreaName = "湖北鄂州鄂城区";
                break;
            case 420798:
                strAreaName = "湖北鄂州葛店开发区";
                break;
            case 420802:
                strAreaName = "湖北荆门东宝区";
                break;
            case 420804:
                strAreaName = "湖北荆门掇刀区";
                break;
            case 420805:
                strAreaName = "湖北荆门东宝区";
                break;
            case 420821:
                strAreaName = "湖北荆门京山县";
                break;
            case 420822:
                strAreaName = "湖北荆门沙洋县";
                break;
            case 420881:
                strAreaName = "湖北荆门钟祥市";
                break;
            case 420902:
                strAreaName = "湖北孝感孝南区";
                break;
            case 420921:
                strAreaName = "湖北孝感孝昌县";
                break;
            case 420922:
                strAreaName = "湖北孝感大悟县";
                break;
            case 420923:
                strAreaName = "湖北孝感云梦县";
                break;
            case 420981:
                strAreaName = "湖北孝感应城市";
                break;
            case 420982:
                strAreaName = "湖北孝感安陆市";
                break;
            case 420984:
                strAreaName = "湖北孝感汉川市";
                break;
            case 421002:
                strAreaName = "湖北荆州沙市区";
                break;
            case 421003:
                strAreaName = "湖北荆州荆州区";
                break;
            case 421022:
                strAreaName = "湖北荆州公安县";
                break;
            case 421023:
                strAreaName = "湖北荆州监利县";
                break;
            case 421024:
                strAreaName = "湖北荆州江陵县";
                break;
            case 421081:
                strAreaName = "湖北荆州石首市";
                break;
            case 421083:
                strAreaName = "湖北荆州洪湖市";
                break;
            case 421087:
                strAreaName = "湖北荆州松滋市";
                break;
            case 421102:
                strAreaName = "湖北黄冈黄州区";
                break;
            case 421121:
                strAreaName = "湖北黄冈团风县";
                break;
            case 421122:
                strAreaName = "湖北黄冈红安县";
                break;
            case 421123:
                strAreaName = "湖北黄冈罗田县";
                break;
            case 421124:
                strAreaName = "湖北黄冈英山县";
                break;
            case 421125:
                strAreaName = "湖北黄冈浠水县";
                break;
            case 421126:
                strAreaName = "湖北黄冈蕲春县";
                break;
            case 421127:
                strAreaName = "湖北黄冈黄梅县";
                break;
            case 421181:
                strAreaName = "湖北黄冈麻城市";
                break;
            case 421182:
                strAreaName = "湖北黄冈武穴市";
                break;
            case 421202:
                strAreaName = "湖北咸宁咸安区";
                break;
            case 421221:
                strAreaName = "湖北咸宁嘉鱼县";
                break;
            case 421222:
                strAreaName = "湖北咸宁通城县";
                break;
            case 421223:
                strAreaName = "湖北咸宁崇阳县";
                break;
            case 421224:
                strAreaName = "湖北咸宁通山县";
                break;
            case 421281:
                strAreaName = "湖北咸宁赤壁市";
                break;
            case 421297:
                strAreaName = "湖北咸宁咸安区";
                break;
            case 421303:
                strAreaName = "湖北随州曾都区";
                break;
            case 421321:
                strAreaName = "湖北随州随县";
                break;
            case 421381:
                strAreaName = "湖北随州广水市";
                break;
            case 421398:
                strAreaName = "湖北随州高新区";
                break;
            case 422802:
                strAreaName = "湖北恩施利川市";
                break;
            case 422822:
                strAreaName = "湖北恩施建始县";
                break;
            case 422823:
                strAreaName = "湖北恩施巴东县";
                break;
            case 422825:
                strAreaName = "湖北恩施宜恩县";
                break;
            case 422826:
                strAreaName = "湖北恩施咸丰县";
                break;
            case 422827:
                strAreaName = "湖北恩施来凤县";
                break;
            case 422828:
                strAreaName = "湖北恩施鹤峰县";
                break;
            case 429004:
                strAreaName = "湖北仙桃市";
                break;
            case 429005:
                strAreaName = "湖北潜江市";
                break;
            case 429006:
                strAreaName = "湖北天门市";
                break;
            case 429021:
                strAreaName = "湖北神农架林区";
                break;
            case 510104:
                strAreaName = "四川成都锦江区";
                break;
            case 510105:
                strAreaName = "四川成都青羊区";
                break;
            case 510106:
                strAreaName = "四川成都金牛区";
                break;
            case 510107:
                strAreaName = "四川成都武侯区";
                break;
            case 510108:
                strAreaName = "四川成都成华区";
                break;
            case 510112:
                strAreaName = "四川成都龙泉驿区";
                break;
            case 510113:
                strAreaName = "四川成都青白江区";
                break;
            case 510114:
                strAreaName = "四川成都新都区";
                break;
            case 510115:
                strAreaName = "四川成都温江区";
                break;
            case 510121:
                strAreaName = "四川成都金堂县";
                break;
            case 510122:
                strAreaName = "四川成都双流县";
                break;
            case 510124:
                strAreaName = "四川成都郫县";
                break;
            case 510129:
                strAreaName = "四川成都大邑县";
                break;
            case 510131:
                strAreaName = "四川成都蒲江县";
                break;
            case 510132:
                strAreaName = "四川成都新津县";
                break;
            case 510181:
                strAreaName = "四川成都都江堰市";
                break;
            case 510182:
                strAreaName = "四川成都彭州市";
                break;
            case 510183:
                strAreaName = "四川成都邛崃市";
                break;
            case 510184:
                strAreaName = "四川成都崇州市";
                break;
            case 510302:
                strAreaName = "四川自贡自流井区";
                break;
            case 510303:
                strAreaName = "四川自贡贡井区";
                break;
            case 510304:
                strAreaName = "四川自贡大安区";
                break;
            case 510311:
                strAreaName = "四川自贡沿滩区";
                break;
            case 510321:
                strAreaName = "四川自贡荣县";
                break;
            case 510322:
                strAreaName = "四川自贡富顺县";
                break;
            case 510402:
                strAreaName = "四川攀枝花东区";
                break;
            case 510403:
                strAreaName = "四川攀枝花西区";
                break;
            case 510411:
                strAreaName = "四川攀枝花仁和区";
                break;
            case 510421:
                strAreaName = "四川攀枝花米易县";
                break;
            case 510422:
                strAreaName = "四川攀枝花盐边县";
                break;
            case 510502:
                strAreaName = "四川泸州江阳区";
                break;
            case 510503:
                strAreaName = "四川泸州纳溪区";
                break;
            case 510504:
                strAreaName = "四川泸州龙马潭区";
                break;
            case 510521:
                strAreaName = "四川泸州泸县";
                break;
            case 510522:
                strAreaName = "四川泸州合江县";
                break;
            case 510524:
                strAreaName = "四川泸州叙永县";
                break;
            case 510525:
                strAreaName = "四川泸州古蔺县";
                break;
            case 510603:
                strAreaName = "四川德阳旌阳区";
                break;
            case 510623:
                strAreaName = "四川德阳中江县";
                break;
            case 510626:
                strAreaName = "四川德阳罗江县";
                break;
            case 510681:
                strAreaName = "四川德阳广汉市";
                break;
            case 510682:
                strAreaName = "四川德阳什邡市";
                break;
            case 510683:
                strAreaName = "四川德阳绵竹市";
                break;
            case 510703:
                strAreaName = "四川绵阳涪城区";
                break;
            case 510704:
                strAreaName = "四川绵阳游仙区";
                break;
            case 510722:
                strAreaName = "四川绵阳三台县";
                break;
            case 510723:
                strAreaName = "四川绵阳盐亭县";
                break;
            case 510724:
                strAreaName = "四川绵阳安县";
                break;
            case 510725:
                strAreaName = "四川绵阳梓潼县";
                break;
            case 510726:
                strAreaName = "四川绵阳北川羌族自治县";
                break;
            case 510727:
                strAreaName = "四川绵阳平武县";
                break;
            case 510781:
                strAreaName = "四川绵阳江油市";
                break;
            case 510802:
                strAreaName = "四川广元利州区";
                break;
            case 510811:
                strAreaName = "四川广元元坝区";
                break;
            case 510812:
                strAreaName = "四川广元朝天区";
                break;
            case 510821:
                strAreaName = "四川广元旺苍县";
                break;
            case 510822:
                strAreaName = "四川广元青川县";
                break;
            case 510823:
                strAreaName = "四川广元剑阁县";
                break;
            case 510824:
                strAreaName = "四川广元苍溪县";
                break;
            case 510900:
                strAreaName = "四川广元遂宁市";
                break;
            case 510901:
                strAreaName = "四川广元市辖区";
                break;
            case 510903:
                strAreaName = "四川广元船山区";
                break;
            case 510904:
                strAreaName = "四川广元安居区";
                break;
            case 510921:
                strAreaName = "四川广元蓬溪县";
                break;
            case 510922:
                strAreaName = "四川广元射洪县";
                break;
            case 510923:
                strAreaName = "四川广元大英县";
                break;
            case 511002:
                strAreaName = "四川内江市中区";
                break;
            case 511011:
                strAreaName = "四川内江东兴区";
                break;
            case 511024:
                strAreaName = "四川内江威远县";
                break;
            case 511025:
                strAreaName = "四川内江资中县";
                break;
            case 511028:
                strAreaName = "四川内江隆昌县";
                break;
            case 511102:
                strAreaName = "四川乐山市中区";
                break;
            case 511111:
                strAreaName = "四川乐山沙湾区";
                break;
            case 511112:
                strAreaName = "四川乐山五通桥区";
                break;
            case 511113:
                strAreaName = "四川乐山金口河区";
                break;
            case 511123:
                strAreaName = "四川乐山犍为县";
                break;
            case 511124:
                strAreaName = "四川乐山井研县";
                break;
            case 511126:
                strAreaName = "四川乐山夹江县";
                break;
            case 511129:
                strAreaName = "四川乐山沐川县";
                break;
            case 511132:
                strAreaName = "四川乐山峨边彝族自治县";
                break;
            case 511133:
                strAreaName = "四川乐山马边彝族自治县";
                break;
            case 511181:
                strAreaName = "四川乐山峨眉山市";
                break;
            case 511302:
                strAreaName = "四川南充顺庆区";
                break;
            case 511303:
                strAreaName = "四川南充高坪区";
                break;
            case 511304:
                strAreaName = "四川南充嘉陵区";
                break;
            case 511321:
                strAreaName = "四川南充南部县";
                break;
            case 511322:
                strAreaName = "四川南充营山县";
                break;
            case 511323:
                strAreaName = "四川南充蓬安县";
                break;
            case 511324:
                strAreaName = "四川南充仪陇县";
                break;
            case 511325:
                strAreaName = "四川南充西充县";
                break;
            case 511381:
                strAreaName = "四川南充阆中市";
                break;
            case 511402:
                strAreaName = "四川眉山东坡区";
                break;
            case 511421:
                strAreaName = "四川眉山仁寿县";
                break;
            case 511422:
                strAreaName = "四川眉山彭山县";
                break;
            case 511423:
                strAreaName = "四川眉山洪雅县";
                break;
            case 511424:
                strAreaName = "四川眉山丹棱县";
                break;
            case 511425:
                strAreaName = "四川眉山青神县";
                break;
            case 511502:
                strAreaName = "四川宜宾翠屏区";
                break;
            case 511503:
                strAreaName = "四川宜宾南溪区";
                break;
            case 511521:
                strAreaName = "四川宜宾宜宾县";
                break;
            case 511523:
                strAreaName = "四川宜宾江安县";
                break;
            case 511524:
                strAreaName = "四川宜宾长宁县";
                break;
            case 511525:
                strAreaName = "四川宜宾高县";
                break;
            case 511526:
                strAreaName = "四川宜宾珙县";
                break;
            case 511527:
                strAreaName = "四川宜宾筠连县";
                break;
            case 511528:
                strAreaName = "四川宜宾兴文县";
                break;
            case 511529:
                strAreaName = "四川宜宾屏山县";
                break;
            case 511602:
                strAreaName = "四川广安广安区";
                break;
            case 511603:
                strAreaName = "四川广安前锋区";
                break;
            case 511621:
                strAreaName = "四川广安岳池县";
                break;
            case 511622:
                strAreaName = "四川广安武胜县";
                break;
            case 511623:
                strAreaName = "四川广安邻水县";
                break;
            case 511681:
                strAreaName = "四川广安华蓥市";
                break;
            case 511702:
                strAreaName = "四川达州通川区";
                break;
            case 511703:
                strAreaName = "四川达州达川区";
                break;
            case 511722:
                strAreaName = "四川达州宣汉县";
                break;
            case 511723:
                strAreaName = "四川达州开江县";
                break;
            case 511724:
                strAreaName = "四川达州大竹县";
                break;
            case 511725:
                strAreaName = "四川达州渠县";
                break;
            case 511781:
                strAreaName = "四川达州万源市";
                break;
            case 511802:
                strAreaName = "四川雅安雨城区";
                break;
            case 511803:
                strAreaName = "四川雅安名山区";
                break;
            case 511822:
                strAreaName = "四川雅安荥经县";
                break;
            case 511823:
                strAreaName = "四川雅安汉源县";
                break;
            case 511824:
                strAreaName = "四川雅安石棉县";
                break;
            case 511825:
                strAreaName = "四川雅安天全县";
                break;
            case 511826:
                strAreaName = "四川雅安芦山县";
                break;
            case 511827:
                strAreaName = "四川雅安宝兴县";
                break;
            case 511902:
                strAreaName = "四川巴中巴州区";
                break;
            case 511903:
                strAreaName = "四川巴中恩阳区";
                break;
            case 511921:
                strAreaName = "四川巴中通江县";
                break;
            case 511922:
                strAreaName = "四川巴中南江县";
                break;
            case 511923:
                strAreaName = "四川巴中平昌县";
                break;
            case 512002:
                strAreaName = "四川资阳雁江区";
                break;
            case 512021:
                strAreaName = "四川资阳安岳县";
                break;
            case 512022:
                strAreaName = "四川资阳乐至县";
                break;
            case 512081:
                strAreaName = "四川资阳简阳市";
                break;
            case 513221:
                strAreaName = "四川阿坝汶川县";
                break;
            case 513222:
                strAreaName = "四川阿坝理县";
                break;
            case 513223:
                strAreaName = "四川阿坝茂县";
                break;
            case 513224:
                strAreaName = "四川阿坝松潘县";
                break;
            case 513225:
                strAreaName = "四川阿坝九寨沟县";
                break;
            case 513226:
                strAreaName = "四川阿坝金川县";
                break;
            case 513227:
                strAreaName = "四川阿坝小金县";
                break;
            case 513228:
                strAreaName = "四川阿坝黑水县";
                break;
            case 513229:
                strAreaName = "四川阿坝马尔康县";
                break;
            case 513230:
                strAreaName = "四川阿坝壤塘县";
                break;
            case 513231:
                strAreaName = "四川阿坝阿坝县";
                break;
            case 513232:
                strAreaName = "四川阿坝若尔盖县";
                break;
            case 513233:
                strAreaName = "四川阿坝红原县";
                break;
            case 513321:
                strAreaName = "四川甘孜康定县";
                break;
            case 513322:
                strAreaName = "四川甘孜泸定县";
                break;
            case 513323:
                strAreaName = "四川甘孜丹巴县";
                break;
            case 513324:
                strAreaName = "四川甘孜九龙县";
                break;
            case 513325:
                strAreaName = "四川甘孜雅江县";
                break;
            case 513326:
                strAreaName = "四川甘孜道孚县";
                break;
            case 513327:
                strAreaName = "四川甘孜炉霍县";
                break;
            case 513328:
                strAreaName = "四川甘孜甘孜县";
                break;
            case 513329:
                strAreaName = "四川甘孜新龙县";
                break;
            case 513330:
                strAreaName = "四川甘孜德格县";
                break;
            case 513331:
                strAreaName = "四川甘孜白玉县";
                break;
            case 513332:
                strAreaName = "四川甘孜石渠县";
                break;
            case 513333:
                strAreaName = "四川甘孜色达县";
                break;
            case 513334:
                strAreaName = "四川甘孜理塘县";
                break;
            case 513335:
                strAreaName = "四川甘孜巴塘县";
                break;
            case 513336:
                strAreaName = "四川甘孜乡城县";
                break;
            case 513337:
                strAreaName = "四川甘孜稻城县";
                break;
            case 513338:
                strAreaName = "四川甘孜得荣县";
                break;
            case 513401:
                strAreaName = "四川凉山西昌市";
                break;
            case 513422:
                strAreaName = "四川凉山木里藏族自治县";
                break;
            case 513423:
                strAreaName = "四川凉山盐源县";
                break;
            case 513424:
                strAreaName = "四川凉山德昌县";
                break;
            case 513425:
                strAreaName = "四川凉山会里县";
                break;
            case 513426:
                strAreaName = "四川凉山会东县";
                break;
            case 513427:
                strAreaName = "四川凉山宁南县";
                break;
            case 513428:
                strAreaName = "四川凉山普格县";
                break;
            case 513429:
                strAreaName = "四川凉山布拖县";
                break;
            case 513430:
                strAreaName = "四川凉山金阳县";
                break;
            case 513431:
                strAreaName = "四川凉山昭觉县";
                break;
            case 513432:
                strAreaName = "四川凉山喜得县";
                break;
            case 513433:
                strAreaName = "四川凉山冕宁县";
                break;
            case 513434:
                strAreaName = "四川凉山越西县";
                break;
            case 513435:
                strAreaName = "四川凉山甘洛县";
                break;
            case 513436:
                strAreaName = "四川凉山美姑县";
                break;
            case 513437:
                strAreaName = "四川凉山雷波县";
                break;
            default:
                {
                    int n4AreaId = nMid / 100;
                    switch (n4AreaId)
                    {
                    case 2301:
                        strAreaName = "黑龙江哈尔滨";
                        break;
                    case 2302:
                        strAreaName = "黑龙江齐齐哈尔";
                        break;
                    case 2303:
                        strAreaName = "黑龙江鸡西";
                        break;
                    case 2304:
                        strAreaName = "黑龙江鹤岗";
                        break;
                    case 2305:
                        strAreaName = "黑龙江双鸭山";
                        break;
                    case 2306:
                        strAreaName = "黑龙江大庆";
                        break;
                    case 2307:
                        strAreaName = "黑龙江伊春";
                        break;
                    case 2308:
                        strAreaName = "黑龙江佳木斯";
                        break;
                    case 2309:
                        strAreaName = "黑龙江七台河市";
                        break;
                    case 2310:
                        strAreaName = "黑龙江牡丹江";
                        break;
                    case 2311:
                        strAreaName = "黑龙江黑河";
                        break;
                    case 2312:
                        strAreaName = "黑龙江绥化";
                        break;
                    case 2327:
                        strAreaName = "黑龙江大兴安岭地区";
                        break;
                    case 4201:
                        strAreaName = "湖北武汉";
                        break;
                    case 4202:
                        strAreaName = "湖北黄石";
                        break;
                    case 4203:
                        strAreaName = "湖北十堰";
                        break;
                    case 4205:
                        strAreaName = "湖北宜昌";
                        break;
                    case 4206:
                        strAreaName = "湖北襄阳";
                        break;
                    case 4207:
                        strAreaName = "湖北鄂州";
                        break;
                    case 4208:
                        strAreaName = "湖北荆门";
                        break;
                    case 4209:
                        strAreaName = "湖北孝感";
                        break;
                    case 4210:
                        strAreaName = "湖北荆州";
                        break;
                    case 4211:
                        strAreaName = "湖北黄冈";
                        break;
                    case 4212:
                        strAreaName = "湖北咸宁";
                        break;
                    case 4213:
                        strAreaName = "湖北随州";
                        break;
                    case 4228:
                        strAreaName = "湖北恩施";
                        break;
                    case 4290:
                        strAreaName = "湖北天仙潜";
                        break;
                    case 5101:
                        strAreaName = "四川成都";
                        break;
                    case 5103:
                        strAreaName = "四川自贡";
                        break;
                    case 5104:
                        strAreaName = "四川攀枝花";
                        break;
                    case 5105:
                        strAreaName = "四川泸州";
                        break;
                    case 5106:
                        strAreaName = "四川德阳";
                        break;
                    case 5107:
                        strAreaName = "四川绵阳";
                        break;
                    case 5108:
                        strAreaName = "四川广元";
                        break;
                    case 5110:
                        strAreaName = "四川内江";
                        break;
                    case 5111:
                        strAreaName = "四川乐山";
                        break;
                    case 5113:
                        strAreaName = "四川南充";
                        break;
                    case 5114:
                        strAreaName = "四川眉山";
                        break;
                    case 5115:
                        strAreaName = "四川宜宾";
                        break;
                    case 5116:
                        strAreaName = "四川广安";
                        break;
                    case 5117:
                        strAreaName = "四川达州";
                        break;
                    case 5118:
                        strAreaName = "四川雅安";
                        break;
                    case 5119:
                        strAreaName = "四川巴中";
                        break;
                    case 5120:
                        strAreaName = "四川资阳";
                        break;
                    case 5132:
                        strAreaName = "四川阿坝";
                        break;
                    case 5133:
                        strAreaName = "四川甘孜";
                        break;
                    case 5134:
                        strAreaName = "四川凉山";
                        break;
                    default:
                        strAreaName = "未知";
                        break;
                    }
                }
                break;
            }
        }
        else
            strAreaName = "错误";
    }

    return strAreaName;
}

void WriteLog(QString strLog)
{
    QDateTime curDateTime = QDateTime::currentDateTime();
    QString strFileName;
    strFileName.sprintf("%04d%02d%02d_bsyycw.log", curDateTime.date().year(), curDateTime.date().month(), curDateTime.date().day());

    QString strFilePath = QCoreApplication::applicationDirPath();
    strFilePath += "/syylog";
    QFileInfo dirinfo(strFilePath);
    if (!dirinfo.isDir())
    {
        QDir dir(strFilePath);
        dir.mkdir(strFilePath);
    }
    QString strFileFullName = strFilePath;
    strFileFullName += "/";
    strFileFullName += strFileName;

    QString strTime;
    strTime.sprintf("[%02d:%02d:%02d] ", curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second());
    strLog = strTime + strLog;
    strLog += "\n";

    bool bNewFile = false;
    QFileInfo fileinfo(strFileFullName);
    if (!fileinfo.isFile())
        bNewFile = true;

    QFile file(strFileFullName);
    if (!file.open(QIODevice::WriteOnly/*|QIODevice::Text*/|QIODevice::Append))
        return; // 文件打开失败

    /*if (bNewFile)
        file.write("\xEF\xBB\xBF");
    file.write(strLog.toUtf8());*/

    /*QTextStream out(&file);
    out.setCodec("UTF-8");
    out.setGenerateByteOrderMark(true);
    out << strLog;*/

    file.write(strLog.toLocal8Bit());
    file.close();
}

string DPToHalf(string str)
{
    string result = "";
    unsigned char tmp0, tmp1, tmp2;
    for (unsigned int i=0; i<str.length(); ++i)
    {
        tmp0 = str[i];
        tmp1 = str[i+1];
        if (tmp0==0xef && tmp1==0xbc)
        {
            result += (unsigned char)str[i+2]-0x60;
            i += 2;
        }
        else
            result += str.substr(i, 1);
    }
    return result;
}

void CutDoubleStringTailZero(QString &strDoulbe)
{
    int nDotIndex = strDoulbe.indexOf(".");
    if (nDotIndex >= 0)
    {
        int nXSWS = strDoulbe.length()-nDotIndex-1; // 小数位数
        for (int i=0; i<nXSWS; ++i)
        {
            if (strDoulbe.right(1).toInt() == 0) // 最后一位为0
                strDoulbe = strDoulbe.left(strDoulbe.length()-1);
            else
                break;
        }
        if (strDoulbe.right(1) == ".") // 最后一位为.
            strDoulbe = strDoulbe.left(strDoulbe.length()-1);
        if (strDoulbe.isEmpty())
            strDoulbe = "0";
    }
}

QString GetRMBJE(QString& strJE)
{
    QString strRMB;

    QString strLocalJE = strJE;
    strLocalJE.remove('-');

    int nDotPos = strLocalJE.indexOf(".");
    QString strInteger, strFloat;
    if (nDotPos != -1)
    {
        strInteger = strLocalJE.left(nDotPos);
        strFloat   = strLocalJE.right(strLocalJE.length() - nDotPos - 1);
        if (strFloat.length() > 2)
            strFloat = strFloat.left(2);
    }
    else
        strInteger = strLocalJE;

    if (strInteger.isEmpty() && strLocalJE.isEmpty())
    {
        strRMB = "零圆整";
        return strRMB;
    }

    vector<QString> vecNumberSeed;
    vecNumberSeed.push_back("零");
    vecNumberSeed.push_back("壹");
    vecNumberSeed.push_back("贰");
    vecNumberSeed.push_back("叁");
    vecNumberSeed.push_back("肆");
    vecNumberSeed.push_back("伍");
    vecNumberSeed.push_back("陆");
    vecNumberSeed.push_back("柒");
    vecNumberSeed.push_back("捌");
    vecNumberSeed.push_back("玖");
    vector<QString> vecRMBSeed;
    vecRMBSeed.push_back("圆");
    vecRMBSeed.push_back("拾");
    vecRMBSeed.push_back("佰");
    vecRMBSeed.push_back("仟");
    vecRMBSeed.push_back("万");
    vecRMBSeed.push_back("拾");
    vecRMBSeed.push_back("佰");
    vecRMBSeed.push_back("仟");
    vecRMBSeed.push_back("亿");

    int nIndex  = 0;
    int nNumber = 0;
    for (int i=strInteger.length()-1; i>=0; --i,++nIndex)
    {
        nNumber = strInteger.mid(i, 1).toInt();
        if (nNumber == 0)
        {
            if (nIndex == 0)
                continue;
            else
            {
                if (!strRMB.isEmpty() && strRMB.indexOf("零")!=0)
                    strRMB = "零" + strRMB;
                continue;
            }
        }

        if (nIndex>4 && strRMB.indexOf("万")==-1)
            strRMB = "万" + strRMB;
        strRMB = vecRMBSeed.at(nIndex) + strRMB;
        strRMB = vecNumberSeed.at(nNumber) + strRMB;
    }
    if (strRMB.indexOf("圆") == -1)
        strRMB += "圆";

    if (strFloat.isEmpty() || strFloat.toInt()==0)
        strRMB += "整";
    else
    {
        if (strFloat.length() > 0)
        {
            nNumber = strFloat.left(1).toInt();
            if (nNumber > 0)
            {
                strRMB += vecNumberSeed.at(nNumber);
                strRMB += "角";
            }
        }
        if (strFloat.length() > 1)
        {
            nNumber = strFloat.mid(1, 1).toInt();
            if (nNumber > 0)
            {
                strRMB += vecNumberSeed.at(nNumber);
                strRMB += "分";
            }
        }
    }

    if (strRMB == "圆整")
        strRMB = "零圆整";
    return strRMB;
}

void GetNBetween(QString &strStart, QString &strEnd, int& nYear, int& nLeftStatus) // nLeftStatus：0本月整年，1半年以内，2半年到1年以内
{
    int nBetweenMonth = GetMonthBetween(strStart, strEnd);

    int nStartYear   = strStart.left(4).toInt();
    int nStartMongth = strStart.mid(5, 2).toInt();
    int nStartDay    = strStart.right(2).toInt();
    int nEndYear     = strEnd.left(4).toInt();
    int nEndMonth    = strEnd.mid(5, 2).toInt();
    int nEndDay      = strEnd.right(2).toInt();

    if (nBetweenMonth%12>=2 && nBetweenMonth%12<=6)
    {
        nYear = nBetweenMonth/12;
        nLeftStatus = 1;
    }
    else if (nBetweenMonth%12>=8 && nBetweenMonth%12<=11)
    {
        nYear = nBetweenMonth/12;
        nLeftStatus = 2;
    }
    else if (nBetweenMonth%12 == 1)
    {
        if (nEndDay >= nStartDay)
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 1;
        }
        else
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 0;
        }
    }
    else if (nBetweenMonth%12 == 7)
    {
        if (nEndDay >= nStartDay)
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 2;
        }
        else
        {
            nYear = nBetweenMonth/12;
            nLeftStatus = 1;
        }
    }
    else if (nBetweenMonth%12 == 0)
    {
        nYear = nBetweenMonth/12 - 1;
        nLeftStatus = 2;
    }
}

int GetMonthBetween(QString& strStart, QString& strEnd) // 输入和输出都是2024-12-03的格式
{
    int nStartYear   = strStart.left(4).toInt();
    int nStartMongth = strStart.mid(5, 2).toInt();
    int nEndYear     = strEnd.left(4).toInt();
    int nEndMonth    = strEnd.mid(5, 2).toInt();

    int nBetweenMonth = (nEndYear-nStartYear) * 12;
    if (nEndMonth > nStartMongth)
        nBetweenMonth += (nEndMonth-nStartMongth+1);
    else if (nEndMonth < nStartMongth)
        nBetweenMonth -= (nStartMongth-nEndMonth-1);
    else
        nBetweenMonth += 1;

    return nBetweenMonth;
}
