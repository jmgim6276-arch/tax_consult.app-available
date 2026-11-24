#include "cwtjbase.h"
#include "app/sourcehovertext.h"
#include <QLocale>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <QDateTime>
#include <QtGlobal>
#include "analysishelpers.h"
#include <QRegularExpression>
#include <QTextStream>
#include <QMutex>
#include <QMutexLocker>

using LegacyAnalysisHelpers::CutDoubleStringTailZero;

void ZCFZB_New::Get_xm(vector<ZCFZB_Item> &vecxm, ENUM_ZCFZ_Type eType)
{
    size_t iLDZCHJ = 0;
    for (; iLDZCHJ<vecItem.size(); ++iLDZCHJ)
    {
        if (vecItem.at(iLDZCHJ).strName.indexOf("合计")>=0 || vecItem.at(iLDZCHJ).strName.indexOf("总计")>=0) // 第一个出现的就是流动资产
            break;
    }
    size_t iFirstFZ = 0;
    for (; iFirstFZ<vecItem.size(); ++iFirstFZ)
    {
        if (vecItem.at(iFirstFZ).strName.indexOf("负债") >= 0)
            break;
    }
    size_t iFirstSYZQY = 0;
    for (; iFirstSYZQY<vecItem.size(); ++iFirstSYZQY)
    {
        if (vecItem.at(iFirstSYZQY).strName.indexOf("所有者") >= 0)
            break;
    }

    if (eType == ezcfz_ldzc)
    {
        for (size_t i=0; i<=iLDZCHJ; ++i)
        {
            if (!vecItem.at(i).vecSubItem.empty())
            {
                for (size_t k=0; k<vecItem.at(i).vecSubItem.size(); ++k)
                {
                    vecxm.push_back(vecItem.at(i).vecSubItem.at(k));
                }
            }
        }
    }
    else if (eType == ezcfz_fldzc)
    {
        for (size_t i=iLDZCHJ+1; i<iFirstFZ; ++i)
        {
            if (!vecItem.at(i).vecSubItem.empty())
            {
                for (size_t k=0; k<vecItem.at(i).vecSubItem.size(); ++k)
                {
                    vecxm.push_back(vecItem.at(i).vecSubItem.at(k));
                }
            }
        }
    }
    else if (eType == ezcfz_zc) // 是得到所有资产的子项
    {
        for (size_t i=0; i<iFirstFZ; ++i)
        {
            if (!vecItem.at(i).vecSubItem.empty())
            {
                for (size_t k=0; k<vecItem.at(i).vecSubItem.size(); ++k)
                {
                    vecxm.push_back(vecItem.at(i).vecSubItem.at(k));
                }
            }
        }
    }
    else if (eType == ezcfz_fz) // 是得到所有负债的子项
    {
        for (size_t i=iFirstFZ; i<iFirstSYZQY; ++i)
        {
            if (!vecItem.at(i).vecSubItem.empty())
            {
                for (size_t k=0; k<vecItem.at(i).vecSubItem.size(); ++k)
                {
                    vecxm.push_back(vecItem.at(i).vecSubItem.at(k));
                }
            }
        }
    }
    else // 得到所有的所有者权益的子项
    {
        for (size_t i=iFirstSYZQY; i<vecItem.size(); ++i)
        {
            if (!vecItem.at(i).vecSubItem.empty())
            {
                for (size_t k=0; k<vecItem.at(i).vecSubItem.size(); ++k)
                {
                    vecxm.push_back(vecItem.at(i).vecSubItem.at(k));
                }
            }
        }
    }
}

// 只有名称完全相等，才会返回值；取消了靠名字包含关系来匹配了
double ZCFZB_New::GetValue(QString strName, bool bqc)
{
    double dValue = 0.0f;
    bool bfind    = false;
    for (size_t i=0; i<vecItem.size(); ++i)
    {
        if (vecItem.at(i).strName == strName)
        {
            if (bqc)
                dValue = vecItem.at(i).dqc;
            else
                dValue = vecItem.at(i).dqm;
            bfind = true;
            break;
        }
    }
    if (bfind)
        return dValue;

    if (strName.right(2)=="合计" || strName.right(2)=="总计")
    {
        QString strLeft = strName.left(strName.length()-2);
        for (size_t i=0; i<vecItem.size(); ++i)
        {
            if (vecItem.at(i).strName.indexOf(strLeft) == 0)
            {
                if (bqc)
                    dValue = vecItem.at(i).dqc;
                else
                    dValue = vecItem.at(i).dqm;
                bfind = true;
                break;
            }
        }
    }
    if (bfind)
        return dValue;

    for (size_t i=0; i<vecItem.size(); ++i)
    {
        if (!vecItem.at(i).vecSubItem.empty())
        {
            for (size_t j=0; j<vecItem.at(i).vecSubItem.size(); ++j)
            {
                if (vecItem.at(i).vecSubItem.at(j).strName == strName)
                {
                    if (bqc)
                        dValue = vecItem.at(i).vecSubItem.at(j).dqc;
                    else
                        dValue = vecItem.at(i).vecSubItem.at(j).dqm;
                    bfind = true;
                    break;
                }
            }
            if (bfind)
                break;
        }
    }
    if (bfind)
        return dValue;

    /*for (size_t i=0; i<vecItem.size(); ++i)
    {
        if (!vecItem.at(i).vecSubItem.empty())
        {
            for (size_t j=0; j<vecItem.at(i).vecSubItem.size(); ++j)
            {
                if (vecItem.at(i).vecSubItem.at(j).strName.indexOf(strName) == 0)
                {
                    if (bqc)
                        dValue = vecItem.at(i).vecSubItem.at(j).dqc;
                    else
                        dValue = vecItem.at(i).vecSubItem.at(j).dqm;
                    bfind = true;
                    break;
                }
            }
            if (bfind)
                break;
        }
    }
    if (bfind)
        return dValue;*/

    return dValue;
}

// 返回的是#FF1216这种形式的
QString CWTJ_Base::GetRandomColorStr()
{
    QColor color = GetRandomColor();
    return color.name();
}

QColor CWTJ_Base::GetRandomColor()
{
#if 0
    qsrand(QTime(0,0,0).secsTo(QTime::currentTime()));
    while (true)
    {
        int r = qrand() % 256; // 生成随机 RGB 值（0-255）
        int g = qrand() % 256;
        int b = qrand() % 256;

        double luminance = (0.299 * r + 0.587 * g + 0.114 * b) / 255.0; // 计算感知亮度（YIQ 公式）

        if (luminance < 0.4) // 如果亮度低于阈值（例如 0.4），则认为是深色
        {
            double contrast = (1.0 + 0.05) / (luminance + 0.05); // 验证与白色的对比度（WCAG AA 标准要求至少 4.5:1）
            if (contrast >= 4.5)
                return QColor(r, g, b);
        }
    }
#endif

#if 0 // 这里生成的是较暗的颜色啦，不好看
    static bool seedInitialized = false; // 初始化随机数种子
    if (!seedInitialized)
    {
        qsrand(QTime::currentTime().msec());
        seedInitialized = true;
    }

    // 在较暗的范围内生成 RGB（0-120 可调整）
    int r = qrand() % 120;
    int g = qrand() % 120;
    int b = qrand() % 120;

    // 微调以确保足够的对比度
    if ((r + g + b) / 3 > 90)  // 如果平均值过高
    {
        r = qMax(0, r - 30);
        g = qMax(0, g - 30);
        b = qMax(0, b - 30);
    }

    return QColor(r, g, b);
#endif

#if 0 // 这里的代码随机数有问题，导致两次连续调用，产生的颜色是一样的
    static quint64 mixSeed = QDateTime::currentMSecsSinceEpoch() ^ QCoreApplication::applicationPid();
    qsrand(mixSeed % UINT_MAX);

    // 生成高饱和度(80-100%)、高亮度(70-100%)的颜色
    int hue = qrand() % 360;       // 色相 0-359
    int saturation = 80 + qrand() % 21; // 饱和度 80-100%
    int lightness = 70 + qrand() % 31;  // 亮度 70-100%

    QColor hslColor;
    hslColor.setHsl(hue, saturation, lightness);
    return hslColor.toRgb();
#endif

    // 初始化随机引擎（使用真随机种子）
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> hueDist(0, 359);
    std::uniform_int_distribution<> satDist(80, 100);
    std::uniform_int_distribution<> lightDist(70, 100);

    int hue = hueDist(gen);
    int saturation = satDist(gen);
    int lightness = lightDist(gen);

    QColor hslColor;
    hslColor.setHsl(hue, saturation, lightness);
    return hslColor.toRgb();
}

void CWTJ_Base::GetRandom2ColorStr(QString &strColor1, QString &strColor2)
{
    // 随机数引擎
    static std::random_device rd;
    static std::mt19937 gen(rd());

    // HSL参数分布（强制高亮度）
    std::uniform_int_distribution<> hue_dist(0, 359);   // 色相 0-359
    std::uniform_int_distribution<> sat_dist(85, 100);  // 高饱和度 85-100%
    std::uniform_int_distribution<> light_dist(70, 90); // 高亮度 70-90%

    // 生成第一个颜色
    int h1 = hue_dist(gen);
    QColor color1;
    color1.setHsl(h1, sat_dist(gen), light_dist(gen));

    // 生成第二个颜色（强制色相差+保持高亮度）
    const int min_hue_diff = 120; // 最小色相差
    const int max_attempts = 5;
    QColor color2;

    for(int attempt = 0; attempt < max_attempts; ++attempt) {
        // 强制色相差异
        int h2 = (h1 + min_hue_diff + hue_dist(gen)/4) % 360; // 保证基础差异

        // 保持高亮度（不再降低）
        int s2 = sat_dist(gen);
        int l2 = light_dist(gen); // 固定高亮度范围

        QColor candidate;
        candidate.setHsl(h2, s2, l2);

        // 计算对比度（基于色相差异优先）
        auto hueDiff = std::abs(h2 - h1);
        hueDiff = std::min(hueDiff, 360 - hueDiff); // 环形差异

        // 满足条件：色相差足够即可（不再强制亮度对比）
        if(hueDiff >= min_hue_diff) {
            color2 = candidate;
            break;
        }
    }

    // 保底策略：使用互补色
    if(!color2.isValid())
    {
        color2.setHsl((h1 + 180) % 360, sat_dist(gen), light_dist(gen));
    }

    strColor1 = color1.name();
    strColor2 = color2.name();
}

QString CWTJ_Base::hexToMatlibRgba(const QString &hexColor, qreal alpha)
{
    QColor color(hexColor);
    if (!color.isValid())
    {
        return hexColor; // 如果转换失败，返回原始字符串
    }

    QString strTemp, strReturn;
    strReturn = "(";
    strTemp.sprintf("%.3f", (double)(color.red())/255.0f);
    CutDoubleStringTailZero(strTemp);
    strReturn += strTemp + ", ";
    strTemp.sprintf("%.3f", (double)(color.green())/255.0f);
    CutDoubleStringTailZero(strTemp);
    strReturn += strTemp + ", ";
    strTemp.sprintf("%.3f", (double)(color.blue())/255.0f);
    CutDoubleStringTailZero(strTemp);
    strReturn += strTemp + ", ";
    strReturn += QString("%1").arg(alpha) + ")";

    return strReturn;
}

QString CWTJ_Base::hexToRgba(const QString& hexColor, qreal alpha/* = 1.0*/)
{
    QColor color(hexColor);
    if (!color.isValid())
    {
        return hexColor; // 如果转换失败，返回原始字符串
    }

    // 构建rgba字符串
    return QString("rgba(%1, %2, %3, %4)")
        .arg(color.red())
        .arg(color.green())
        .arg(color.blue())
        .arg(alpha);
}

void CWTJ_Base::GetRandom11ColorStr(QString &strColor1, QString &strColor2, QString &strColor3, QString &strColor4, QString &strColor5,
                                    QString &strColor6, QString &strColor7, QString &strColor8, QString &strColor9, QString &strColor10, QString& strColor11)
{
    QList<QString> lst;
    lst = {"#FFDB5C", "#037ADA", "#91CC75", "#EE6666", "#73C0DE", "#B6A2DE", "#2EC7C9", "#D48265", "#749F83", "#5793F3", "#D14A61",
           "#6D8346", "#CA8622", "#FC8452", "#40B27D", "#800080", "#FF0000", "#008000", "#6E46CB", "#FFC0CB", "#EA7CCC", "#67001F",
           "#472E65", "#316BF3", "#B4D802", "#2EA3BF", "#0C4C8A", "#4B2FF2", "#EA50F0", "#EF4444", "#0BC325"};

    set<int> setused;
    QList<QString> result;
    while (result.size() < 11)
    {
        int randomIndex = GetRandomInt(lst.count()-1);
        if (setused.find(randomIndex) == setused.end())
        {
            setused.insert(randomIndex);
            result.append(lst.at(randomIndex));
            lst.removeAt(randomIndex);
        }
    }
    strColor1  = result.at(0);
    strColor2  = result.at(1);
    strColor3  = result.at(2);
    strColor4  = result.at(3);
    strColor5  = result.at(4);
    strColor6  = result.at(5);
    strColor7  = result.at(6);
    strColor8  = result.at(7);
    strColor9  = result.at(8);
    strColor10 = result.at(9);
    strColor11 = result.at(10);
}

void CWTJ_Base::GetRandom10ColorStr(QString &strColor1, QString &strColor2, QString &strColor3, QString &strColor4, QString &strColor5,
                                    QString &strColor6, QString &strColor7, QString &strColor8, QString &strColor9, QString &strColor10)
{
    QList<QString> lst;
    lst = {"#FFDB5C", "#037ADA", "#91CC75", "#EE6666", "#73C0DE", "#B6A2DE", "#2EC7C9", "#D48265", "#749F83", "#5793F3", "#D14A61",
           "#6D8346", "#CA8622", "#FC8452", "#40B27D", "#800080", "#FF0000", "#008000", "#6E46CB", "#FFC0CB", "#EA7CCC", "#67001F",
           "#472E65", "#316BF3", "#B4D802", "#2EA3BF", "#0C4C8A", "#4B2FF2", "#EA50F0", "#EF4444", "#0BC325"};

    set<int> setused;
    QList<QString> result;
    while (result.size() < 10)
    {
        int randomIndex = GetRandomInt(lst.count()-1);
        if (setused.find(randomIndex) == setused.end())
        {
            setused.insert(randomIndex);
            result.append(lst.at(randomIndex));
            lst.removeAt(randomIndex);
        }
    }
    strColor1  = result.at(0);
    strColor2  = result.at(1);
    strColor3  = result.at(2);
    strColor4  = result.at(3);
    strColor5  = result.at(4);
    strColor6  = result.at(5);
    strColor7  = result.at(6);
    strColor8  = result.at(7);
    strColor9  = result.at(8);
    strColor10 = result.at(9);
}

void CWTJ_Base::GetRandom5ColorStr(QString &strColor1, QString &strColor2, QString &strColor3, QString &strColor4, QString &strColor5, bool bdark)
{
    QList<QString> lst;
    if (bdark)
        lst = {"#FFDB5C", "#91CC75", "#EE6666", "#2EC7C9", "#D48265", "#D14A61",
               "#CA8622", "#FC8452", "#40B27D", "#FF0000", "#FFC0CB", "#EA7CCC",
               "#B4D802", "#EA50F0", "#EF4444", "#0BC325"};
    else
        lst = {"#FFDB5C", "#037ADA", "#91CC75", "#EE6666", "#73C0DE", "#B6A2DE", "#2EC7C9", "#D48265", "#749F83", "#5793F3", "#D14A61",
               "#6D8346", "#CA8622", "#FC8452", "#40B27D", "#800080", "#FF0000", "#008000", "#6E46CB", "#FFC0CB", "#EA7CCC", "#67001F",
               "#472E65", "#316BF3", "#B4D802", "#2EA3BF", "#0C4C8A", "#4B2FF2", "#EA50F0", "#EF4444", "#0BC325"};

    set<int> setused;
    QList<QString> result;
    while (result.size() < 5)
    {
        int randomIndex = GetRandomInt(lst.count()-1);
        if (setused.find(randomIndex) == setused.end())
        {
            setused.insert(randomIndex);
            result.append(lst.at(randomIndex));
            lst.removeAt(randomIndex);
        }
    }
    strColor1 = result.at(0);
    strColor2 = result.at(1);
    strColor3 = result.at(2);
    strColor4 = result.at(3);
    strColor5 = result.at(4);
}

void CWTJ_Base::GetRandom4ColorStr(QString &strColor1, QString &strColor2, QString &strColor3, QString &strColor4, bool bdark)
{
    QList<QString> lst;
    if (bdark)
        lst = {"#FFDB5C", "#91CC75", "#EE6666", "#2EC7C9", "#D48265", "#D14A61",
               "#CA8622", "#FC8452", "#40B27D", "#FF0000", "#FFC0CB", "#EA7CCC",
               "#B4D802", "#EA50F0", "#EF4444", "#0BC325"};
    else
        lst = {"#FFDB5C", "#037ADA", "#91CC75", "#EE6666", "#73C0DE", "#B6A2DE", "#2EC7C9", "#D48265", "#749F83", "#5793F3", "#D14A61",
               "#6D8346", "#CA8622", "#FC8452", "#40B27D", "#800080", "#FF0000", "#008000", "#6E46CB", "#FFC0CB", "#EA7CCC", "#67001F",
               "#472E65", "#316BF3", "#B4D802", "#2EA3BF", "#0C4C8A", "#4B2FF2", "#EA50F0", "#EF4444", "#0BC325"};

    set<int> setused;
    QList<QString> result;
    while (result.size() < 4)
    {
        int randomIndex = GetRandomInt(lst.count()-1);
        if (setused.find(randomIndex) == setused.end())
        {
            setused.insert(randomIndex);
            result.append(lst.at(randomIndex));
            lst.removeAt(randomIndex);
        }
    }
    strColor1 = result.at(0);
    strColor2 = result.at(1);
    strColor3 = result.at(2);
    strColor4 = result.at(3);
#if 0
    // 随机数引擎
    //static std::random_device rd;
    //static std::mt19937 gen(rd());

    static std::mt19937 gen(std::chrono::system_clock::now().time_since_epoch().count());

    // 参数配置 - 调整为更鲜艳的颜色
    const int min_hue_diff = 30;   // 最小色相差可以小一些，因为我们会保持高饱和度和亮度
    const int min_saturation = 60; // 更高的最小饱和度
    const int min_lightness = 100;  // 适中的最小亮度
    const int max_lightness = 150;  // 限制最大亮度避免颜色过浅

    // 1. 在色相环上生成4个基准点（0°, 60°, 120°, 240°） - 更分散的分布
    std::vector<int> base_hues = {0, 60, 120, 240};
    std::shuffle(base_hues.begin(), base_hues.end(), gen);

    // 2. 为每个基准点添加随机偏移（±30°） - 更大的随机范围
    std::uniform_int_distribution<> hue_offset(-30, 30);
    std::uniform_int_distribution<> sat_dist(min_saturation, 100);
    std::uniform_int_distribution<> light_dist(min_lightness, max_lightness);

    std::vector<QColor> colors;
    for (int i = 0; i < 4; ++i) {
        int hue = (base_hues[i] + hue_offset(gen)) % 360;
        hue = hue < 0 ? hue + 360 : hue; // 处理负值

        // 强制与已生成颜色保持最小色相差
        for (const auto &c : colors) {
            int existing_hue = c.hslHue();
            int diff = std::abs(hue - existing_hue);
            diff = std::min(diff, 360 - diff);

            if (diff < min_hue_diff) {
                hue = (existing_hue + (gen() % 2 ? min_hue_diff : -min_hue_diff) + 360) % 360;
            }
        }

        // 确保高饱和度
        int saturation = sat_dist(gen);
        // 确保亮度适中，既不太暗也不太亮
        int lightness = light_dist(gen);

        colors.emplace_back(QColor::fromHsl(
            hue,
            saturation,
            lightness
        ));
    }

    // 3. 转换为输出
    strColor1 = colors[0].name();
    strColor2 = colors[1].name();
    strColor3 = colors[2].name();
    strColor4 = colors[3].name();
#endif
}

// 返回的百分比，前面有“+”、“-”号
QString CWTJ_Base::GetChangeBFB(double dqm, double dqc)
{
    double dchange = dqm - dqc;
    double dbfb = dchange / qAbs(dqc) * 100.0f;
    QString strTemp;
    strTemp.sprintf("%.2f%%", dbfb);
    if (dqm > dqc)
        strTemp = "+" + strTemp;
    return strTemp;
}

// 返回的百分比，前面有“-”号，但是没有“+”号
QString CWTJ_Base::GetBFB(double dfz, double dfm)
{
    double dbfb = dfz / dfm * 100.0f;
    QString strTemp;
    strTemp.sprintf("%.2f", dbfb);
    CutDoubleStringTailZero(strTemp);
    strTemp += "%";
    return strTemp;
}

bool CWTJ_Base::isDFChange(double dqm, double dqc)
{
    int nfd = (dqm - dqc) / qAbs(dqc) * 100.0f;
    nfd = abs(nfd);
    if (nfd >= MAX_DF_FD)
        return true;
    else
        return false;
}

bool CWTJ_Base::isXZChange(double dqm, double dqc)
{
    int nfd = (dqm - dqc) / qAbs(dqc) * 100.0f;
    nfd = abs(nfd);
    if (nfd >= MAX_XZ_FD)
        return true;
    else
        return false;
}

QString CWTJ_Base::GetStrDouble(double dValue)
{
    QString strTemp = QString::number(dValue, 'f', 2);
    return strTemp;
}

QString CWTJ_Base::GetLocaleDouble(double dValue)
{
    // Reports use ASCII digits, comma grouping and a dot decimal separator.
    // System native-digit overrides can corrupt Qt 5.9 formatted amounts.
    const QLocale locale(QLocale::English, QLocale::UnitedStates);
    QString strFormat = locale.toString(dValue, 'f', 2);
    return strFormat;
}

/*QString CWTJ_Base::GetLocaleCutTail0(double dValue)
{
    QLocale locale = QLocale::system();
    QString strFormat = locale.toString(dValue, 'f', 2);
    CutDoubleStringTailZero(strFormat);
    return strFormat;
}*/

// 在用户路径下生成python脚本文件，// 0是python脚本，1是财税文库的
void CWTJ_Base::GetFilePath(QString strName, QString &strFilePath, int nFileType/*=0*/)
{
    QByteArray appData = qgetenv("APPDATA"); // 如果得不到环境变量怎么办呢？
    if (appData.isEmpty())
    {
        UseNativeFile(strName, strFilePath);
        return;
    }

    QString appDataPath = QString::fromUtf8(appData);
    appDataPath.replace("\\", "/");
    QString strOutPath = appDataPath;
    if (nFileType == 0)
        strOutPath += "/bypydsyy";
    else if (nFileType == 1)
        strOutPath += "/bycsyhsyy";
    QFileInfo dirinfo(strOutPath);
    if (!dirinfo.isDir()) // 没有的话，先创建文件夹
    {
        QDir dir(strOutPath);
        dir.mkdir(strOutPath);
    }
    QFileInfo dirinfo2(strOutPath);
    if (!dirinfo2.isDir()) // 创建路径失败，那么就到应用程序的同级，创建bypedsyy路径
    {
        UseNativeFile(strName, strFilePath, nFileType);
        return;
    }

    if (nFileType == 0)
    {
        strOutPath += "/" + strName + "_";
        QDateTime curDateTime = QDateTime::currentDateTime();
        QString strTemp;
        strTemp.sprintf("%02d%02d%02d.py", curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second());
        strOutPath += strTemp;
        strFilePath = strOutPath;
    }
    else if (nFileType == 1)
        strFilePath = strOutPath;
    return;
}

void CWTJ_Base::UseNativeFile(QString strName, QString &strFilePath, int nFileType/*=0*/)
{
    QString strAppPath = QCoreApplication::applicationDirPath();
    int nRIndex = strAppPath.lastIndexOf("/");
    QString strOutPath;
    if (nRIndex > 0)
    {
        strAppPath = strAppPath.left(nRIndex); // 这里之前是nRIndex+1，陶良升于2025-10-24修改为nRIndex
        strOutPath = strAppPath;;
        if (nFileType == 0)
            strOutPath += "/bypydsyy";
        else if (nFileType == 1)
            strOutPath += "/bycsyhsyy";
        QFileInfo dirnew(strOutPath);
        if (!dirnew.isDir()) // 没有的话，先创建文件夹
        {
            QDir dirmk(strOutPath);
            dirmk.mkdir(strOutPath);
        }
    }

    if (nFileType == 0)
    {
        strOutPath += "/" + strName + "_";
        QDateTime curDateTime = QDateTime::currentDateTime();
        QString strTemp;
        strTemp.sprintf("%02d%02d%02d.py", curDateTime.time().hour(), curDateTime.time().minute(), curDateTime.time().second());
        strOutPath += strTemp;
        strFilePath = strOutPath;
    }
    else
        strFilePath = strOutPath;
    return;
}

QString CWTJ_Base::GetZCFZB_SQName(QString strSQName)
{
    QString strReturn;
    if (strSQName.right(1)=="数")
        strReturn = strSQName.left(strSQName.length()-1);
    else if (strSQName.right(2)=="金额" || strSQName.right(2)=="余额" || strSQName.right(2)=="数额" || strSQName.right(2)=="价值" || strSQName.right(2)=="存量")
        strReturn = strSQName.left(strSQName.length()-2);
    else if (strSQName.right(3)=="结存额" || strSQName.right(3)=="存栏量" || strSQName.right(3)=="计量值")
        strReturn = strSQName.left(strSQName.length()-3);
    else if (strSQName.right(4)=="公允价值")
        strReturn = strSQName.left(strSQName.length()-4);
    else
        strReturn = strSQName;

    return strReturn;
}

QString CWTJ_Base::GetTheme(ENUM_Report_Theme etheme)
{
    QStringList strList;
    switch (etheme)
    {
    case etheme_lively: // 活泼
        strList.append("light");
        break;
    case etheme_official: // 正式
        strList.append("infographic");
        break;
    case etheme_simple: // 简洁
        strList.append("macarons");
        break;
    case etheme_dark: // 暗黑
        strList.append("chalk");
        break;
    case etheme_retro: // 复古
        strList.append("romantic");
        break;
    case etheme_random: // 随机
        strList.append("default");
        strList.append("light"); // 没有？
        strList.append("dark");
        strList.append("chalk"); // 有
        strList.append("essos"); // 有
        strList.append("infographic"); // 有
        strList.append("macarons"); // 有
        strList.append("purple-passion"); // 有
        strList.append("roma"); // 有
        strList.append("romantic"); // 有
        strList.append("shine"); // 有
        strList.append("vintage"); // 有
        strList.append("walden"); // 有
        strList.append("westeros"); // 有
        strList.append("wonderland"); // 有
        break;
    default:
        break;
    }

    QString strReturn;
    if (!strList.empty())
        strReturn = strList.at(GetRandomInt(strList.count()-1));
    else
        strReturn = "default";
    return strReturn;
}

int CWTJ_Base::GetRandomInt(int nMax)
{
    // Smart Tax and financial reports may request palette colors concurrently.
    static QMutex randomMutex;
    QMutexLocker lock(&randomMutex);
    /*static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, nMax);
    int nReturn = dist(gen);
    return nReturn;*/
    static std::mt19937 gen(std::chrono::system_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<> dist(0, nMax);
    int nReturn = dist(gen);
    return nReturn;
}

vector<QString> CWTJ_Base::GetPieScript(QString strID, QString strTitle, QStringList lstLabels, QString strBFB, QString strData, ENUM_Report_Theme etheme)
{
    QString strColor1, strColor2, strColor3, strColor4, strColor5;
    GetRandom5ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5);

    vector<QString> vecReturn;
    vecReturn.push_back("	<script>");
    vecReturn.push_back("        const " + strID + "_temp = document.getElementById('" + strID + "').getContext('2d');");
    vecReturn.push_back("        new Chart(" + strID + "_temp, {{type: 'doughnut',");
    vecReturn.push_back("            data: {{labels: [");
    QString strLine, strTemp;
    strLine = "			    ";
    for (int i=0; i<lstLabels.count(); ++i)
    {
        strLine += "'" + lstLabels.at(i) + "', ";
    }
    strLine += "],";
    vecReturn.push_back(strLine);
    vecReturn.push_back("                datasets: [{{");
    vecReturn.push_back("                    data: [" + strBFB + "],");
    vecReturn.push_back("                    amounts: [" + strData + "],");
    strLine = "                    backgroundColor: [";
    for (int i=0; i<lstLabels.count(); ++i)
    {
        strLine += "'";
        switch (i)
        {
        case 0:
            strTemp = hexToRgba(strColor1, 0.7);
            break;
        case 1:
            strTemp = hexToRgba(strColor2, 0.7);
            break;
        case 2:
            strTemp = hexToRgba(strColor3, 0.7);
            break;
        case 3:
            strTemp = hexToRgba(strColor4, 0.7);
            break;
        case 4:
            strTemp = hexToRgba(strColor5, 0.7);
            break;
        default:
            break;
        }
        strLine += strTemp;
        strLine += "', ";
    }
    strLine += "],";
    vecReturn.push_back(strLine);
    QString strTextColor;
    if (etheme == etheme_dark)
        strTextColor = "#cecece";
    else
        strTextColor = "#333";
    vecReturn.push_back("                    borderWidth: 0}}]}},\n"
                        "            options: {{responsive: true, maintainAspectRatio: false, plugins: {{legend: {{position: 'right', labels: {{boxWidth: 12, font: {{size: 13}}, padding: 15}}}},\n"
                        "                    tooltip: {{callbacks: {{label: function(context) {{const index = context.dataIndex; const amount = context.dataset.amounts[index]; return `${{context.label}}：${{amount.toFixed(2)}}万`;}}}}}},\n"
                        "                    title: {{display: true, text: '" + strTitle + "', font: {{size: 13}}}}, datalabels: {{color: '" + strTextColor + "', font: {{size: 12, weight: 'bold'}},\n"
                        "                          formatter: (value, ctx) => {{const amount = ctx.dataset.amounts[ctx.dataIndex]; return amount.toFixed(2) + '万';}},\n"
                        "                              }}}}, cutout: '65%'\n"
                        /*"                        formatter: function(value, context) {{const label = context.chart.data.labels[context.dataIndex];\n"
                        "                            const dataset = context.dataset; const amount = dataset.amounts[context.dataIndex]; const formattedAmount = amount.toFixed(2) + '万元';\n"
                        "                            return `${{label}}\\n${{formattedAmount}} (${{value}}%)`;}},\n"
                        "                        anchor: 'end', align: 'start', connectors: {{color: '#999', width: 1.5, length: 20}}, lineHeight: 1.2, padding: 5}}}}, cutout: '65%'\n"*/
                        "            }},\n"
                        "            plugins: [ChartDataLabels]\n"
                        "        }});\n"
                        "    </script>");

    return vecReturn;
}

vector<QString> CWTJ_Base::GetLineScript(QString strID, bool bQCTop, QString& strLabels, QString& strSQName, QString& strSQData, QString& strBQName, QString& strBQData,
                                         ENUM_Report_Theme etheme)
{
    QString strColor1, strColor2, strColor3, strColor4, strColor5;
    GetRandom5ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5);

    vector<QString> vecReturn;
    vecReturn.push_back("    <script>\n"
                        "        document.addEventListener('DOMContentLoaded', function() {{");
    vecReturn.push_back("            const syz_labels = [" + strLabels + "];");
    vecReturn.push_back("            const syz_bq_linedata = [" + strBQData + "];");
    vecReturn.push_back("            const syz_sq_linedata = [" + strSQData + "];");
    vecReturn.push_back("            const formatNumber = (value) => {{return value.toFixed(2) + '万';}};");
    vecReturn.push_back("            const " + strID + "_temp" + " = document.getElementById('" + strID + "').getContext('2d');");
    vecReturn.push_back("            new Chart(" + strID + "_temp" + ", {{type: 'line', data: {{labels: syz_labels, datasets: [{{");
    vecReturn.push_back("                            label: '" + strSQName + "（万元）',");
    vecReturn.push_back("                            data: syz_sq_linedata,\n"
                        "                            borderColor: '" + hexToRgba(strColor1) + "',\n"
                        "                            backgroundColor: '" + hexToRgba(strColor1, 0.5) + "',\n"
                        "                            tension: 0.3, fill: false, pointRadius: 4,\n"
                        "                            pointBackgroundColor: '" + hexToRgba(strColor1) + "'}},");
    vecReturn.push_back("						{{");
    vecReturn.push_back("                            label: '" + strBQName + "（万元）',");
    vecReturn.push_back("                            data: syz_bq_linedata,\n"
                        "                            borderColor: '" + hexToRgba(strColor2) + "',\n"
                        "                            backgroundColor: '" + hexToRgba(strColor2, 0.5) + "',\n"
                        "                            tension: 0.3, fill: false, pointRadius: 4,\n"
                        "                            pointBackgroundColor: '" + hexToRgba(strColor2) + "'\n"
                        "                        }}]}},");
    vecReturn.push_back("                options: {{responsive: true, maintainAspectRatio: false, plugins: {{legend: {{position: 'top',}},\n"
                        "                        tooltip: {{callbacks: {{label: function(context) {{let label = context.dataset.label || '';\n"
                        "                                    if (label) {{label += ': ';}} if (context.parsed.y !== null) {{label += formatNumber(context.parsed.y);}} return label;}}}}}},\n"
                        "                        datalabels: {{color: function(context) {{return context.dataset.borderColor;}}, font: {{weight: 'bold', size: 13}},\n"
                        "                            formatter: function(value) {{return formatNumber(value);}}, offset: 4, anchor: 'end', align: function(context)");
    if (bQCTop)
        vecReturn.push_back("                                {{return context.datasetIndex===0?'top':'bottom';}}}}}},");
    else
        vecReturn.push_back("                                {{return context.datasetIndex===0?'bottom':'top';}}}}}},");
    QString strTextColor, strZTextColor, strLineColor;
    if (etheme == etheme_dark)
    {
        strTextColor  = "#cecece";
        strZTextColor = "#85898d";
        strLineColor  = "rgba(109, 117, 126, 0.8)";
    }
    else
    {
        strTextColor  = "#333";
        strZTextColor = "#474d55";
        strLineColor  = "rgba(203, 206, 208, 0.8)";
    }
    vecReturn.push_back("                    scales: {{y: {{beginAtZero: true, title: {{display: true, text: '金额（万元）'}},\n"
                        "                            ticks: {{callback: function(value) {{return (value).toFixed(0) + '万';}}, color: '" + strZTextColor + "'}}, grid:{{color: '" + strLineColor + "'}}}},\n"
                        "                            x: {{ticks: {{color: '" + strZTextColor + "'}}, grid:{{color: '" + strLineColor + "'}}}}}}\n"
                        "            }},\n"
                        "            plugins: [ChartDataLabels]}});\n"
                        "        }});\n"
                        "    </script>");
    return vecReturn;
}

vector<QString> CWTJ_Base::GetFSScript(QString strFSID, QString strRadarID, QString strLabel, QString strFS, int nfs, ENUM_Report_Theme etheme)
{
    vector<QString> vecReturn;
    double d1 = nfs + 0.03;
    double d2 = 100.0f - d1;
    QString strD1, strD2;
    strD1.sprintf("%.2f", d1);
    strD2.sprintf("%.2f", d2);

    QString strColor1, strColor2;
    if (nfs >= 80)
    {
        strColor1 = "#165DFF";
        strColor2 = "#36CFC9";
    }
    else if (nfs >= 60)
    {
        strColor1 = "#e55c09";
        strColor2 = "#F6C401";
    }
    else
    {
        strColor1 = "#7e2d8f";
        strColor2 = "#E10E05";
    }

    vecReturn.push_back("    <script>\n"
                        "        document.addEventListener('DOMContentLoaded', function() {{\n"
                        "            const overallScoreCtx = document.getElementById('" + strFSID + "').getContext('2d');\n"
                        "            const gradient = overallScoreCtx.createLinearGradient(0, 0, 200, 200);\n"
                        "            gradient.addColorStop(0, '" + strColor1 + "');\n"
                        "            gradient.addColorStop(1, '" + strColor2 + "');\n"
                        "            const " + strFSID + " = new Chart(overallScoreCtx, {{type: 'doughnut',\n"
                        "                data: {{datasets: [{{data: [" + strD1 + ", " + strD2 + "],\n"
                        "                    backgroundColor: [gradient, '#F2F3F5'], borderWidth: 0, cutout: '75%', hoverOffset: 10}}]}},\n"
                        "                options: {{responsive: true, maintainAspectRatio: true,\n"
                        //"                    scales: {{r: {{pointLabels: {{font:{{size:13}}}}, grid: {{color: 'rgba(255, 255, 255, 0.1)'}}}}}}\n"
                        "                    plugins: {{legend: {{display: false}}, tooltip: {{enabled: false}}}},\n"
                        "                    animation: {{animateRotate: true, animateScale: true, duration: 2000, easing: 'easeOutQuart'}}}}}});");

    QString strColor3, strColor4;
    GetRandom4ColorStr(strColor1, strColor2, strColor3, strColor4);
    QString strTextColor, strZTextColor, strLineColor;
    if (etheme == etheme_dark)
    {
        strTextColor  = "#cecece";
        strZTextColor = "#85898d";
        strLineColor  = "rgba(109, 117, 126, 0.8)";
    }
    else
    {
        strTextColor  = "#333";
        strZTextColor = "#474d55";
        strLineColor  = "rgba(203, 206, 208, 0.8)";
    }
    vecReturn.push_back("            const radarCtx = document.getElementById('" + strRadarID + "').getContext('2d');\n"
                        "            const " + strRadarID + " = new Chart(radarCtx, {{type: 'radar',data: {{\n"
                        "                labels: [" + strLabel + "],\n"
                        "                datasets: [{{label: '维度得分',\n"
                        "                    data: [" + strFS + "],\n"
                        "                    backgroundColor: '" + hexToRgba(strColor1, 0.2) + "', borderColor: '" + strColor1 + "', pointBackgroundColor: '"
                        + strColor1 + "', pointBorderColor: '#fff',\n"
                        "                    pointHoverBackgroundColor: '#fff', pointHoverBorderColor: '" + strColor1 + "', pointRadius: 4, pointHoverRadius: 6}}]}},\n"
                        "                options: {{scales: {{r:{{pointLabels:{{font:{{size:12}}}}, grid:{{color: '" + strLineColor + "'}}, angleLines: {{display: true, color: 'rgba(0, 0, 0, 0.05)'}},\n"
                        "                        suggestedMin: 0, suggestedMax: 10, ticks: {{stepSize: 2, backdropColor: 'transparent'}}}}}},\n"
                        "                    plugins: {{legend: {{display: false}}}},\n"
                        "                    animation: {{duration: 2000, easing: 'easeOutQuart'}}}}}});\n"
                        "            const progressBars = document.querySelectorAll('.progress-value');\n"
                        "            setTimeout(() => {{progressBars.forEach(bar => {{bar.style.width = bar.style.width;}});}}, 300);}});\n"
                        "    </script>");
    return vecReturn;
}

vector<QString> CWTJ_Base::GetBarScript(QString strID, QString &strLabels, QString &strSQName, QString &strSQData, QString &strBQName, QString &strBQData, ENUM_Report_Theme etheme)
{
    QString strColor1, strColor2, strColor3, strColor4, strColor5;
    GetRandom5ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5);

    vector<QString> vecReturn;
    vecReturn.push_back("    <script>");
    vecReturn.push_back("        const " + strID + "_temp = document.getElementById('" + strID + "').getContext('2d');");
    vecReturn.push_back("        new Chart(" + strID + "_temp, {{type: 'bar',");
    vecReturn.push_back("            data: {{labels: [");
    QString strLine, strTemp;
    strLine = "				";
    strLine += strLabels;
    strLine += "],";
    vecReturn.push_back(strLine);
    vecReturn.push_back("                datasets: [");

    strLine = "					{{label: '" + strSQName + "', data: [";
    strLine += strSQData;
    strLine += "],";
    vecReturn.push_back(strLine);
    strLine = "                        backgroundColor: '";
    strLine += hexToRgba(strColor1, 0.7);;
    strLine += "',";
    vecReturn.push_back(strLine);
    vecReturn.push_back("                        borderWidth: 0, borderRadius: {{topLeft: 8, topRight: 8, bottomLeft: 0, bottomRight: 0}}, barPercentage: 0.5, categoryPercentage: 0.6}},");

    strLine = "					{{label: '" + strBQName + "', data: [";
    strLine += strBQData;
    strLine += "],";
    vecReturn.push_back(strLine);
    strLine = "                        backgroundColor: '";
    strLine += hexToRgba(strColor3, 0.7);;
    strLine += "',";
    vecReturn.push_back(strLine);
    vecReturn.push_back("                        borderWidth: 0, borderRadius: {{topLeft: 8, topRight: 8, bottomLeft: 0, bottomRight: 0}}, barPercentage: 0.5, categoryPercentage: 0.6}},");

    QString strTextColor, strZTextColor, strLineColor;
    if (etheme == etheme_dark)
    {
        strTextColor  = "#cecece";
        strZTextColor = "#85898d";
        strLineColor  = "rgba(109, 117, 126, 0.8)";
    }
    else
    {
        strTextColor  = "#333";
        strZTextColor = "#474d55";
        strLineColor  = "rgba(203, 206, 208, 0.8)";
    }
    vecReturn.push_back("						]}},\n"
                        "           options: {{responsive: true, maintainAspectRatio: false,\n"
                        "               plugins: {{legend: {{position: 'top', labels: {{boxWidth: 12, font: {{size: 13}}}}}},\n"
                        "                   tooltip: {{callbacks: {{label: function(context) {{let label = context.dataset.label || '';\n"
                        "                       if (label) {{label += ': ';}}\n"
                        "                       if (context.parsed.y !== null) {{label += new Intl.NumberFormat('zh-CN', {{style: 'currency', currency: 'CNY', minimumFractionDigits: 2}}).format(context.parsed.y);}}\n"
                        "                       return label;}}}}}},\n"
                        "                   datalabels: {{color: '" + strTextColor + "', font: {{size: 13, weight: 'bold'}},\n"
                        "                   formatter: function(value) {{return value.toFixed(2) + '万';}},\n"
                        "                       anchor: 'end', align: 'top', padding: {{top: 2, right: 2}}}}}},\n"
                        "               scales: {{y: {{beginAtZero: true, ticks: {{callback: function(value) {{\n"
                        "                       return value.toFixed(2) + '万';}}, font: {{size: 13}}, color: '" + strZTextColor + "'}}, grid:{{color: '" + strLineColor + "'}}}},\n"
                        "                   x: {{ticks: {{font: {{size: 13}}, color: '" + strZTextColor + "'}}, grid:{{color: '" + strLineColor + "'}}}}}}\n"
                        "           }},\n"
                        "           plugins: [ChartDataLabels]\n"
                        "       }});");
    vecReturn.push_back("	</script>");

    return vecReturn;
}

// strID是id的名称，lstLabels指的横坐标的名称，lstSQBQName指的上期还是本期的名称，lstData每一期的数值；
// lstSQBQName的元素个数，和lstData应该保持一致
vector<QString> CWTJ_Base::GetBarScript(QString strID, QStringList lstLabels, QStringList lstSQBQName, QStringList lstData, ENUM_Report_Theme etheme)
{
    QString strColor1, strColor2, strColor3, strColor4, strColor5;
    GetRandom5ColorStr(strColor1, strColor2, strColor3, strColor4, strColor5);

    vector<QString> vecReturn;
    vecReturn.push_back("    <script>");
    vecReturn.push_back("        const " + strID + "_temp = document.getElementById('" + strID + "').getContext('2d');");
    vecReturn.push_back("        new Chart(" + strID + "_temp, {{type: 'bar',");
    vecReturn.push_back("            data: {{labels: [");
    QString strLine, strTemp;
    strLine = "				";
    for (int i=0; i<lstLabels.count(); ++i)
    {
        strLine += "'" + lstLabels.at(i) + "', ";
    }
    strLine += "],";
    vecReturn.push_back(strLine);
    vecReturn.push_back("                datasets: [");
    for (int i=0; i<lstSQBQName.count(); ++i)
    {
        strLine = "					{{label: '" + lstSQBQName.at(i) + "', data: [";
        strLine += lstData.at(i);
        strLine += "],";
        vecReturn.push_back(strLine);
        strLine = "                        backgroundColor: '";
        switch (i)
        {
        case 0:
            strTemp = hexToRgba(strColor1, 0.7);
            break;
        case 1:
            strTemp = hexToRgba(strColor2, 0.7);
            break;
        case 2:
            strTemp = hexToRgba(strColor3, 0.7);
            break;
        case 3:
            strTemp = hexToRgba(strColor4, 0.7);
            break;
        case 4:
            strTemp = hexToRgba(strColor5, 0.7);
            break;
        default:
            break;
        }
        strLine += strTemp;
        strLine += "',";
        vecReturn.push_back(strLine);
        vecReturn.push_back("                        borderWidth: 0, borderRadius: {{topLeft: 8, topRight: 8, bottomLeft: 0, bottomRight: 0}}, barPercentage: 0.5, categoryPercentage: 0.6}},");
    }
    QString strTextColor, strZTextColor, strLineColor;
    if (etheme == etheme_dark)
    {
        strTextColor  = "#cecece";
        strZTextColor = "#85898d";
        strLineColor  = "rgba(109, 117, 126, 0.8)";
    }
    else
    {
        strTextColor  = "#333";
        strZTextColor = "#474d55";
        strLineColor  = "rgba(203, 206, 208, 0.8)";
    }
    vecReturn.push_back("						]}},\n"
                        "           options: {{responsive: true, maintainAspectRatio: false,\n"
                        "               plugins: {{legend: {{position: 'top', labels: {{boxWidth: 12, font: {{size: 13}}}}}},\n"
                        "                   tooltip: {{callbacks: {{label: function(context) {{let label = context.dataset.label || '';\n"
                        "                       if (label) {{label += ': ';}}\n"
                        "                       if (context.parsed.y !== null) {{label += new Intl.NumberFormat('zh-CN', {{style: 'currency', currency: 'CNY', minimumFractionDigits: 2}}).format(context.parsed.y);}}\n"
                        "                       return label;}}}}}},\n"
                        "                   datalabels: {{color: '" + strTextColor + "', font: {{size: 13, weight: 'bold'}},\n"
                        "                   formatter: function(value) {{return value.toFixed(2) + '万';}},\n"
                        "                       anchor: 'end', align: 'top', padding: {{top: 2, right: 2}}}}}},\n"
                        "               scales: {{y: {{beginAtZero: true, ticks: {{callback: function(value) {{\n"
                        "                       return value.toFixed(2) + '万';}}, font: {{size: 13}}, color: '" + strZTextColor + "'}}, grid:{{color: '" + strLineColor + "'}}}},\n"
                        "                   x: {{ticks: {{font: {{size: 13}}, color: '" + strZTextColor + "'}}, grid:{{color: '" + strLineColor + "'}}}}}}\n"
                        "           }},\n"
                        "           plugins: [ChartDataLabels]\n"
                        "       }});");
    vecReturn.push_back("	</script>");

    return vecReturn;
}

vector<QString> CWTJ_Base::GetSYZTablHtml(QString strCaption, vector<QStringList> vecContent, ENUM_Report_Theme etheme)
{
    (void)strCaption;
    vector<QString> vecReturn;
    if (vecContent.empty())
        return vecReturn;
    QStringList strList1 = vecContent.at(0);
    if (strList1.empty())
        return vecReturn;

    vecReturn.push_back("                    <div class=\"h-auto\">\n"
                        "                        <table class=\"min-w-full\">\n"
                        "                            <thead>");
    vecReturn.push_back("                                <tr class=\"border-b border-gray-" + (QString)((etheme==etheme_dark)?"500":"200") + "\">");
    for (int i=0; i<strList1.count(); ++i)
    {
        if (i == 0)
            vecReturn.push_back("                                    <th class=\"py-3 text-left text-sm font-medium text-neutral\">" + strList1.at(i) + "</th>");
        else
            vecReturn.push_back("                                    <th class=\"py-3 text-right text-sm font-medium text-neutral\">" + strList1.at(i) + "</th>");
    }
    vecReturn.push_back("                                </tr>\n"
                        "                            </thead>\n"
                        "                            <tbody>");
    for (size_t i=1; i<vecContent.size(); ++i)
    {
        if (i != vecContent.size()-1)
        {
            if (etheme == etheme_retro)
                vecReturn.push_back("                                <tr class=\"border-b border-gray-100\">");
            else
                vecReturn.push_back("                                <tr class=\"border-b border-gray-100 hover:bg-gray-" + (QString)((etheme==etheme_dark)?"700":"50") + "\">");
        }
        else
        {
            if (etheme == etheme_retro)
                vecReturn.push_back("                                <tr class=\"custom-total-row font-medium\">");
            else
                vecReturn.push_back("                                <tr class=\"bg-gray-" + (QString)((etheme==etheme_dark)?"700":"50") + " font-medium\">");
        }
        for (int j=0; j<vecContent.at(i).count(); ++j)
        {
            QString str = vecContent.at(i).at(j);
            if (j == 0)
                vecReturn.push_back("                                    <td class=\"py-3 text-sm text-gray-" + (QString)((etheme==etheme_dark)?"400":"800") + "\">" + str + "</td>");
            else
                vecReturn.push_back("                                    <td class=\"py-3 text-sm text-right text-gray-" + (QString)((etheme==etheme_dark)?"400":"800")
                                    + " number-format\">" + str + "</td>");
        }
        vecReturn.push_back("                                </tr>");
    }
    vecReturn.push_back("                            </tbody>\n"
                        "                        </table>\n"
                        "                    </div>");

    return vecReturn;
}

vector<QString> CWTJ_Base::GetRightTableHtml(QString strCaption, vector<QStringList> vecContent, set<int> setHighLight, ENUM_Report_Theme etheme)
{
    (void)strCaption;
    vector<QString> vecReturn;
    if (vecContent.empty())
        return vecReturn;
    QStringList strList1 = vecContent.at(0);
    if (strList1.empty())
        return vecReturn;

    QString strLineColor;
    if (etheme == etheme_dark)
        strLineColor = "500";
    else if (etheme == etheme_retro)
        strLineColor = "400";
    else
        strLineColor = "200";
    vecReturn.push_back("                    <div class=\"flex flex-col h-full\">");
    vecReturn.push_back("                        <div class=\"overflow-x-auto h-full flex flex-col p-3 rounded\">");
    vecReturn.push_back("                            <table class=\"min-w-full border-collapse text-base flex-grow\">");
    vecReturn.push_back("                                <thead>");
    vecReturn.push_back("                                    <tr class=\"bg-gray-100\">");
    for (int i=0; i<strList1.count(); ++i)
    {
        if (i == 0)
            vecReturn.push_back("                                        <th class=\"py-2 px-3 border border-gray-" + strLineColor + " text-left\">" + strList1.at(i) + "</th>");
        else
            vecReturn.push_back("                                        <th class=\"py-2 px-3 border border-gray-" + strLineColor + " text-right\">" + strList1.at(i) + "</th>");
    }
    vecReturn.push_back("                                    </tr>");
    vecReturn.push_back("                                </thead>");
    vecReturn.push_back("                                <tbody>");
    for (size_t i=1; i<vecContent.size(); ++i)
    {
        vecReturn.push_back("                                    <tr>");
        for (int j=0; j<vecContent.at(i).count(); ++j)
        {
            QString str = vecContent.at(i).at(j);
            if (j == 0)
            {
                if (setHighLight.find(j+1) == setHighLight.end())
                    vecReturn.push_back("                                        <td class=\"py-2 px-3 border border-gray-" + strLineColor + " text-left font-medium\">" + str + "</td>");
                else
                    vecReturn.push_back("                                        <td class=\"py-2 px-3 border border-gray-" + strLineColor + " text-left text-red-500\">" + str + "</td>");
            }
            else
            {
                if (setHighLight.find(j+1) == setHighLight.end())
                    vecReturn.push_back("                                        <td class=\"py-2 px-3 border border-gray-" + strLineColor + " text-right font-medium\">" + str + "</td>");
                else
                    vecReturn.push_back("                                        <td class=\"py-2 px-3 border border-gray-" + strLineColor + " text-right text-red-500\">" + str + "</td>");
            }
        }
        vecReturn.push_back("                                    </tr>");
    }
    vecReturn.push_back("                                </tbody>");
    vecReturn.push_back("                            </table>");
    vecReturn.push_back("                        </div>");
    vecReturn.push_back("                    </div>");
    return vecReturn;
}

vector<QString> CWTJ_Base::GetSWZCTableHtml(QString strCaption, vector<QStringList> vecContent, ENUM_Report_Theme etheme)
{
    (void)strCaption;
    vector<QString> vecReturn;
    if (vecContent.empty())
        return vecReturn;
    QStringList strList1 = vecContent.at(0);
    if (strList1.empty())
        return vecReturn;

    if (etheme == etheme_simple)
        vecReturn.push_back("            <div class=\"overflow-x-auto\">");
    else
        vecReturn.push_back("            <div class=\"overflow-x-auto rounded-lg border border-gray-" + (QString)((etheme==etheme_dark)?"500":"200") + "\">");
    vecReturn.push_back("                <table class=\"min-w-full divide-y divide-gray-" + (QString)((etheme==etheme_dark)?"500":"200") + "\">\n"
                        "                    <thead class=\"bg-light\">\n"
                        "                        <tr>");
    for (int i=0; i<strList1.count(); ++i)
    {
        if (i == 0)
            vecReturn.push_back("                            <th class=\"px-6 py-4 text-left text-neutral uppercase tracking-wider\">" + strList1.at(i) + "</th>");
        else
            vecReturn.push_back("                            <th class=\"px-6 py-4 text-right text-neutral uppercase tracking-wider\">" + strList1.at(i) + "</th>");
    }
    vecReturn.push_back("                        </tr>\n"
                        "                    </thead>");
    if (etheme == etheme_retro)
        vecReturn.push_back("                    <tbody class=\"divide-y divide-gray-200\">");
    else
        vecReturn.push_back("                    <tbody class=\"bg-" + (QString)((etheme==etheme_dark)?"gray-800":"white") + " divide-y divide-gray-200\">");
    for (size_t i=1; i<vecContent.size(); ++i)
    {
        vecReturn.push_back("                        <tr class=\"hover:bg-light/50 transition-colors\">");
        for (int j=0; j<vecContent.at(i).count(); ++j)
        {
            QString str = vecContent.at(i).at(j);
            if (j == 0)
                vecReturn.push_back("                            <td class=\"px-6 py-4 whitespace-nowrap font-medium\">" + str + "</td>");
            else
            {
                if (str == "--")
                    vecReturn.push_back("                            <td class=\"px-6 py-4 whitespace-nowrap text-right\">" + str + "</td>");
                else if (str.left(1) == "+")
                    vecReturn.push_back("                            <td class=\"px-6 py-4 whitespace-nowrap text-right text-success\">" + str + "</td>");
                else if (str.left(1) == "-")
                    vecReturn.push_back("                            <td class=\"px-6 py-4 whitespace-nowrap text-right text-danger\">" + str + "</td>");
                else
                    vecReturn.push_back("                            <td class=\"px-6 py-4 whitespace-nowrap text-right\">" + str + "</td>");
            }
        }
        vecReturn.push_back("                        </tr>");
    }
    vecReturn.push_back("                    </tbody>\n"
                        "                </table>\n"
                        "            </div>");

    return vecReturn;
}

vector<QString> CWTJ_Base::GetZXTableHtml(QStringList &lstName, vector<double> &vecValue)
{
    vector<QString> vecReturn;
    vecReturn.push_back("                    <table class=\"w-full text-left border-collapse\">\n"
                        "                        <tbody>");
    for (size_t i=0; i<vecValue.size(); ++i)
    {
        if (vecValue.at(i) != 0.0f)
        {
            vecReturn.push_back("                            <tr class=\"border-b border-gray-100 hover:bg-gray-50 transition-colors\">");
            vecReturn.push_back("                                <td class=\"py-4 px-2 text-gray-700\">" + lstName.at(i) + "</td>");
            vecReturn.push_back("                                <td class=\"py-4 px-2 text-right font-medium amount-cell\">" + GetLocaleDouble(vecValue.at(i)) + "</td>");
            vecReturn.push_back("                            </tr>");
        }
    }
    vecReturn.push_back("                        </tbody>\n"
                        "                    </table>");

    return vecReturn;
}

vector<QString> CWTJ_Base::GetTableHtml(QString strCaption, vector<QStringList> vecContent, set<int> setHighLight, ENUM_Report_Theme etheme)
{
    vector<QString> vecReturn;
    if (vecContent.empty())
        return vecReturn;
    QStringList strList1 = vecContent.at(0);
    if (strList1.empty())
        return vecReturn;

    vecReturn.push_back("            <div class=\"table-container\">");
    vecReturn.push_back("                <table>");
    if (etheme == etheme_dark)
        vecReturn.push_back("                    <caption style=\"font-size: 15px; color: white; font-weight: bold;\">" + strCaption + "</caption>");
    else
        vecReturn.push_back("                    <caption style=\"font-size: 15px; font-weight: bold;\">" + strCaption + "</caption>");
    vecReturn.push_back("                    <tr>");
    for (int i=0; i<strList1.count(); ++i)
    {
        vecReturn.push_back("                        <th>" + strList1.at(i) + "</th>");
    }
    vecReturn.push_back("                    </tr>");
    for (size_t i=1; i<vecContent.size(); ++i)
    {
        vecReturn.push_back("                    <tr>");
        for (int j=0; j<vecContent.at(i).count(); ++j)
        {
            QString str = vecContent.at(i).at(j);
            if (j==0 && (strCaption=="关键财务指标" || strCaption=="指标数据说明"))
                str+=SourceHoverText::financialMetricIcon(str);
            if (setHighLight.find(j+1) == setHighLight.end())
                vecReturn.push_back("                        <td>" + str + "</td>");
            else
                vecReturn.push_back("                        <td class=\"highlight\">" + str + "</td>");
        }
        vecReturn.push_back("                    </tr>");
    }
    vecReturn.push_back("                </table>");
    vecReturn.push_back("            </div>");
    return vecReturn;
}

CityDataManager* CityDataManager::instance = nullptr;
CityDataManager::CityDataManager()
{
    QString strFilePath = QCoreApplication::applicationDirPath() + "/cities.dll";
    loadCitiesFromFile(strFilePath); // 从系统目录加载
}

CityDataManager* CityDataManager::getInstance()
{
    if (!instance)
        instance = new CityDataManager();
    return instance;
}

bool CityDataManager::loadCitiesFromFile(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    in.setCodec("UTF-8");
    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty() && !line.startsWith('#')) // 忽略注释行
            cities.insert(line);  // std::set的插入操作
    }
    file.close();
    return true;
}

QString CityDataManager::matchCity(const QString &text)
{
    for (int len = text.length(); len > 0; --len)
    {
        QString prefix = text.left(len);
        if (cities.find(prefix) != cities.end()) // 使用std::set的find方法查找
            return prefix;
    }
    return "";
}

QString CityDataManager::buildCityRegexPattern()
{
    QStringList patterns;
    // 只包含常见的地级市，避免正则表达式过长
    std::set<QString> specialCities = {
        "北京", "上海", "天津", "重庆",
        "石家庄", "太原", "呼和浩特", "沈阳", "长春", "哈尔滨",
        "南京", "杭州", "合肥", "福州", "南昌", "济南",
        "郑州", "武汉", "长沙", "广州", "南宁", "海口",
        "成都", "贵阳", "昆明", "拉萨", "西安", "兰州", "西宁", "银川", "乌鲁木齐"};

    std::set<QString> majorCities;
    for (const QString& city : cities)
    {
        if (specialCities.find(city) != specialCities.end() || city.endsWith("市")) // 检查是否为特殊城市或以"市"结尾
            majorCities.insert(city);
    }

    for (const QString& city : majorCities) // 构建正则表达式模式
    {
        patterns.append(QRegularExpression::escape(city));
    }

    return patterns.join("|");
}

QString CWTJ_Base::GetCompanyRegion(QString &companyName)
{
    CityDataManager* cityManager = CityDataManager::getInstance();

    // 构建地区匹配正则表达式（动态生成）
    QString cityPattern = cityManager->buildCityRegexPattern();
    QString regionPattern = QString("^((.+?[省市县区])|(%1))").arg(cityPattern);
    QRegularExpression regionRegex(regionPattern);

    // 提取地区信息
    QRegularExpressionMatch regionMatch = regionRegex.match(companyName);
    QString region = regionMatch.hasMatch() ? regionMatch.captured(1) : "";

    // 如果正则表达式未匹配到，尝试精确匹配
    if (region.isEmpty()) {
        region = cityManager->matchCity(companyName);
    }

    return region;
}

QString CWTJ_Base::MaskCompanyName(QString &companyName)
{
    CityDataManager* cityManager = CityDataManager::getInstance();

    // 构建地区匹配正则表达式（动态生成）
    QString cityPattern = cityManager->buildCityRegexPattern();
    QString regionPattern = QString("^((.+?[省市县区])|(%1))").arg(cityPattern);
    QRegularExpression regionRegex(regionPattern);

    // 提取地区信息
    QRegularExpressionMatch regionMatch = regionRegex.match(companyName);
    QString region = regionMatch.hasMatch() ? regionMatch.captured(1) : "";

    // 如果正则表达式未匹配到，尝试精确匹配
    if (region.isEmpty()) {
        region = cityManager->matchCity(companyName);
    }

    // 提取公司类型
    QRegularExpression typeRegex("(有限责任公司|股份有限公司|有限公司|集团公司|合伙企业|事务所|中心|研究院|学校|医院|厂|店|行|社|部|馆|所|公司|楼)$");
    QRegularExpressionMatch typeMatch = typeRegex.match(companyName);
    QString companyType = typeMatch.hasMatch() ? typeMatch.captured(1) : "";

    // 计算中间部分长度
    int regionLength = region.length();
    int typeLength = companyType.length();
    int originalLength = companyName.length();

    // 确保有中间部分可替换
    if (regionLength + typeLength < originalLength && regionLength > 0) {
        int middleLength = originalLength - regionLength - typeLength;
        return region + QString(middleLength, '*') + companyType;
    }

    return companyName; // 无需替换时返回原字符串
}

QString CWTJ_Base::GetHoleYSHtml(ENUM_Report_Theme etheme)
{
    QStringList strList;

    /*strList.append("    <style>\n"
                   "          * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'PingFang SC', sans-serif;}}\n"
                   "          body {{background: #f0f2f5;}}\n"
                   "          .container {{max-width: 1200px; margin: 0 auto; padding: 30px;}}\n"
                   "          .header {{text-align: center; background: #fff; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.05);}}\n"
                   "          .logo {{font-size: 36px; color: #1a73e8; font-weight: bold; margin-bottom: 10px;}}\n"
                   "          .report-title {{font-size: 24px; color: #333;}}\n"
                   "          .section {{display: flex; flex-direction: column; background: #fff; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.05); overflow: hidden;}}\n"
                   "          .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "          .table-container {{overflow-x: auto; min-height: fit-content; margin-bottom: 20px;}}\n"
                   "          table {{width: 100%; border-collapse: collapse;}}\n"
                   "          th, td {{padding: 15px; text-align: left; border-bottom: 1px solid #e0e0e0;}}\n"
                   "          th {{background: #f8f9fa; color: #1a73e8; font-weight: 500;}}\n"
                   "          .key-indicator {{display: flex; justify-content: space-around; flex-wrap: wrap; gap: 30px;}}\n"
                   "          .indicator-card {{background: #1a73e8; color: white; padding: 20px; border-radius: 10px; text-align: center; width: 280px; transition: transform 0.3s;}}\n"
                   "          .indicator-card:hover {{transform: translateY(-5px); box-shadow: 0 8px 15px rgba(26,115,232,0.2);}}\n"
                   "          .sub-title {{font-size: 18px; margin-bottom: 10px; color: #666;}}\n"
                   "          .highlight {{color: #ff4444;}}\n"
                   "          .analysis-text {{margin-top: 5px;}}\n"
                   "    </style>");*/ // 跟白色背景分块其实是一样的风格
    strList.append("    <style>\n"
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', sans-serif;}}\n"
                   "        body {{background: #f5f7fa; line-height: 1.6;}}\n"
                   "        .container {{max-width: 1440px; margin: 0 auto; padding: 2rem;}}\n"
                   "        .header {{text-align: center; background: #ffffff; padding: 2.5rem; border-radius: 1.25rem; margin-bottom: 2rem; box-shadow: 0 4px 12px rgba(0,0,0,0.06); transition: transform 0.3s ease;}}\n"
                   "        .header:hover {{transform: translateY(-8px);}}\n"
                   "        .logo {{font-size: 2.25rem; color: #2563eb; font-weight: 600; margin-bottom: 0.75rem; letter-spacing: -0.5px;}}\n"
                   "        .report-title {{font-size: 1.5rem; color: #1d2939; font-weight: 500;}}\n"
                   "        .section {{display:flex; flex-direction:column; background:#ffffff; padding:2rem; border-radius:1rem; margin-bottom:2rem; box-shadow:0 2px 8px rgba(0,0,0,0.04); gap:1.5rem; transition:transform 0.3s ease;}}\n"
                   "        .section:hover {{transform: translateY(-8px);}}\n"
                   "        .chart-container {{height: 400px; margin: 15px auto; width: 100%; max-width: 1200px; border-radius: 0.75rem; overflow: hidden; box-shadow: 0 6px 18px rgba(37,99,235,0.12);}}\n"
                   "        .table-container {{overflow-x: auto; margin-bottom: 1.5rem; border-radius: 0.75rem; background: #fff;}}\n"
                   "        table {{width: 100%; border-collapse: collapse; min-width: 600px;}}\n"
                   "        th, td {{padding: 1rem; text-align: left; border-bottom: 2px solid #e5e7eb;}}\n"
                   "        th {{background: #f3f4f6; color: #2563eb; font-weight: 500; position: sticky; top: 0;}}\n"
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #f8f0fc; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .sub-title {{font-size: 1.125rem; margin-bottom: 0.5rem; color: #6b7280; font-weight: 400;}}\n" // 2级标题
                   "        .highlight {{color: #dc2626; font-weight: 500; font-size: 1.25rem;}}\n"
                   //"        .analysis-text {{font-size: 0.9rem; color: #4b5563; line-height: 1.4;}}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   //"        .cy-h {{width: 315px; flex: 1; background: #fff; border-radius: 6px; padding: 15px; box-shadow: 0 2px 4px rgba(0,0,0,0.1); border-top: 3px solid;}}\n"
                   //"        .good-h {{border-top-color: #28a745;}}\n"
                   //"        .risk-h {{border-top-color: #dc3545;}}\n"
                   //"        .suggestion-h {{border-top-color: #007bff;}}\n"
                   //"        .cy-h h3 {{margin: 0 0 10px 0; font-size: 16px; color: #333; display: flex; align-items: center;}}\n"
                   //"        .cy-h h3::before {{content: \"•\"; margin-right: 6px; font-size: 18px;}}\n"
                   //"        .good-h h3::before {{ color: #28a745; }}\n"
                   //"        .risk-h h3::before {{ color: #dc3545; }}\n"
                   //"        .suggestion-h h3::before {{ color: #007bff; }}\n"
                   //"        .cy-h ul {{margin: 0; padding-left: 20px;}}\n"
                   //"        .cy-h li {{font-size: 14px; line-height: 1.5; margin-bottom: 5px; color: #555;}}\n"
                   //"        .cy-h li:last-child {{ margin-bottom: 0;}}\n" // 以下都是跟最后的总结部分相关的样式
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css\" rel=\"stylesheet\">\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-shadow {{\n"
                   "                box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1), 0 4px 6px -2px rgba(0, 0, 0, 0.05);\n"
                   "            }}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 分块的模式
    strList.append("    <style>\n"
                   "        * {{font-family: 'Segoe UI', sans-serif; margin: 0; padding: 0; box-sizing: border-box;}}\n"
                   "        body {{background: #f5f7fa; padding: 20px;}}\n"
                   "        .container {{max-width: 1200px; margin: 0 auto; background: white; border-radius: 10px; box-shadow: 0 4px 12px rgba(0,0,0,0.05);}}\n"
                   "        .header {{text-align: center; padding: 30px; background: #007bff; color: white; border-radius: 10px 10px 0 0;}}\n"
                   "        .logo {{font-size: 36px; color: #fff; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #f0f0f0;}}\n"
                   "        .section {{padding: 30px; border-bottom: 2px solid #a5998c;}}\n"
                   "        .section:last-child {{border-bottom: none;}}\n"
                   "        .title {{color: #007bff; font-size: 1.8em; margin-bottom: 20px;}}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .table-container {{overflow-x: auto; min-height: fit-content; margin-bottom: 20px;}}\n"
                   "        table {{width: 100%; border-collapse: collapse;}}\n"
                   "        th, td {{padding: 15px; text-align: left; border-bottom: 1px solid #e0e0e0;}}\n"
                   "        th {{background: #f8f9fa; color: #1a73e8; font-weight: 500;}}\n"
                   "        .data-metric {{display: flex; max-width: 900px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 不能取消，有种情况下的利润部分的指标用了这个
                   "        .data-card {{text-align: center; padding: 15px; background: #e9f1fa; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n"
                   "        .highlight {{ color: #dc3545; }}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n"
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 2rem;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css\" rel=\"stylesheet\">\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-shadow {{\n"
                   "                box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1), 0 4px 6px -2px rgba(0, 0, 0, 0.05);\n"
                   "            }}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 最上面标题部分为蓝色
    strList.append("    <style>\n"
                   "        body {{font-family: '微软雅黑', sans-serif; margin: 0; padding: 0; display: flex; flex-direction: column; align-items: center; min-height: 100vh; background-color: #f5f5f5;}}\n"
                   "        .container {{max-width: 1200px; width: 100%; margin: 20px auto; padding: 20px;background-color: white; border-radius: 6px; box-shadow: 0 0 10px rgba(0,0,0,0.1);}}\n"
                   "        .header {{ text-align: center; margin-bottom: 30px; }}\n"
                   "        .logo {{font-size: 36px; color: #1a73e8; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #333;}}\n"
                   "        .section {{ margin-bottom: 40px; width: 100%;}}\n"
                   "        .subheader {{ color: #2c3e50; border-bottom: 2px solid #3498db; padding-bottom: 10px; margin-bottom: 20px; }}\n"
                   //"        .chart-container {{ display: flex; justify-content: space-between; margin: 20px 0; }}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .chart {{ flex: 1; max-width: 48%; background: #fff; padding: 15px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }}\n"
                   "        table {{ width: 100%; border-collapse: collapse; margin-top: 15px; }}\n"
                   "        th, td {{ padding: 12px; text-align: left; border-bottom: 1px solid #e0e0e0; }}\n"
                   "        th {{ background: #f8f9fa; color: #333; }}\n"
                   "        .data-metric {{display: flex; max-width: 900px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n"
                   "        .data-card {{text-align: center; padding: 15px; background: #fcf9f1; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n"
//                   "        .key-data {{ display: flex; justify-content: space-around; margin: 30px 0; }}\n"
//                   "        .data-card {{ text-align: center; padding: 18px; background: #007BFF; border-radius: 8px; }}\n"
                   "        .highlight {{ color: #27ae60; font-weight: bold; }}\n"
                   "        .warning {{ color: #e74c3c; font-weight: bold; }}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n"
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 2rem;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css\" rel=\"stylesheet\">\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-shadow {{\n"
                   "                box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1), 0 4px 6px -2px rgba(0, 0, 0, 0.05);\n"
                   "            }}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 没有块边框的平铺模式
    strList.append("    <style>\n"
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;}}\n"
                   "        body {{background: #121212;}}\n"
                   "        .container {{max-width: 1200px; margin: 0 auto; padding: 30px;}}\n"
                   "        .header {{text-align: center; background: #23324e; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.2);}}\n"
                   "        .logo {{font-size: 36px; color: #00BFFF; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #e0e0e0;}}\n"
                   "        .section {{display: flex; flex-direction: column; background: #293441; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.2); overflow: hidden;}}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .table-container {{overflow-x: auto; min-height: fit-content; margin-bottom: 20px;}}\n"
                   "        table {{width: 100%; border-collapse: collapse;}}\n"
                   "        th, td {{padding: 15px; text-align: left; border-bottom: 1px solid #cdcdcd; color: #e0e0e0;}}\n" // 表格每一行的样式
                   "        th {{background: #121212; color: #00BFFF; font-weight: 500;}}\n" // 表格的标题部分样式
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #3b71d5; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .key-indicator {{display: flex; justify-content: space-around; flex-wrap: wrap; gap: 30px;}}\n"
                   "        .indicator-card {{background: #00BFFF; color: white; padding: 20px; border-radius: 10px; text-align: center; width: 280px; transition: transform 0.3s;}}\n"
                   "        .indicator-card:hover {{transform: translateY(-5px); box-shadow: 0 8px 15px rgba(0, 191, 255, 0.2);}}\n"
                   "        .sub-title {{font-size: 18px; margin-bottom: 10px; color: #c9c9c9;}}\n" // 2级标题
                   "        .highlight {{color: #FF6347;}}\n"
                   "        .analysis-text {{margin-top: 5px;}}\n"
                   "        .blue-rounded-box {{background-color: #121212; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        p {{color: #e0e0e0;}}\n" // 以下都是跟最后的总结部分相关的样式
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: #293441; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css\" rel=\"stylesheet\">\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-shadow {{\n"
                   "                box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1), 0 4px 6px -2px rgba(0, 0, 0, 0.05);\n"
                   "            }}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 暗黑风格
    strList.append("    <style>\n"
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;}}\n"
                   "        body {{background: #e9e4d4;}}\n"
                   "        .container {{max-width: 1200px; margin: 0 auto; padding: 30px;}}\n"
                   "        .header {{text-align: center; background: #dacbb3; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); border: 2px solid #b8a78f;}}\n"
                   "        .logo {{font-size: 36px; color: #795548; font-weight: bold; margin-bottom: 10px; text-shadow: 2px 2px 4px rgba(0,0,0,0.1);}}\n"
                   "        .report-title {{font-size: 24px; color: #5d4037;}}\n"
                   "        .section {{display: flex; flex-direction: column; background: #F0E8CB; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); border: 2px solid #b8a78f; overflow: hidden;}}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .table-container {{overflow-x: auto; margin-bottom: 1.5rem; border-radius: 0.75rem; background: #F0E8CD;}}\n"
                   "        table {{width: 100%; border-collapse: collapse; min-width: 600px;}}\n"
                   "        th, td {{padding: 1rem; text-align: left; border-bottom: 2px solid #dacbb3;}}\n"
                   "        th {{background: #c9b088; color: #2563eb; font-weight: 500; position: sticky; top: 0;}}\n"
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #c9b088; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .blue-rounded-box {{background-color: #c9b088; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .key-indicator {{display: flex; justify-content: space-around; flex-wrap: wrap; gap: 30px;}}\n"
                   "        .indicator-card {{background: #795548; color: white; padding: 20px; border-radius: 10px; text-align: center; width: 280px; transition: transform 0.3s;}}\n"
                   "        .indicator-card:hover {{transform: translateY(-5px); box-shadow: 0 8px 15px rgba(121, 85, 72, 0.2);}}\n"
                   "        .sub-title {{font-size: 18px; margin-bottom: 10px; color: #6d4c41;}}\n"
                   "        .highlight {{color: #9c27b0;}}\n"
                   "        .analysis-text {{margin-top: 5px;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: #F0E8CB; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #b8a78f;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css\" rel=\"stylesheet\">\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-shadow {{\n"
                   "                box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1), 0 4px 6px -2px rgba(0, 0, 0, 0.05);\n"
                   "            }}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 黄色背景复古风格

    switch (etheme)
    {
    case etheme_lively:
        return strList.at(0);
        break;
    case etheme_official:
        return strList.at(1);
        break;
    case etheme_simple:
        return strList.at(2);
        break;
    case etheme_dark:
        return strList.at(3);
        break;
    case etheme_retro:
        return strList.at(4);
        break;
    case etheme_random:
        return strList.at(GetRandomInt(2));
    default:
        return QString();
    }
}

QString CWTJ_Base::GetBorderColor(int nIndex, ENUM_Report_Theme etheme, double dRate)
{
    QStringList lstColor;
    if (etheme == etheme_dark)
        lstColor = QStringList({"#83a8fe", "#2EA3BF", "#95b20b", "#EF4444", "#ffa2ff", "#ea50f0", "#006fda", "#F59E0B", "#0bc325", "#8874ff", "#8f40f2", "#036d64", "#ffeb3b", "#a22200", "#2196f3"});
    else if (etheme == etheme_retro)
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2", "#8f40f2", "#0e1a79", "#9a5f0a", "#a22200", "#2196f3"});
    else
        lstColor = QStringList({"#316BF3", "#2EA3BF", "#95b20b", "#EF4444", "#800080", "#ea50f0", "#0c4c8a", "#F59E0B", "#0bc325", "#4b2ff2", "#8f40f2", "#036d64", "#9a5f0a", "#a22200", "#2196f3"});
    return hexToRgba(lstColor.at(nIndex), dRate);
}

QString CWTJ_Base::GetGQHtml()
{
    QString strReturn;
    strReturn = "    <style>\n"
                "        body {{\n"
                "            font-family: 'Microsoft YaHei', 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;\n"
                "            background-color: #f8f9fa;\n"
                "            color: #343a40;\n"
                "        }}\n"
                "        .report-container {{\n"
                "            max-width: 1100px;\n"
                "            margin: 30px auto;\n"
                "            background: white;\n"
                "            border-radius: 12px;\n"
                "            box-shadow: 0 4px 20px rgba(0,0,0,0.08);\n"
                "            padding: 30px 60px !important;\n"
                "            width: 100%;\n"
                "            box-sizing: border-box;\n"
                "        }}\n"
                "        .report-header {{\n"
                "            text-align: center;\n"
                "            margin-bottom: 40px;\n"
                "            padding-bottom: 20px;\n"
                "            border-bottom: 2px solid #0d6efd;\n"
                "        }}\n"
                "        .report-header h1 {{\n"
                "             color: #0d6efd;\n"
                "             font-weight: 700;\n"
                "             margin-bottom: 10px;\n"
                "             font-size: 40px;\n"
                "         }}\n"
                "        .report-header h1 {{\n"
                "            color: #0d6efd;\n"
                "            font-weight: 700;\n"
                "            margin-bottom: 10px;\n"
                "        }}\n"
                "        .section {{\n"
                "            margin-bottom: 40px;\n"
                "        }}\n"
                "        .section-title {{\n"
                "            color: #212529;\n"
                "            font-weight: 600;\n"
                "            border-left: 4px solid #0d6efd;\n"
                "            padding-left: 15px;\n"
                "            margin-bottom: 20px;\n"
                "        }}\n"
                "        .chart-container {{\n"
                "            height: 400px;\n"
                "            margin: 30px auto;\n"
                "            max-width: 800px;\n"
                "        }}\n"
                "        .card {{\n"
                "            border: none;\n"
                "            box-shadow: 0 2px 15px rgba(0,0,0,0.05);\n"
                "            margin-bottom: 20px;\n"
                "        }}\n"
                "        .card-header {{\n"
                "            background-color: #0d6efd !important;\n"
                "            color: white  !important;\n"
                "            font-weight: 600;\n"
                "        }}\n"
                "        .list-group-item {{\n"
                "            border: none;\n"
                "            border-bottom: 1px solid #e9ecef;\n"
                "        }}\n"
                "        .list-group-item:last-child {{\n"
                "            border-bottom: none;\n"
                "        }}\n"
                "        .list-group-item i.fa {{\n"
                "            margin-right: 0.5rem;\n"
                "            width: 1.2em;\n"
                "        }}\n"
                "        .footer {{\n"
                "            text-align: center;\n"
                "            margin-top: 50px;\n"
                "            padding-top: 20px;\n"
                "            border-top: 1px solid #e9ecef;\n"
                "            color: #6c757d;\n"
                "        }}\n"
                "        .solution-table {{\n"
                "            margin: 30px 0;\n"
                "        }}\n"
                "        .solution-table th {{\n"
                "            background-color: #165DFF;\n"
                "            color: white;\n"
                "        }}\n"
                "        table {{\n"
                "            width: 100%;\n"
                "            border-collapse: collapse;\n"
                "            margin-top: 5px;\n"
                "            border: 1px solid #e0e0e0;\n"
                "            border-right: 1px solid #e0e0e0;\n"
                "        }}\n"
                "        th, td {{\n"
                "            padding: 12px;\n"
                "            text-align: left;\n"
                "            border-bottom: 1px solid #e0e0e0;\n"
                "        }}\n"
                "        th:last-child, td:last-child {{\n"
                "            border-right: none;\n"
                "        }}\n"
                "        tr {{\n"
                "            border-bottom: 1px solid #e0e0e0;\n"
                "        }}\n"
                "        th {{\n"
                "            background: #165DFF;\n"
                "            color: white;\n"
                "            border-bottom: 2px solid #e0e0e0;\n"
                "        }}\n"
                "        td {{\n"
                "            color: #5d5d5d;\n"
                "        }}\n"
                "        tbody tr:hover {{\n"
                "            background-color: #f0f7ff;\n"
                "        }}\n"
                "        tbody tr:last-child td {{\n"
                "            border-bottom: none;\n"
                "        }}\n"
                "        .list-group-item i.fa-check {{\n"
                "            margin-right: 1rem;\n"
                "        }}\n"
                "        .tip-card {{\n"
                "            background-color: #fff3cd;\n"
                "            border-left: 4px solid #ffc107;\n"
                "            padding: 15px;\n"
                "            margin: 20px 0;\n"
                "        }}\n"
                "        .implementation-card {{\n"
                "            border-left: 4px solid #28a745;\n"
                "            background-color: #f0fff4;\n"
                "            padding: 20px;\n"
                "            margin: 15px 0;\n"
                "        }}\n"
                "        .shareholder-analysis {{\n"
                "            border: 1px solid #e9ecef;\n"
                "            border-radius: 8px;\n"
                "            overflow: hidden;\n"
                "            margin-top: 30px;\n"
                "        }}\n"
                "        .shareholder-analysis-header {{\n"
                "            background-color: #0d6efd;\n"
                "            color: white;\n"
                "            padding: 15px 20px;\n"
                "            font-weight: 600;\n"
                "            font-size: 18px;\n"
                "        }}\n"
                "        .shareholder-pros-cons {{\n"
                "            display: flex;\n"
                "            flex-wrap: wrap;\n"
                "        }}\n"
                "        .shareholder-pros, .shareholder-cons {{\n"
                "            flex: 1;\n"
                "            min-width: 300px;\n"
                "            padding: 20px;\n"
                "        }}\n"
                "        .shareholder-pros {{\n"
                "            border-right: 1px solid #e9ecef;\n"
                "        }}\n"
                "        .pros-title, .cons-title {{\n"
                "            color: #212529;\n"
                "            font-weight: 600;\n"
                "            margin-bottom: 15px;\n"
                "            padding-bottom: 8px;\n"
                "            border-bottom: 2px solid #28a745;\n"
                "        }}\n"
                "        .cons-title {{\n"
                "            border-bottom-color: #dc3545;\n"
                "        }}\n"
                "        .analysis-item {{\n"
                "            margin-bottom: 15px;\n"
                "        }}\n"
                "        .analysis-item strong {{\n"
                "            display: block;\n"
                "            margin-bottom: 5px;\n"
                "            color: #0d6efd;\n"
                "        }}\n"
                "        .analysis-item p {{\n"
                "            margin: 0;\n"
                "            color: #5d5d5d;\n"
                "            line-height: 1.6;\n"
                "        }}\n"
                "        .gp-lp-container {{\n"
                "            border-radius: 10px;\n"
                "            overflow: hidden;\n"
                "            box-shadow: 0 6px 24px rgba(0,0,0,0.08);\n"
                "            margin-top: 20px;\n"
                "        }}\n"
                "        .gp-lp-header {{\n"
                "            background: linear-gradient(135deg, #2c3e50 0%, #34495e 100%);\n"
                "            color: white;\n"
                "            padding: 20px 30px;\n"
                "            font-size: 20px;\n"
                "            font-weight: 600;\n"
                "            position: relative;\n"
                "        }}\n"
                "        .gp-lp-header::after {{\n"
                "            content: "";\n"
                "            position: absolute;\n"
                "            bottom: 0;\n"
                "            left: 0;\n"
                "            width: 80px;\n"
                "            height: 4px;\n"
                "            background: #3498db;\n"
                "        }}\n"
                "        .gp-lp-content {{\n"
                "            display: flex;\n"
                "            flex-wrap: wrap;\n"
                "        }}\n"
                "        .gp-card, .lp-card {{\n"
                "            flex: 1;\n"
                "            min-width: 320px;\n"
                "            padding: 30px;\n"
                "            position: relative;\n"
                "        }}\n"
                "        .gp-card {{\n"
                "            background-color: #f9fafc;\n"
                "            border-right: 1px dashed #e1e5eb;\n"
                "        }}\n"
                "        .lp-card {{\n"
                "            background-color: #f0f4f8;\n"
                "        }}\n"
                "        .role-badge {{\n"
                "            display: inline-block;\n"
                "            padding: 6px 12px;\n"
                "            border-radius: 30px;\n"
                "            font-size: 14px;\n"
                "            font-weight: 600;\n"
                "            margin-bottom: 15px;\n"
                "        }}\n"
                "        .gp-badge {{\n"
                "            background-color: #3498db;\n"
                "            color: white;\n"
                "        }}\n"
                "        .lp-badge {{\n"
                "            background-color: #2ecc71;\n"
                "            color: white;\n"
                "        }}\n"
                "        .feature-item {{\n"
                "            margin-bottom: 25px;\n"
                "            padding-left: 15px;\n"
                "            border-left: 3px solid transparent;\n"
                "        }}\n"
                "        .gp-card .feature-item {{\n"
                "            border-left-color: #3498db;\n"
                "        }}\n"
                "        .lp-card .feature-item {{\n"
                "            border-left-color: #2ecc71;\n"
                "        }}\n"
                "        .feature-title {{\n"
                "            font-weight: 600;\n"
                "            margin-bottom: 8px;\n"
                "            color: #2c3e50;\n"
                "            font-size: 16px;\n"
                "        }}\n"
                "        .feature-desc {{\n"
                "            color: #5d6970;\n"
                "            line-height: 1.7;\n"
                "        }}\n"
                "        .risk-highlight {{\n"
                "            color: #e74c3c;\n"
                "            font-weight: 500;\n"
                "        }}\n"
                "        .synergy-box {{\n"
                "            background-color: #fff7eb;\n"
                "            border-radius: 8px;\n"
                "            padding: 25px;\n"
                "            margin-top: 20px;\n"
                "            border-top: 4px solid #f39c12;\n"
                "        }}\n"
                "        .synergy-title {{\n"
                "            color: #d35400;\n"
                "            font-weight: 600;\n"
                "            margin-bottom: 12px;\n"
                "            display: flex;\n"
                "            align-items: center;\n"
                "        }}\n"
                "        .synergy-title i {{\n"
                "            margin-right: 10px;\n"
                "        }}\n"
                "    </style>\n"
                "    <script>\n"
                "        tailwind.config = {{\n"
                "            theme: {{\n"
                "                extend: {{\n"
                "                    colors: {{\n"
                "                        primary: '#165DFF',\n"
                "                        secondary: '#6366F1',\n"
                "                        success: '#36D399',\n"
                "                        warning: '#FBBD23',\n"
                "                        danger: '#F87272',\n"
                "                        debt: '#F87272',\n"
                "                        neutral: '#3D4451',\n"
                "                        accent: '#3b82f6',\n"
                "                        lyellow: '#fefef2',\n"
                "                        main: '#0f52ba',\n"
                "                        dark: '#1e293b',\n"
                "                        light: '#eff8ff',\n"
                "                        normal: '#64748b',\n"
                "                        'base-100': '#FFFFFF',\n"
                "                        'base-200': '#F2F2F2',\n"
                "                        'base-300': '#E5E6E6',\n"
                "                    }},\n"
                "                    fontFamily: {{\n"
                "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                "                    }},\n"
                "                }}\n"
                "            }}\n"
                "        }}\n"
                "    </script>\n"
                "    <link href=\"https://cdn.jsdelivr.net/npm/bootstrap@5.3.0/dist/css/bootstrap.min.css\" rel=\"stylesheet\">\n"
                "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n";
    return strReturn;
}

QString CWTJ_Base::GetZXHtml()
{
    QStringList strList;
    strList.append("    <style>\n"
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', sans-serif;}}\n"
                   "        body {{background: #f5f7fa; line-height: 1.6;}}\n"
                   "        .container {{max-width: 1440px; margin: 0 auto; padding: 2rem;}}\n"
                   "        .header {{text-align: center; background: #ffffff; padding: 2.5rem; border-radius: 1.25rem; margin-bottom: 2rem; box-shadow: 0 4px 12px rgba(0,0,0,0.06); "
                   "transition: transform 0.3s ease;}}\n"
                   "        .header:hover {{transform: translateY(-8px);}}\n"
                   "        .logo {{font-size: 2.25rem; color: #2563eb; font-weight: 600; margin-bottom: 0.75rem; letter-spacing: -0.5px;}}\n"
                   "        .report-title {{font-size: 1.5rem; color: #1d2939; font-weight: 500;}}\n"
                   "        .section {{display:flex; flex-direction:column; background:#ffffff; padding:2.5rem; border-radius:1rem; margin-bottom:1rem; "
                   "box-shadow:0 2px 8px rgba(0,0,0,0.04); gap:0.3rem; transition:transform 0.3s ease;}}\n"
                   "        .section:hover {{transform: translateY(-8px);}}\n"
                   "        .chart-container {{height: 400px; margin: 15px auto; width: 100%; max-width: 1200px; border-radius: 0.75rem; overflow: hidden; "
                   "box-shadow: 0 6px 18px rgba(37,99,235,0.12); transition: transform 0.3s ease;}}\n"
                   "        .chart-container:hover {{transform: translateY(-8px);}}\n"
                   "        table {{ width: 100%; border-collapse: collapse; margin-top: 5px; }}\n"
                   "        th, td {{ padding: 12px; text-align: left; border-bottom: 1px solid #e0e0e0; }}\n"
                   "        th {{ background: #f8f9fa; color: #333; }}\n"
                   "        td {{color: #5d5d5d;}}\n"
                   //"        thead th {{padding-top: 0;}}\n"
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #f8f0fc; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .sub-title {{font-size: 1.125rem; margin-bottom: 0.5rem; color: #6b7280; font-weight: 400;}}\n" // 2级标题
                   "        .highlight {{color: #1E5FBB; font-weight: 500; font-size: 1.0rem;}}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; "
                   "box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   // 下面开始是税务风险部分的样式
                   "        .risk-safe {{background-color: #edffed; border-left: 4px solid #6bcc69; border-radius: 8px; padding: 1.0rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #fffbe6; border-left: 4px solid #ffbc52; border-radius: 8px; padding: 1.0rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #fdebea; border-left: 4px solid #e53c2f; border-radius: 8px; padding: 1.0rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   /* 会计分录样式补充 */
                   "        .account-entry {{background-color: #fefef2; border-radius: 0.375rem; padding: 1rem; color: #1F2937; font-size: 0.875rem; font-family: 'Courier New', monospace; margin: 15px 0;}}\n"
                           /* 列表样式补充 */
                   "        .content-list {{margin: 15px 0 20px 30px;}}\n"
                   "        .content-list li {{font-size: 16px; margin-bottom: 12px; color: #4b5563; position: relative; padding-left: 10px;}}\n"
                   "        .content-list li::before {{content: \"•\"; color: #2563eb; font-weight: bold; position: absolute; left: -15px;}}\n"
                   "        .step-list {{margin: 15px 0 20px 30px; list-style-type: decimal;}}\n"
                   "        .step-list li {{font-size: 16px; margin-bottom: 15px; color: #4b5563;}}\n"
                           /* 标题样式补充 */
                   "        .chapter-title {{font-size: 22px; color: #2563eb; font-weight: 600; margin-bottom: 15px; padding-bottom: 12px; border-bottom: 2px solid #e6edf7;}}\n"
                   "        .section-title {{font-size: 19px; color: #1e3a8a; font-weight: 600; margin: 15px 0 20px;}}\n"
                   "        .sub-section-title {{font-size: 17px; color: #1e3a8a; font-weight: 600; margin: 10px 0 15px;}}\n"
                   /* 负余额说明样式 */
                   "        .negative-balance-note {{background-color: #f0f9ff; border-radius: 8px; padding: 1.2rem; margin: 20px 0;}}\n"
                   "        .negative-balance-note h3 {{color: #1e40af; font-size: 1.1rem; margin-bottom: 0.5rem;}}\n"
                   "        .negative-balance-note p {{color: #334155; font-size: 0.95rem;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        debt: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        accent: '#3b82f6',\n"
                   "                        lyellow: '#fefef2',\n"
                   "                        main: '#0f52ba',\n"
                   "                        dark: '#1e293b',\n"
                   "                        light: '#eff8ff',\n"
                   "                        normal: '#64748b',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #E5E6EB; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.3));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.3));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.3));}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.5;}}\n"
                   "            .card-shadow {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(0, 0, 0, 0.05);}}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .progress-ring-circle {{transition: stroke-dashoffset 0.5s ease; transform: rotate(-90deg); transform-origin: 50% 50%;}}\n"
                   "            .chart-container {{position: relative;}}\n"
                   "            .chart-loading {{position: absolute; top: 0; left: 0; width: 100%; height: 100%; display: flex; align-items: center; justify-content: center;\n"
                   "                background-color: rgba(255, 255, 255, 0.8); z-index: 10; opacity: 0; transition: opacity 0.3s ease;}}\n"
                   "            .chart-loading.active {{opacity: 1;}}\n"
                   "            .spinner {{width: 30px; height: 30px; border: 3px solid rgba(59, 130, 246, 0.3); border-radius: 50%;\n"
                   "                border-top-color: #3B82F6; animation: spin 1s linear infinite;}}\n"
                   "            .code-block {{background-color: #fefef2; border-radius: 0.375rem; padding: 1rem; color: #1F2937; font-size: 0.875rem;}}\n"
                   "            .step-number {{display: flex; align-items: center; justify-content: center; width: 2rem; height: 2rem; border-radius: 50%; background-color: #2563EB;\n"
                   "                color: white; font-weight: bold; margin-right: 1rem;}}\n"
                   "            .step-icon {{display: flex; align-items: center; justify-content: center; width: 2rem; height: 2rem; border-radius: 50%; background-color: #2563EB;\n"
                   "                color: white; font-weight: bold; margin-right: 1rem;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            .badge {{background-color: #E8F0FE; color: #0F62FE; padding: 0.3rem 0.8rem; border-radius: 999px; font-size: 0.85rem; font-weight: 500;}}\n"
                   "            @keyframes spin {{to {{transform: rotate(360deg);}}}}\n"
                   "        }}\n"
                   "    </style>"); // 分块的模式
    /*strList.append("    <style>\n" // 没有块边框的平铺模式，扁平简约风格
                   "        body {{font-family: '微软雅黑', sans-serif; margin: 0; padding: 0; display: flex; flex-direction: column; align-items: center; min-height: 100vh; background-color: #f5f5f5;}}\n"
                   "        .container {{max-width: 1200px; width: 100%; margin: 20px auto; padding: 20px;background-color: white; border-radius: 6px; box-shadow: 0 0 10px rgba(0,0,0,0.1);}}\n"
                   "        .header {{ text-align: center; margin-bottom: 30px; }}\n"
                   "        .logo {{font-size: 36px; color: #1a73e8; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #333;}}\n"
                   "        .section {{ margin-bottom: 40px; width: 100%;}}\n"
                   "        .subheader {{ color: #2c3e50; border-bottom: 2px solid #3498db; padding-bottom: 10px; margin-bottom: 20px; }}\n"
                   //"        .chart-container {{ display: flex; justify-content: space-between; margin: 20px 0; }}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .chart {{ flex: 1; max-width: 48%; background: #fff; padding: 15px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }}\n"
                   "        table {{ width: 100%; border-collapse: collapse; margin-top: 5px; }}\n"
                   "        th, td {{ padding: 12px; text-align: left; border-bottom: 1px solid #e0e0e0; }}\n"
                   "        th {{ background: #f8f9fa; color: #333; }}\n"
                   "        td {{color: #5d5d5d;}}\n"
                   "        thead th {{padding-top: 0;}}\n"
                   "        .overflow-x-auto {{padding-top: 1px;}}\n"
                   "        .data-metric {{display: flex; max-width: 900px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n"
                   "        .data-card {{text-align: center; padding: 15px; background: #fcf9f1; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n"
//                   "        .key-data {{ display: flex; justify-content: space-around; margin: 30px 0; }}\n"
//                   "        .data-card {{ text-align: center; padding: 18px; background: #007BFF; border-radius: 8px; }}\n"
                   "        .highlight {{ color: #27ae60; font-weight: bold; }}\n"
                   "        .warning {{ color: #e74c3c; font-weight: bold; }}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n"
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "        .risk-safe {{background-color: #edffed; border-left: 4px solid #6bcc69; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #fffbe6; border-left: 4px solid #ffbc52; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #fdebea; border-left: 4px solid #e53c2f; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        accent: '#3b82f6',\n"
                   "                        lyellow: '#fefef2',\n"
                   "                        main: '#0f52ba',\n"
                   "                        dark: '#1e293b',\n"
                   "                        light: '#eff8ff',\n"
                   "                        normal: '#64748b',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #E5E6EB; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.3));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.3));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.3));}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.5;}}\n"
                   "            .hover-animate-title::after {{content:'';position:absolute;top:0;left:0;width:100%;height:100%;"
                   "z-index:-2;opacity:0.1;}}\n"
                   "            .hover-animate-title:hover {{color: white;}}\n"
                   "            .card-shadow {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(0, 0, 0, 0.05);}}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .progress-ring-circle {{transition: stroke-dashoffset 0.5s ease; transform: rotate(-90deg); transform-origin: 50% 50%;}}\n"
                   "            .chart-container {{position: relative;}}\n"
                   "            .chart-loading {{position: absolute; top: 0; left: 0; width: 100%; height: 100%; display: flex; align-items: center; justify-content: center;\n"
                   "                background-color: rgba(255, 255, 255, 0.8); z-index: 10; opacity: 0; transition: opacity 0.3s ease;}}\n"
                   "            .chart-loading.active {{opacity: 1;}}\n"
                   "            .spinner {{width: 30px; height: 30px; border: 3px solid rgba(59, 130, 246, 0.3); border-radius: 50%;\n"
                   "                border-top-color: #3B82F6; animation: spin 1s linear infinite;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            @keyframes spin {{to {{transform: rotate(360deg);}}}}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .section-header {{border-bottom: 3px solid #e2e8f0;}}\n"
                   "            .code-block {{background-color: #fefef2; border-radius: 0.375rem; padding: 1rem; color: #1F2937; font-size: 0.875rem;}}\n"
                   "            .step-number {{display: flex; align-items: center; justify-content: center; width: 2rem; height: 2rem; border-radius: 50%; background-color: #2563EB;\n"
                   "                color: white; font-weight: bold; margin-right: 1rem;}}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 没有块边框的平铺模式*/

    return strList.at(GetRandomInt(strList.size()-1));
}

QString CWTJ_Base::GetHoleSWHtml(ENUM_Report_Theme etheme)
{
    QStringList strList;

    strList.append("    <style>\n"
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', sans-serif;}}\n"
                   "        body {{background: #f5f7fa; line-height: 1.6;}}\n"
                   "        .container {{max-width: 1440px; margin: 0 auto; padding: 2rem;}}\n"
                   "        .header {{text-align: center; background: #ffffff; padding: 2.5rem; border-radius: 1.25rem; margin-bottom: 2rem; box-shadow: 0 4px 12px rgba(0,0,0,0.06); "
                   "transition: transform 0.3s ease;}}\n"
                   "        .header:hover {{transform: translateY(-8px);}}\n"
                   "        .logo {{font-size: 2.25rem; color: #2563eb; font-weight: 600; margin-bottom: 0.75rem; letter-spacing: -0.5px;}}\n"
                   "        .report-title {{font-size: 1.5rem; color: #1d2939; font-weight: 500;}}\n"
                   "        .section {{display:flex; flex-direction:column; background:#ffffff; padding:2.5rem; border-radius:1rem; margin-bottom:1rem; "
                   "box-shadow:0 2px 8px rgba(0,0,0,0.04); gap:0.3rem; transition:transform 0.3s ease;}}\n"
                   "        .section:hover {{transform: translateY(-8px);}}\n"
                   "        .chart-container {{height: 400px; margin: 15px auto; width: 100%; max-width: 1200px; border-radius: 0.75rem; overflow: hidden; "
                   "box-shadow: 0 6px 18px rgba(37,99,235,0.12); transition: transform 0.3s ease;}}\n"
                   "        .chart-container:hover {{transform: translateY(-8px);}}\n"
                   //"        .overflow-x-auto.rounded-lg.border.border-gray-200 {{max-width: 1100px; width: 100%; margin: 0 auto; overflow-x: hidden;}}\n"
                   //"        table.min-w-full.divide-y.divide-gray-200 {{width: 100%; min-width: auto;}}\n"
                   "        .table-container {{overflow-x: auto; margin-bottom: 1.5rem; border-radius: 0.75rem; background: #fff;}}\n"
                   "        table {{width: 100%; border-collapse: collapse; min-width: 600px;}}\n"
                   "        th, td {{padding: 1rem; text-align: left; border-bottom: 1px solid #e5e7eb;}}\n"
                   "        td {{color: #5d5d5d;}}\n"
                   "        th {{background: #f3f4f6; color: #2563eb; font-weight: 500; position: sticky; top: 0;}}\n"
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #f8f0fc; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .sub-title {{font-size: 1.125rem; margin-bottom: 0.5rem; color: #6b7280; font-weight: 400;}}\n" // 2级标题
                   "        .highlight {{color: #dc2626; font-weight: 500; font-size: 1.25rem;}}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; "
                   "box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   // 下面开始是税务风险部分的样式
                   "        .risk-safe {{background-color: #edffed; border-left: 4px solid #6bcc69; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #fffbe6; border-left: 4px solid #ffbc52; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #fdebea; border-left: 4px solid #e53c2f; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#3B82F6',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        success: '#10B981',\n"
                   "                        warning: '#F59E0B',\n"
                   "                        danger: '#EF4444',\n"
                   "                        info: '#06B6D4',\n"
                   "                        dark: '#1F2937',\n"
                   "                        light: '#e2effb',\n"
                   "                        neutral: '#86909C',\n"
                   "                        normal: '#64748b',\n"
                   "                        tt1: '#316BF3',\n"
                   "                        tt2: '#2EA3BF',\n"
                   "                        tt3: '#95b20b',\n"
                   "                        tt4: '#EF4444',\n"
                   "                        tt5: '#800080',\n"
                   "                        tt6: '#ea50f0',\n"
                   "                        tt7: '#0C4C8A',\n"
                   "                        tt8: '#F59E0B',\n"
                   "                        tt9: '#0bc325',\n"
                   "                        tt10: '#4b2ff2',\n"
                   "                        tt11: '#8f40f2',\n"
                   "                        tt12: '#036d64',\n"
                   "                        tt13: '#9a5f0a',\n"
                   "                        tt14: '#a22200',\n"
                   "                        tt15: '#2196f3',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-bor1 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(0, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor2 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(1, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor3 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(2, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor4 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(3, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor5 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(4, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor6 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(5, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor7 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(6, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor8 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(7, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor9 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(8, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor10 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(9, etheme_lively, 0.3) + ";}}\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #E5E6EB; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.3));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.3));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.3));}}\n"
                   "            .card-header-1 {{background: linear-gradient(135deg, #3B82F6 0%, #60A5FA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-2 {{background: linear-gradient(135deg, #8B5CF6 0%, #A78BFA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-3 {{background: linear-gradient(135deg, #EC4899 0%, #F472B6 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-4 {{background: linear-gradient(135deg, #10B981 0%, #34D399 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-5 {{background: linear-gradient(135deg, #F59E0B 0%, #FBBF24 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-6 {{background: linear-gradient(135deg, #EF4444 0%, #F87171 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-7 {{background: linear-gradient(135deg, #06B6D4 0%, #22D3EE 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-8 {{background: linear-gradient(135deg, #84CC16 0%, #A3E635 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-9 {{background: linear-gradient(135deg, #D946EF 0%, #F0ABFC 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-10 {{background: linear-gradient(135deg, #6366F1 0%, #818CF8 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .stat-1::after {{ background-color: #316BF3; }}\n"
                   "            .stat-2::after {{ background-color: #2EA3BF; }}\n"
                   "            .stat-3::after {{ background-color: #95b20b; }}\n"
                   "            .stat-4::after {{ background-color: #EF4444; }}\n"
                   "            .stat-5::after {{ background-color: #800080; }}\n"
                   "            .stat-6::after {{ background-color: #ea50f0; }}\n"
                   "            .stat-7::after {{ background-color: #0C4C8A; }}\n"
                   "            .stat-8::after {{ background-color: #F59E0B; }}\n"
                   "            .stat-9::after {{ background-color: #0bc325; }}\n"
                   "            .stat-10::after {{ background-color: #4b2ff2; }}\n"
                   "            .stat-11::after {{ background-color: #8f40f2; }}\n"
                   "            .stat-12::after {{ background-color: #036d64; }}\n"
                   "            .stat-13::after {{ background-color: #9a5f0a; }}\n"
                   "            .stat-14::after {{ background-color: #a22200; }}\n"
                   "            .stat-15::after {{ background-color: #2196f3; }}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .divider-1::before {{ background-color: #316BF3; }}\n"
                   "            .divider-2::before {{ background-color: #2EA3BF; }}\n"
                   "            .divider-3::before {{ background-color: #95b20b; }}\n"
                   "            .divider-4::before {{ background-color: #EF4444; }}\n"
                   "            .divider-5::before {{ background-color: #800080; }}\n"
                   "            .divider-6::before {{ background-color: #ea50f0; }}\n"
                   "            .divider-7::before {{ background-color: #0C4C8A; }}\n"
                   "            .divider-8::before {{ background-color: #F59E0B; }}\n"
                   "            .divider-9::before {{ background-color: #0bc325; }}\n"
                   "            .divider-10::before {{ background-color: #4b2ff2; }}\n"
                   "            .divider-11::before {{ background-color: #8f40f2; }}\n"
                   "            .divider-12::before {{ background-color: #036d64; }}\n"
                   "            .divider-13::before {{ background-color: #9a5f0a; }}\n"
                   "            .divider-14::before {{ background-color: #a22200; }}\n"
                   "            .divider-15::before {{ background-color: #2196f3; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.5;}}\n"
                   "            .hover-animate-title.wl1::before {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::before {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::before {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::before {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::before {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::before {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::before {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::before {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::before {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::before {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::before {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::before {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::before {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::before {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::before {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title::after {{content:'';position:absolute;top:0;left:0;width:100%;height:100%;"
                   "z-index:-2;opacity:0.1;}}\n"
                   "            .hover-animate-title.wl1::after {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::after {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::after {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::after {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::after {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::after {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::after {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::after {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::after {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::after {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::after {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::after {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::after {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::after {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::after {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title.wl1:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl2:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl3:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl4:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl5:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl6:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl7:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl8:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl9:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl10:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl11:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl12:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl13:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl14:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl15:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title:hover {{color: white;}}\n"
                   //"            .card-shadow {{box-shadow: 0 10px 25px -5px rgba(0, 0, 0, 0.05), 0 8px 10px -6px rgba(0, 0, 0, 0.02);}}\n"
                   "            .card-shadow {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(0, 0, 0, 0.05);}}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .progress-ring-circle {{transition: stroke-dashoffset 0.5s ease; transform: rotate(-90deg); transform-origin: 50% 50%;}}\n"
                   "            .chart-container {{position: relative;}}\n"
                   "            .chart-loading {{position: absolute; top: 0; left: 0; width: 100%; height: 100%; display: flex; align-items: center; justify-content: center;\n"
                   "                background-color: rgba(255, 255, 255, 0.8); z-index: 10; opacity: 0; transition: opacity 0.3s ease;}}\n"
                   "            .chart-loading.active {{opacity: 1;}}\n"
                   "            .spinner {{width: 30px; height: 30px; border: 3px solid rgba(59, 130, 246, 0.3); border-radius: 50%;\n"
                   "                border-top-color: #3B82F6; animation: spin 1s linear infinite;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            @keyframes spin {{to {{transform: rotate(360deg);}}}}\n"
                   "        }}\n"
                   "    </style>"); // 分块的模式
    strList.append("    <style>\n" // 最上面部分为蓝色
                   "        * {{font-family: 'Segoe UI', sans-serif; margin: 0; padding: 0; box-sizing: border-box;}}\n"
                   "        body {{background: #f5f7fa; padding: 20px;}}\n"
                   "        .container {{max-width: 1200px; margin: 0 auto; background: white; border-radius: 10px; box-shadow: 0 4px 12px rgba(0,0,0,0.05);}}\n"
                   "        .header {{text-align: center; padding: 30px; background: #007bff; color: white; border-radius: 10px 10px 0 0;}}\n"
                   "        .logo {{font-size: 36px; color: #fff; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #f0f0f0;}}\n"
                   "        .section {{padding: 30px; border-bottom: 2px solid #a5998c;}}\n"
                   "        .section:last-child {{border-bottom: none;}}\n"
                   "        .title {{color: #007bff; font-size: 1.8em; margin-bottom: 20px;}}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .table-container {{overflow-x: auto; min-height: fit-content; margin-bottom: 20px;}}\n"
                   "        table {{width: 100%; border-collapse: collapse;}}\n"
                   "        th, td {{padding: 15px; text-align: left; border-bottom: 1px solid #e0e0e0;}}\n"
                   "        th {{background: #f8f9fa; color: #1a73e8; font-weight: 500;}}\n"
                   "        td {{color: #5d5d5d;}}\n"
                   "        .data-metric {{display: flex; max-width: 900px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 不能取消，有种情况下的利润部分的指标用了这个
                   "        .data-card {{text-align: center; padding: 15px; background: #e9f1fa; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n"
                   "        .highlight {{ color: #dc3545; }}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n"
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "        .risk-safe {{background-color: #edffed; border-left: 4px solid #6bcc69; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #fffbe6; border-left: 4px solid #ffbc52; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #fdebea; border-left: 4px solid #e53c2f; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#86909C',\n"
                   "                        dark: '#1F2937',\n"
                   "                        light: '#e2effb',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                        normal: '#64748b',\n"
                   "                        tt1: '#316BF3',\n"
                   "                        tt2: '#2EA3BF',\n"
                   "                        tt3: '#95b20b',\n"
                   "                        tt4: '#EF4444',\n"
                   "                        tt5: '#800080',\n"
                   "                        tt6: '#ea50f0',\n"
                   "                        tt7: '#0C4C8A',\n"
                   "                        tt8: '#F59E0B',\n"
                   "                        tt9: '#0bc325',\n"
                   "                        tt10: '#4b2ff2',\n"
                   "                        tt11: '#8f40f2',\n"
                   "                        tt12: '#036d64',\n"
                   "                        tt13: '#9a5f0a',\n"
                   "                        tt14: '#a22200',\n"
                   "                        tt15: '#2196f3',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-bor1 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(0, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor2 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(1, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor3 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(2, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor4 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(3, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor5 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(4, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor6 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(5, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor7 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(6, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor8 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(7, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor9 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(8, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor10 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(9, etheme_lively, 0.3) + ";}}\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #E5E6EB; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.3));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.3));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.3));}}\n"
                   "            .card-header-1 {{background: linear-gradient(135deg, #3B82F6 0%, #60A5FA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-2 {{background: linear-gradient(135deg, #8B5CF6 0%, #A78BFA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-3 {{background: linear-gradient(135deg, #EC4899 0%, #F472B6 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-4 {{background: linear-gradient(135deg, #10B981 0%, #34D399 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-5 {{background: linear-gradient(135deg, #F59E0B 0%, #FBBF24 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-6 {{background: linear-gradient(135deg, #EF4444 0%, #F87171 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-7 {{background: linear-gradient(135deg, #06B6D4 0%, #22D3EE 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-8 {{background: linear-gradient(135deg, #84CC16 0%, #A3E635 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-9 {{background: linear-gradient(135deg, #D946EF 0%, #F0ABFC 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-10 {{background: linear-gradient(135deg, #6366F1 0%, #818CF8 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .stat-1::after {{ background-color: #316BF3; }}\n"
                   "            .stat-2::after {{ background-color: #2EA3BF; }}\n"
                   "            .stat-3::after {{ background-color: #95b20b; }}\n"
                   "            .stat-4::after {{ background-color: #EF4444; }}\n"
                   "            .stat-5::after {{ background-color: #800080; }}\n"
                   "            .stat-6::after {{ background-color: #ea50f0; }}\n"
                   "            .stat-7::after {{ background-color: #0C4C8A; }}\n"
                   "            .stat-8::after {{ background-color: #F59E0B; }}\n"
                   "            .stat-9::after {{ background-color: #0bc325; }}\n"
                   "            .stat-10::after {{ background-color: #4b2ff2; }}\n"
                   "            .stat-11::after {{ background-color: #8f40f2; }}\n"
                   "            .stat-12::after {{ background-color: #036d64; }}\n"
                   "            .stat-13::after {{ background-color: #9a5f0a; }}\n"
                   "            .stat-14::after {{ background-color: #a22200; }}\n"
                   "            .stat-15::after {{ background-color: #2196f3; }}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .divider-1::before {{ background-color: #316BF3; }}\n"
                   "            .divider-2::before {{ background-color: #2EA3BF; }}\n"
                   "            .divider-3::before {{ background-color: #95b20b; }}\n"
                   "            .divider-4::before {{ background-color: #EF4444; }}\n"
                   "            .divider-5::before {{ background-color: #800080; }}\n"
                   "            .divider-6::before {{ background-color: #ea50f0; }}\n"
                   "            .divider-7::before {{ background-color: #0C4C8A; }}\n"
                   "            .divider-8::before {{ background-color: #F59E0B; }}\n"
                   "            .divider-9::before {{ background-color: #0bc325; }}\n"
                   "            .divider-10::before {{ background-color: #4b2ff2; }}\n"
                   "            .divider-11::before {{ background-color: #8f40f2; }}\n"
                   "            .divider-12::before {{ background-color: #036d64; }}\n"
                   "            .divider-13::before {{ background-color: #9a5f0a; }}\n"
                   "            .divider-14::before {{ background-color: #a22200; }}\n"
                   "            .divider-15::before {{ background-color: #2196f3; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.5;}}\n"
                   "            .hover-animate-title.wl1::before {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::before {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::before {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::before {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::before {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::before {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::before {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::before {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::before {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::before {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::before {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::before {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::before {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::before {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::before {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title::after {{content:'';position:absolute;top:0;left:0;width:100%;height:100%;"
                   "z-index:-2;opacity:0.1;}}\n"
                   "            .hover-animate-title.wl1::after {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::after {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::after {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::after {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::after {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::after {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::after {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::after {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::after {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::after {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::after {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::after {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::after {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::after {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::after {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title.wl1:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl2:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl3:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl4:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl5:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl6:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl7:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl8:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl9:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl10:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl11:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl12:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl13:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl14:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl15:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title:hover {{color: white;}}\n"
                   //"            .card-shadow {{box-shadow: 0 10px 25px -5px rgba(0, 0, 0, 0.05), 0 8px 10px -6px rgba(0, 0, 0, 0.02);}}\n"
                   "            .card-shadow {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(0, 0, 0, 0.05);}}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .progress-ring-circle {{transition: stroke-dashoffset 0.5s ease; transform: rotate(-90deg); transform-origin: 50% 50%;}}\n"
                   "            .chart-container {{position: relative;}}\n"
                   "            .chart-loading {{position: absolute; top: 0; left: 0; width: 100%; height: 100%; display: flex; align-items: center; justify-content: center;\n"
                   "                background-color: rgba(255, 255, 255, 0.8); z-index: 10; opacity: 0; transition: opacity 0.3s ease;}}\n"
                   "            .chart-loading.active {{opacity: 1;}}\n"
                   "            .spinner {{width: 30px; height: 30px; border: 3px solid rgba(59, 130, 246, 0.3); border-radius: 50%;\n"
                   "                border-top-color: #3B82F6; animation: spin 1s linear infinite;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            @keyframes spin {{to {{transform: rotate(360deg);}}}}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 最上面标题部分为蓝色
    strList.append("    <style>\n" // 没有块边框的平铺模式，扁平简约风格
                   "        body {{font-family: '微软雅黑', sans-serif; margin: 0; padding: 0; display: flex; flex-direction: column; align-items: center; min-height: 100vh; background-color: #f5f5f5;}}\n"
                   "        .container {{max-width: 1200px; width: 100%; margin: 20px auto; padding: 20px;background-color: white; border-radius: 6px; box-shadow: 0 0 10px rgba(0,0,0,0.1);}}\n"
                   "        .header {{ text-align: center; margin-bottom: 30px; }}\n"
                   "        .logo {{font-size: 36px; color: #1a73e8; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #333;}}\n"
                   "        .section {{ margin-bottom: 40px; width: 100%;}}\n"
                   "        .subheader {{ color: #2c3e50; border-bottom: 2px solid #3498db; padding-bottom: 10px; margin-bottom: 20px; }}\n"
                   //"        .chart-container {{ display: flex; justify-content: space-between; margin: 20px 0; }}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .chart {{ flex: 1; max-width: 48%; background: #fff; padding: 15px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }}\n"
                   "        table {{ width: 100%; border-collapse: collapse; margin-top: 5px; }}\n"
                   "        th, td {{ padding: 12px; text-align: left; border-bottom: 1px solid #e0e0e0; }}\n"
                   "        th {{ background: #f8f9fa; color: #333; }}\n"
                   "        td {{color: #5d5d5d;}}\n"
                   "        thead th {{padding-top: 0;}}\n"
                   "        .overflow-x-auto {{padding-top: 1px;}}\n"
                   "        .data-metric {{display: flex; max-width: 900px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n"
                   "        .data-card {{text-align: center; padding: 15px; background: #fcf9f1; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n"
//                   "        .key-data {{ display: flex; justify-content: space-around; margin: 30px 0; }}\n"
//                   "        .data-card {{ text-align: center; padding: 18px; background: #007BFF; border-radius: 8px; }}\n"
                   "        .highlight {{ color: #27ae60; font-weight: bold; }}\n"
                   "        .warning {{ color: #e74c3c; font-weight: bold; }}\n"
                   "        .blue-rounded-box {{background-color: #e7f5ff; border-radius: 0.5rem; padding: 1rem;}}\n"
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #e5e7eb;}}\n"
                   "        .risk-safe {{background-color: #edffed; border-left: 4px solid #6bcc69; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #fffbe6; border-left: 4px solid #ffbc52; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #fdebea; border-left: 4px solid #e53c2f; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#3D4451',\n"
                   "                        dark: '#1F2937',\n"
                   "                        light: '#e2effb',\n"
                   "                        normal: '#64748b',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                        tt1: '#316BF3',\n"
                   "                        tt2: '#2EA3BF',\n"
                   "                        tt3: '#95b20b',\n"
                   "                        tt4: '#EF4444',\n"
                   "                        tt5: '#800080',\n"
                   "                        tt6: '#ea50f0',\n"
                   "                        tt7: '#0C4C8A',\n"
                   "                        tt8: '#F59E0B',\n"
                   "                        tt9: '#0bc325',\n"
                   "                        tt10: '#4b2ff2',\n"
                   "                        tt11: '#8f40f2',\n"
                   "                        tt12: '#036d64',\n"
                   "                        tt13: '#9a5f0a',\n"
                   "                        tt14: '#a22200',\n"
                   "                        tt15: '#2196f3',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-bor1 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(0, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor2 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(1, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor3 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(2, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor4 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(3, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor5 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(4, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor6 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(5, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor7 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(6, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor8 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(7, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor9 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(8, etheme_lively, 0.3) + ";}}\n"
                   "            .card-bor10 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(9, etheme_lively, 0.3) + ";}}\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #E5E6EB; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.3));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.3));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.3));}}\n"
                   "            .card-header-1 {{background: linear-gradient(135deg, #3B82F6 0%, #60A5FA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-2 {{background: linear-gradient(135deg, #8B5CF6 0%, #A78BFA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-3 {{background: linear-gradient(135deg, #EC4899 0%, #F472B6 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-4 {{background: linear-gradient(135deg, #10B981 0%, #34D399 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-5 {{background: linear-gradient(135deg, #F59E0B 0%, #FBBF24 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-6 {{background: linear-gradient(135deg, #EF4444 0%, #F87171 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-7 {{background: linear-gradient(135deg, #06B6D4 0%, #22D3EE 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-8 {{background: linear-gradient(135deg, #84CC16 0%, #A3E635 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-9 {{background: linear-gradient(135deg, #D946EF 0%, #F0ABFC 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-10 {{background: linear-gradient(135deg, #6366F1 0%, #818CF8 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .stat-1::after {{ background-color: #316BF3; }}\n"
                   "            .stat-2::after {{ background-color: #2EA3BF; }}\n"
                   "            .stat-3::after {{ background-color: #95b20b; }}\n"
                   "            .stat-4::after {{ background-color: #EF4444; }}\n"
                   "            .stat-5::after {{ background-color: #800080; }}\n"
                   "            .stat-6::after {{ background-color: #ea50f0; }}\n"
                   "            .stat-7::after {{ background-color: #0C4C8A; }}\n"
                   "            .stat-8::after {{ background-color: #F59E0B; }}\n"
                   "            .stat-9::after {{ background-color: #0bc325; }}\n"
                   "            .stat-10::after {{ background-color: #4b2ff2; }}\n"
                   "            .stat-11::after {{ background-color: #8f40f2; }}\n"
                   "            .stat-12::after {{ background-color: #036d64; }}\n"
                   "            .stat-13::after {{ background-color: #9a5f0a; }}\n"
                   "            .stat-14::after {{ background-color: #a22200; }}\n"
                   "            .stat-15::after {{ background-color: #2196f3; }}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .divider-1::before {{ background-color: #316BF3; }}\n"
                   "            .divider-2::before {{ background-color: #2EA3BF; }}\n"
                   "            .divider-3::before {{ background-color: #95b20b; }}\n"
                   "            .divider-4::before {{ background-color: #EF4444; }}\n"
                   "            .divider-5::before {{ background-color: #800080; }}\n"
                   "            .divider-6::before {{ background-color: #ea50f0; }}\n"
                   "            .divider-7::before {{ background-color: #0C4C8A; }}\n"
                   "            .divider-8::before {{ background-color: #F59E0B; }}\n"
                   "            .divider-9::before {{ background-color: #0bc325; }}\n"
                   "            .divider-10::before {{ background-color: #4b2ff2; }}\n"
                   "            .divider-11::before {{ background-color: #8f40f2; }}\n"
                   "            .divider-12::before {{ background-color: #036d64; }}\n"
                   "            .divider-13::before {{ background-color: #9a5f0a; }}\n"
                   "            .divider-14::before {{ background-color: #a22200; }}\n"
                   "            .divider-15::before {{ background-color: #2196f3; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.5;}}\n"
                   "            .hover-animate-title.wl1::before {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::before {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::before {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::before {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::before {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::before {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::before {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::before {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::before {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::before {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::before {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::before {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::before {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::before {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::before {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title::after {{content:'';position:absolute;top:0;left:0;width:100%;height:100%;"
                   "z-index:-2;opacity:0.1;}}\n"
                   "            .hover-animate-title.wl1::after {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::after {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::after {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::after {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::after {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::after {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::after {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::after {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::after {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::after {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::after {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::after {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::after {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::after {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::after {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title.wl1:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl2:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl3:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl4:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl5:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl6:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl7:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl8:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl9:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl10:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl11:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl12:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl13:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl14:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl15:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title:hover {{color: white;}}\n"
                   "            .card-shadow {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(0, 0, 0, 0.05);}}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .progress-ring-circle {{transition: stroke-dashoffset 0.5s ease; transform: rotate(-90deg); transform-origin: 50% 50%;}}\n"
                   "            .chart-container {{position: relative;}}\n"
                   "            .chart-loading {{position: absolute; top: 0; left: 0; width: 100%; height: 100%; display: flex; align-items: center; justify-content: center;\n"
                   "                background-color: rgba(255, 255, 255, 0.8); z-index: 10; opacity: 0; transition: opacity 0.3s ease;}}\n"
                   "            .chart-loading.active {{opacity: 1;}}\n"
                   "            .spinner {{width: 30px; height: 30px; border: 3px solid rgba(59, 130, 246, 0.3); border-radius: 50%;\n"
                   "                border-top-color: #3B82F6; animation: spin 1s linear infinite;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            @keyframes spin {{to {{transform: rotate(360deg);}}}}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 没有块边框的平铺模式
    strList.append("    <style>\n" // 暗黑风格
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;}}\n"
                   "        body {{background: #121212;}}\n"
                   "        .container {{max-width: 1200px; margin: 0 auto; padding: 30px;}}\n"
                   "        .header {{text-align: center; background: #23324e; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.2);}}\n"
                   "        .logo {{font-size: 36px; color: #00BFFF; font-weight: bold; margin-bottom: 10px;}}\n"
                   "        .report-title {{font-size: 24px; color: #e0e0e0;}}\n"
                   "        .section {{display: flex; flex-direction: column; background: #293441; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.2); overflow: hidden;}}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .table-container {{overflow-x: auto; min-height: fit-content; margin-bottom: 20px;}}\n"
                   "        table {{width: 100%; border-collapse: collapse;}}\n"
                   "        th, td {{padding: 15px; text-align: left; border-bottom: 1px solid #b9b9b9; color: #b9b9b9;}}\n" // 表格每一行的样式
                   "        th {{background: #001624; color: #00BFFF; font-weight: 500;}}\n" // 表格的标题部分样式
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #3b71d5; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .key-indicator {{display: flex; justify-content: space-around; flex-wrap: wrap; gap: 30px;}}\n"
                   "        .indicator-card {{background: #00BFFF; color: white; padding: 20px; border-radius: 10px; text-align: center; width: 280px; transition: transform 0.3s;}}\n"
                   "        .indicator-card:hover {{transform: translateY(-5px); box-shadow: 0 8px 15px rgba(0, 191, 255, 0.2);}}\n"
                   "        .sub-title {{font-size: 18px; margin-bottom: 10px; color: #c9c9c9;}}\n" // 2级标题
                   "        .highlight {{color: #FF6347;}}\n"
                   "        .analysis-text {{margin-top: 5px;}}\n"
                   "        .blue-rounded-box {{background-color: #121212; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        p {{color: #b8b8b8;}}\n" // 以下都是跟最后的总结部分相关的样式
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #b9b9b9;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: #293441; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #b9b9b9;}}\n"
                   // 下面开始是税务风险部分的样式
                   "        .risk-safe {{background-color: #284b18; border-left: 4px solid #3b9e0f; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #e0e0e0; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #bcbcbc; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #6a602c; border-left: 4px solid #ccaf1a; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #e0e0e0; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #bcbcbc; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #3a0e0e; border-left: 4px solid #d22c2c; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #e0e0e0; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #bcbcbc; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   "        .custom-hover:hover {{background-color: #001624; transition: background-color 0.3s ease;}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        success: '#36D399',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        dark: '#e1e1e1',\n"
                   "                        neutral: '#cbcbcb',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                        tt1: '#83a8fe',\n"
                   "                        tt2: '#2EA3BF',\n"
                   "                        tt3: '#95b20b',\n"
                   "                        tt4: '#EF4444',\n"
                   "                        tt5: '#ffa2ff',\n"
                   "                        tt6: '#ea50f0',\n"
                   "                        tt7: '#006fda',\n"
                   "                        tt8: '#F59E0B',\n"
                   "                        tt9: '#0bc325',\n"
                   "                        tt10: '#8874ff',\n"
                   "                        tt11: '#8f40f2',\n"
                   "                        tt12: '#036d64',\n"
                   "                        tt13: '#ffeb3b',\n"
                   "                        tt14: '#a22200',\n"
                   "                        tt15: '#2196f3',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-bor1 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(0, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor2 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(1, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor3 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(2, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor4 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(3, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor5 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(4, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor6 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(5, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor7 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(6, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor8 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(7, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor9 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(8, etheme_dark, 0.3) + ";}}\n"
                   "            .card-bor10 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(9, etheme_dark, 0.3) + ";}}\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #9CA3AF; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.6));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.6));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.6));}}\n"
                   "            .card-header-1 {{background: linear-gradient(135deg, #3B82F6 0%, #60A5FA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-2 {{background: linear-gradient(135deg, #8B5CF6 0%, #A78BFA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-3 {{background: linear-gradient(135deg, #EC4899 0%, #F472B6 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-4 {{background: linear-gradient(135deg, #10B981 0%, #34D399 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-5 {{background: linear-gradient(135deg, #F59E0B 0%, #FBBF24 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-6 {{background: linear-gradient(135deg, #EF4444 0%, #F87171 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-7 {{background: linear-gradient(135deg, #06B6D4 0%, #22D3EE 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-8 {{background: linear-gradient(135deg, #84CC16 0%, #A3E635 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-9 {{background: linear-gradient(135deg, #D946EF 0%, #F0ABFC 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-10 {{background: linear-gradient(135deg, #6366F1 0%, #818CF8 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .stat-1::after {{ background-color: #83a8fe; }}\n"
                   "            .stat-2::after {{ background-color: #2EA3BF; }}\n"
                   "            .stat-3::after {{ background-color: #95b20b; }}\n"
                   "            .stat-4::after {{ background-color: #EF4444; }}\n"
                   "            .stat-5::after {{ background-color: #ffa2ff; }}\n"
                   "            .stat-6::after {{ background-color: #ea50f0; }}\n"
                   "            .stat-7::after {{ background-color: #006fda; }}\n"
                   "            .stat-8::after {{ background-color: #F59E0B; }}\n"
                   "            .stat-9::after {{ background-color: #0bc325; }}\n"
                   "            .stat-10::after {{ background-color: #8874ff; }}\n"
                   "            .stat-11::after {{ background-color: #8f40f2; }}\n"
                   "            .stat-12::after {{ background-color: #036d64; }}\n"
                   "            .stat-13::after {{ background-color: #ffeb3b; }}\n"
                   "            .stat-14::after {{ background-color: #a22200; }}\n"
                   "            .stat-15::after {{ background-color: #2196f3; }}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .divider-1::before {{ background-color: #83a8fe; }}\n"
                   "            .divider-2::before {{ background-color: #2EA3BF; }}\n"
                   "            .divider-3::before {{ background-color: #95b20b; }}\n"
                   "            .divider-4::before {{ background-color: #EF4444; }}\n"
                   "            .divider-5::before {{ background-color: #ffa2ff; }}\n"
                   "            .divider-6::before {{ background-color: #ea50f0; }}\n"
                   "            .divider-7::before {{ background-color: #006fda; }}\n"
                   "            .divider-8::before {{ background-color: #F59E0B; }}\n"
                   "            .divider-9::before {{ background-color: #0bc325; }}\n"
                   "            .divider-10::before {{ background-color: #8874ff; }}\n"
                   "            .divider-11::before {{ background-color: #8f40f2; }}\n"
                   "            .divider-12::before {{ background-color: #036d64; }}\n"
                   "            .divider-13::before {{ background-color: #ffeb3b; }}\n"
                   "            .divider-14::before {{ background-color: #a22200; }}\n"
                   "            .divider-15::before {{ background-color: #2196f3; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1; color: #e0e0e0;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.7;}}\n"
                   "            .hover-animate-title.wl1::before {{background-color: #83a8fe;}}\n"
                   "            .hover-animate-title.wl2::before {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::before {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::before {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::before {{background-color: #ffa2ff;}}\n"
                   "            .hover-animate-title.wl6::before {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::before {{background-color: #006fda;}}\n"
                   "            .hover-animate-title.wl8::before {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::before {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::before {{background-color: #8874ff;}}\n"
                   "            .hover-animate-title.wl11::before {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::before {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::before {{background-color: #ffeb3b;}}\n"
                   "            .hover-animate-title.wl14::before {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::before {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title::after {{content:'';position:absolute;top:0;left:0;width:100%;height:100%;"
                   "z-index:-2;opacity:0.3;}}\n"
                   "            .hover-animate-title.wl1::after {{background-color: #83a8fe;}}\n"
                   "            .hover-animate-title.wl2::after {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::after {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::after {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::after {{background-color: #ffa2ff;}}\n"
                   "            .hover-animate-title.wl6::after {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::after {{background-color: #006fda;}}\n"
                   "            .hover-animate-title.wl8::after {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::after {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::after {{background-color: #8874ff;}}\n"
                   "            .hover-animate-title.wl11::after {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::after {{background-color: #036d64;}}\n"
                   "            .hover-animate-title.wl13::after {{background-color: #ffeb3b;}}\n"
                   "            .hover-animate-title.wl14::after {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::after {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title.wl1:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl2:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl3:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl4:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl5:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl6:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl7:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl8:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl9:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl10:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl11:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl12:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl13:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl14:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl15:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title:hover {{color: white;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            .card-shadow {{\n"
                   "                box-shadow: 0 10px 15px -3px rgba(0, 0, 0, 0.1), 0 4px 6px -2px rgba(0, 0, 0, 0.05);\n"
                   "            }}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 暗黑风格
    strList.append("    <style>\n" // 复古风格
                   "        * {{margin: 0; padding: 0; box-sizing: border-box; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;}}\n"
                   "        body {{background: #e9e4d4;}}\n"
                   "        .container {{max-width: 1200px; margin: 0 auto; padding: 30px;}}\n"
                   "        .header {{text-align: center; background: #dacbb3; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); border: 2px solid #b8a78f;}}\n"
                   "        .logo {{font-size: 36px; color: #795548; font-weight: bold; margin-bottom: 10px; text-shadow: 2px 2px 4px rgba(0,0,0,0.1);}}\n"
                   "        .report-title {{font-size: 24px; color: #5d4037;}}\n"
                   "        .section {{display: flex; flex-direction: column; background: #F0E8CB; padding: 30px; border-radius: 15px; margin-bottom: 30px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); border: 2px solid #b8a78f; overflow: hidden;}}\n"
                   "        .chart-container {{height: 400px; margin: 30px auto; width: fit-content;}}\n"
                   "        .table-container {{overflow-x: auto; margin-bottom: 1.5rem; border-radius: 0.75rem; background: #F0E8CD;}}\n"
                   "        table {{width: 100%; border-collapse: collapse; min-width: 600px;}}\n"
                   "        th, td {{padding: 1rem; text-align: left; border-bottom: 2px solid #dacbb3;}}\n"
                   "        th {{background: #c9b088; color: #2563eb; font-weight: 500; position: sticky; top: 0;}}\n"
                   "        td {{color: #5d5d5d;}}\n"
                   "        tr.border-b.border-gray-100:hover {{background-color: #c9b088;}}\n"
                   "        .custom-total-row {{background-color: #c9b088;}}\n"
                   "        .data-metric {{display: flex; width: 100%; max-width: 1000px; justify-content: center; margin: 30px auto; padding: 0; gap: 15px;}}\n" // 这里是利润指标卡片
                   "        .data-card {{text-align: center; padding: 15px; background: #c9b088; color:#0b2643; border-radius: 8px; flex: 1; "
                   "box-shadow: 0 3px 6px rgba(0,0,0,0.1); box-sizing: border-box; transition: all 0.3s ease;}}\n"
                   "        .data-card span {{font-size: 2.0em; font-weight: bold; display: block; margin-bottom: 5px;}}\n"
                   "        .data-card small {{font-size: 0.8em;}}\n"
                   "        .data-card:hover {{transform: translateY(-4px); box-shadow: 0 10px 20px rgba(37,99,235,0.18);}}\n"
                   "        .highlight-green {{color: #28a745;}}\n"
                   "        .highlight-red {{color: #dc3545;}}\n" // 以上是利润指标卡片
                   "        .blue-rounded-box {{background-color: #c9b088; border-radius: 0.5rem; padding: 1rem;}}\n" // 以下是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .list-disc {{list-style-type: disc;}}\n"
                   "        .list-inside {{list-style-position: inside;}}\n"
                   "        .space-y-1 > :not([hidden]) ~ :not([hidden]) {{--tw-space-y-reverse: 0; margin-top: calc(0.25rem * calc(1 - var(--tw-space-y-reverse))); "
                   "margin-bottom: calc(0.25rem * var(--tw-space-y-reverse));}}\n"
                   "        .text-gray-700 {{color: #4b5563;}}\n"
                   "        .list-disc li {{text-indent: 0.2rem;}}\n" // 以上是蓝色背景框的解释性文字样式，利润表部分的最后解释
                   "        .key-indicator {{display: flex; justify-content: space-around; flex-wrap: wrap; gap: 30px;}}\n"
                   "        .indicator-card {{background: #795548; color: white; padding: 20px; border-radius: 10px; text-align: center; width: 280px; transition: transform 0.3s;}}\n"
                   "        .indicator-card:hover {{transform: translateY(-5px); box-shadow: 0 8px 15px rgba(121, 85, 72, 0.2);}}\n"
                   "        .sub-title {{font-size: 18px; margin-bottom: 10px; color: #6d4c41;}}\n"
                   "        .highlight {{color: #9c27b0;}}\n"
                   "        .analysis-text {{margin-top: 5px;}}\n"
                   "        .cy {{width: 1000px; max-width: 100%; background-color: white; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); margin: 0 auto;}}\n"
                   "        .good {{border-left: 4px solid #4CAF50;}}\n"
                   "        .risk {{border-left: 4px solid #f44336;}}\n"
                   "        .suggestion {{border-left: 4px solid #2196F3;}}\n"
                   "        .cy ul {{list-style-type: none; padding-left: 0;}}\n"
                   "        .cy li {{padding: 8px 0; border-bottom: 1px solid #eee;}}\n"
                   "        .cy li:last-child {{border-bottom: none;}}\n"
                   "        .cy-h-container {{display: flex; gap: 20px; margin: 0 auto; width: 1100px; max-width: 100%;}}\n"
                   "        .cy-h-container section {{width: calc(100% - 0px); box-sizing: border-box; background-color: #F0E8CB; border-radius: 8px; padding: 20px; box-shadow: 0 2px 5px rgba(0,0,0,0.1); border: 1px solid #b8a78f;}}\n"
                   // 下面开始是税务风险部分的样式
                   "        .risk-safe {{background-color: #edffed; border-left: 4px solid #6bcc69; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-safe:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-safe h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-safe p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-alert {{background-color: #fffbe6; border-left: 4px solid #ffbc52; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-alert:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-alert h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-alert p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .risk-danger {{background-color: #fdebea; border-left: 4px solid #e53c2f; border-radius: 8px; padding: 1.5rem; margin-top: 0.1rem; "
                   "box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);transition: transform 0.6s ease, box-shadow 0.6s ease;}}\n"
                   "        .risk-danger:hover {{transform: translateY(-5px);box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);}}\n"
                   "        .risk-danger h2 {{font-size: 1.1rem; color: #333; margin-bottom: 0.75rem;}}\n"
                   "        .risk-danger p {{color: #666; line-height: 1.4; font-size: 0.9rem;}}\n"
                   "        .gradient-underline {{position: relative; display: inline-block;}}\n"
                   "        .gradient-underline::after {{content: ''; position: absolute; left: 0; bottom: 4px; width: 100%; height: 1px; "
                   "background: linear-gradient(to right, #2c9bfc, #c229b9);}}\n"
                   "    </style>\n"
                   "    <script src=\"https://cdn.tailwindcss.com\"></script>\n"
                   "    <link href=\"https://cdn.jsdelivr.net/npm/font-awesome@4.7.0/css/font-awesome.min.css\" rel=\"stylesheet\">\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chart.js@4.4.8/dist/chart.umd.min.js\"></script>\n"
                   "    <script src=\"https://cdn.jsdelivr.net/npm/chartjs-plugin-datalabels@2.2.0/dist/chartjs-plugin-datalabels.min.js\"></script>\n"
                   "    <script>\n"
                   "        tailwind.config = {{\n"
                   "            theme: {{\n"
                   "                extend: {{\n"
                   "                    colors: {{\n"
                   "                        primary: '#165DFF',\n"
                   "                        success: '#36D399',\n"
                   "                        secondary: '#6366F1',\n"
                   "                        warning: '#FBBD23',\n"
                   "                        danger: '#F87272',\n"
                   "                        neutral: '#8c8d8f',\n"
                   "                        'base-100': '#FFFFFF',\n"
                   "                        'base-200': '#F2F2F2',\n"
                   "                        'base-300': '#E5E6E6',\n"
                   "                        info: '#06B6D4',\n"
                   "                        dark: '#1F2937',\n"
                   "                        light: '#f1f5f9',\n"
                   "                        normal: '#64748b',\n"
                   "                        tt1: '#316BF3',\n"
                   "                        tt2: '#2EA3BF',\n"
                   "                        tt3: '#95b20b',\n"
                   "                        tt4: '#EF4444',\n"
                   "                        tt5: '#800080',\n"
                   "                        tt6: '#ea50f0',\n"
                   "                        tt7: '#0C4C8A',\n"
                   "                        tt8: '#F59E0B',\n"
                   "                        tt9: '#0bc325',\n"
                   "                        tt10: '#4b2ff2',\n"
                   "                        tt11: '#8f40f2',\n"
                   "                        tt12: '#0e1a79',\n"
                   "                        tt13: '#9a5f0a',\n"
                   "                        tt14: '#a22200',\n"
                   "                        tt15: '#2196f3',\n"
                   "                    }},\n"
                   "                    fontFamily: {{\n"
                   "                        sans: ['Inter', 'system-ui', 'sans-serif'],\n"
                   "                    }},\n"
                   "                }}\n"
                   "            }}\n"
                   "        }}\n"
                   "    </script>\n"
                   "    <style type=\"text/tailwindcss\">\n"
                   "        @layer utilities {{\n"
                   "            .card-bor1 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(0, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor2 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(1, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor3 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(2, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor4 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(3, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor5 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(4, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor6 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(5, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor7 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(6, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor8 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(7, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor9 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(8, etheme_retro, 0.3) + ";}}\n"
                   "            .card-bor10 {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.00), 0 0 0 1px " + GetBorderColor(9, etheme_retro, 0.3) + ";}}\n"
                   "            .progress-bar {{height: 8px; border-radius: 4px; background-color: #E5E6EB; overflow: hidden;}}\n"
                   "            .progress-value {{height: 100%; border-radius: 4px; transition: width 1s ease-in-out;}}\n"
                   "            .score-green {{filter: drop-shadow(0 0 8px rgba(22, 93, 255, 0.3));}}\n"
                   "            .score-yellow {{filter: drop-shadow(0 0 8px rgba(229, 92, 9, 0.3));}}\n"
                   "            .score-red {{filter: drop-shadow(0 0 8px rgba(126, 45, 143, 0.3));}}\n"
                   "            .card-header-1 {{background: linear-gradient(135deg, #3B82F6 0%, #60A5FA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-2 {{background: linear-gradient(135deg, #8B5CF6 0%, #A78BFA 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-3 {{background: linear-gradient(135deg, #EC4899 0%, #F472B6 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-4 {{background: linear-gradient(135deg, #10B981 0%, #34D399 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-5 {{background: linear-gradient(135deg, #F59E0B 0%, #FBBF24 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-6 {{background: linear-gradient(135deg, #EF4444 0%, #F87171 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-7 {{background: linear-gradient(135deg, #06B6D4 0%, #22D3EE 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-8 {{background: linear-gradient(135deg, #84CC16 0%, #A3E635 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-9 {{background: linear-gradient(135deg, #D946EF 0%, #F0ABFC 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .card-header-10 {{background: linear-gradient(135deg, #6366F1 0%, #818CF8 100%); padding: 0.8rem 1.3rem;}}\n"
                   "            .content-auto {{content-visibility: auto;}}\n"
                   "            .gradient-bg {{background: linear-gradient(135deg, #1e40af 0%, #3b82f6 100%);}}\n"
                   "            .stat-item {{transition: all 0.3s ease; position: relative; overflow: hidden;}}\n"
                   "            .stat-item::after {{content: ''; position: absolute; bottom: 0; left: 0; width: 0; height: 5px; transition: width 0.3s ease;}}\n"
                   "            .stat-item:hover::after {{width: 100%;}}\n"
                   "            .stat-1::after {{ background-color: #316BF3; }}\n"
                   "            .stat-2::after {{ background-color: #2EA3BF; }}\n"
                   "            .stat-3::after {{ background-color: #95b20b; }}\n"
                   "            .stat-4::after {{ background-color: #EF4444; }}\n"
                   "            .stat-5::after {{ background-color: #800080; }}\n"
                   "            .stat-6::after {{ background-color: #ea50f0; }}\n"
                   "            .stat-7::after {{ background-color: #0C4C8A; }}\n"
                   "            .stat-8::after {{ background-color: #F59E0B; }}\n"
                   "            .stat-9::after {{ background-color: #0bc325; }}\n"
                   "            .stat-10::after {{ background-color: #4b2ff2; }}\n"
                   "            .stat-11::after {{ background-color: #8f40f2; }}\n"
                   "            .stat-12::after {{ background-color: #0e1a79; }}\n"
                   "            .stat-13::after {{ background-color: #9a5f0a; }}\n"
                   "            .stat-14::after {{ background-color: #a22200; }}\n"
                   "            .stat-15::after {{ background-color: #2196f3; }}\n"
                   "            .divider-vertical {{position: relative;}}\n"
                   "            .divider-vertical::before {{content: ''; position: absolute; top: 10%; bottom: 10%; left: 0; width: 1px; opacity: 0.3;}}\n"
                   "            .divider-warning::before {{ background-color: #f59e0b; }}\n"
                   "            .divider-primary::before {{ background-color: #1e40af; }}\n"
                   "            .divider-accent::before {{ background-color: #60a5fa; }}\n"
                   "            .divider-danger::before {{ background-color: #ef4444; }}\n"
                   "            .divider-secondary::before {{ background-color: #3b82f6; }}\n"
                   "            .divider-1::before {{ background-color: #316BF3; }}\n"
                   "            .divider-2::before {{ background-color: #2EA3BF; }}\n"
                   "            .divider-3::before {{ background-color: #95b20b; }}\n"
                   "            .divider-4::before {{ background-color: #EF4444; }}\n"
                   "            .divider-5::before {{ background-color: #800080; }}\n"
                   "            .divider-6::before {{ background-color: #ea50f0; }}\n"
                   "            .divider-7::before {{ background-color: #0C4C8A; }}\n"
                   "            .divider-8::before {{ background-color: #F59E0B; }}\n"
                   "            .divider-9::before {{ background-color: #0bc325; }}\n"
                   "            .divider-10::before {{ background-color: #4b2ff2; }}\n"
                   "            .divider-11::before {{ background-color: #8f40f2; }}\n"
                   "            .divider-12::before {{ background-color: #0e1a79; }}\n"
                   "            .divider-13::before {{ background-color: #9a5f0a; }}\n"
                   "            .divider-14::before {{ background-color: #a22200; }}\n"
                   "            .divider-15::before {{ background-color: #2196f3; }}\n"
                   "            .hover-lift {{ transition: transform 0.3s ease, box-shadow 0.3s ease; }}\n"
                   "            .hover-lift:hover {{ transform: translateY(-5px); box-shadow: 0 12px 20px rgba(0, 0, 0, 0.12), 0 0 0 1px rgba(0, 0, 0, 0.08);}}\n"
                   "            .hover-container {{position: relative;}}\n"
                   "            .hover-container:hover .hover-animate-title::before {{width: 100%;}}\n"
                   "            .hover-animate-title {{ position: relative; overflow: hidden; background-color: transparent !important; z-index: 1;}}\n"
                   "            .hover-animate-title::before {{content:'';position:absolute;top:0;left:0;width:0;height:100%;transition:width 0.3s ease;"
                   "z-index:-1;opacity:0.5;}}\n"
                   "            .hover-animate-title.wl1::before {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::before {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::before {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::before {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::before {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::before {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::before {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::before {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::before {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::before {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::before {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::before {{background-color: #0e1a79;}}\n"
                   "            .hover-animate-title.wl13::before {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::before {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::before {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title::after {{content:'';position:absolute;top:0;left:0;width:100%;height:100%;"
                   "z-index:-2;opacity:0.1;}}\n"
                   "            .hover-animate-title.wl1::after {{background-color: #316BF3;}}\n"
                   "            .hover-animate-title.wl2::after {{background-color: #2EA3BF;}}\n"
                   "            .hover-animate-title.wl3::after {{background-color: #95b20b;}}\n"
                   "            .hover-animate-title.wl4::after {{background-color: #EF4444;}}\n"
                   "            .hover-animate-title.wl5::after {{background-color: #800080;}}\n"
                   "            .hover-animate-title.wl6::after {{background-color: #ea50f0;}}\n"
                   "            .hover-animate-title.wl7::after {{background-color: #0C4C8A;}}\n"
                   "            .hover-animate-title.wl8::after {{background-color: #F59E0B;}}\n"
                   "            .hover-animate-title.wl9::after {{background-color: #0bc325;}}\n"
                   "            .hover-animate-title.wl10::after {{background-color: #4b2ff2;}}\n"
                   "            .hover-animate-title.wl11::after {{background-color: #8f40f2;}}\n"
                   "            .hover-animate-title.wl12::after {{background-color: #0e1a79;}}\n"
                   "            .hover-animate-title.wl13::after {{background-color: #9a5f0a;}}\n"
                   "            .hover-animate-title.wl14::after {{background-color: #a22200;}}\n"
                   "            .hover-animate-title.wl15::after {{background-color: #2196f3;}}\n"
                   "            .hover-animate-title.wl1:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl2:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl3:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl4:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl5:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl6:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl7:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl8:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl9:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl10:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl11:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl12:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl13:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl14:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title.wl15:hover::before {{width: 100%;}}\n"
                   "            .hover-animate-title:hover {{color: white;}}\n"
                   "            .card-shadow {{box-shadow: 0 4px 12px rgba(0, 0, 0, 0.08), 0 0 0 1px rgba(0, 0, 0, 0.05);}}\n"
                   "            .card-hover {{transition: transform 0.3s ease, box-shadow 0.3s ease;}}\n"
                   "            .card-hover:hover {{transform: translateY(-5px); box-shadow: 0 15px 30px rgba(0, 0, 0, 0.1);}}\n"
                   "            .progress-ring-circle {{transition: stroke-dashoffset 0.5s ease; transform: rotate(-90deg); transform-origin: 50% 50%;}}\n"
                   "            .chart-container {{position: relative;}}\n"
                   "            .chart-loading {{position: absolute; top: 0; left: 0; width: 100%; height: 100%; display: flex; align-items: center; justify-content: center;\n"
                   "                background-color: rgba(255, 255, 255, 0.8); z-index: 10; opacity: 0; transition: opacity 0.3s ease;}}\n"
                   "            .chart-loading.active {{opacity: 1;}}\n"
                   "            .spinner {{width: 30px; height: 30px; border: 3px solid rgba(59, 130, 246, 0.3); border-radius: 50%;\n"
                   "                border-top-color: #3B82F6; animation: spin 1s linear infinite;}}\n"
                   "            .rounded-title {{border-radius: 0.375rem; }}\n"
                   "            @keyframes spin {{to {{transform: rotate(360deg);}}}}\n"
                   "            .section-transition {{\n"
                   "                transition: transform 0.3s ease, box-shadow 0.3s ease;\n"
                   "            }}\n"
                   "            .section-transition:hover {{\n"
                   "                transform: translateY(-5px);\n"
                   "                box-shadow: 0 20px 25px -5px rgba(0, 0, 0, 0.1), 0 10px 10px -5px rgba(0, 0, 0, 0.04);\n"
                   "            }}\n"
                   "            .bottom-stripe {{\n"
                   "                width: 100%;\n"
                   "                height: 1px;\n"
                   "                background: linear-gradient(to right, #36D399, #165DFF, #F87272);\n"
                   "                border-radius: 9999px;\n"
                   "                margin-top: 1rem;\n"
                   "                margin-bottom: 1rem;\n"
                   "            }}"
                   "        }}\n"
                   "    </style>"); // 黄色背景复古风格

    switch (etheme)
    {
    case etheme_lively:
        return strList.at(0);
        break;
    case etheme_official:
        return strList.at(1);
        break;
    case etheme_simple:
        return strList.at(2);
        break;
    case etheme_dark:
        return strList.at(3);
        break;
    case etheme_retro:
        return strList.at(4);
        break;
    case etheme_random:
        return strList.at(GetRandomInt(2));
    default:
        return QString();
    }
}
