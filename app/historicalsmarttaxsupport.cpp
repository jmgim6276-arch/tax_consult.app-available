// Extracted original func.cpp helpers; no business algorithm changes.
#include "historicalsmarttaxsupport.h"
#include <cmath>
namespace HistoricalSmartTaxSupport {
QString GetCutZeroDouble(double dvalue)
{
    QString strValue;
    strValue.sprintf("%.2f", dvalue);
    CutDoubleStringTailZero(strValue);
    if (strValue == "-0")
        strValue = "0";
    return strValue;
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
    // Keep the characterized x87 product until the original integer truncation.
    const long double multiplied = static_cast<long double>(input) * dxs;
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
}
