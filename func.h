#ifndef FUNC_H
#define FUNC_H

#include <QString>
#include <string>
#include <QPlainTextEdit>
#include <QTextBrowser>
#include <QStringList>
using namespace std;

enum ENUM_SetMeal
{
    eSetMeal_all = 0,
    eSetMeal_ssgj, // 算税工具
    eSetMeal_bbfx, // 报表分析
    eSetMeal_pjcl, // 票据处理
    eSetMeal_kczl,
};

#define TIMER_NORMAL_FLUSH 10
#define USE_PYTHON_3810
//#define USE_BW_TYPE
//#define USE_XYYJY_TYPE
//#define USE_ZC_TYPE
//#define USE_TF_TYPE

bool StepShowPlainText(int& nLineIndex, int& nTimerIndex, QPlainTextEdit* plainTextEdit, QStringList& strList);
bool StepShowPlainText(int& nLineIndex, int& nTimerIndex, QTextBrowser* textBrowser, QStringList& strList);

int HexToAscii(unsigned char * pHex, unsigned char * pAscii, int nLen);
int AsciiToHex(unsigned char * pAscii, unsigned char * pHex, int nLen);
void XOR(unsigned char* sourceaddr, unsigned char* targetaddr, unsigned char length);
void des(unsigned char* dat, unsigned char* key1, unsigned char mode);
void des(unsigned char* dat, unsigned char* key1, unsigned char mode);
void selectbits(unsigned char* source, unsigned char* table, unsigned char* target, unsigned char count);
unsigned char getbit(unsigned char *dataddr, unsigned char pos);
void setbit(unsigned char* dataddr, unsigned char pos, unsigned char b0);
void shlc(unsigned char *dat);
void shrc(unsigned char *dat);
void strans(unsigned char *index, unsigned char *target);
QString desjs(QString& dkey, QString& jmdata, int mode);
bool copyFile(QString srcPath, QString dstPath, bool coverFileIfExist=true);

QString Get365DaysAfter(QString& strCurrentDate); // 时间延长365天，输入20241202，返回20241201
QString GetTriple365DaysAfter(QString& strCurrentDate); // 时间延长3年，输入20241202，返回20271201，3年的套餐
QString GetNextDay(QString& strCurrentDate); // 得到下一天，输入20241231，返回20250101
QString Get3DaysAfter(QString& strCurrentDate); // 得到3天后的时间，输入输入20241231，返回20250103
QString GetDaysAfter(QString& strCurrentDate, int nSep); // 得到指定天数后的时间，输入输入20241231，返回20250103
QString GetMonthLastDay(QString& strCurrentDate); // 得到某个月的最后1天，输入为2024-11-18的格式，返回2024-11-30
QString GetXMonthAfter(QString& strCurrentDate, int nMonthAfter);   // 得到指定延长月份的某一天，输入20241203，延长1个月，返回20250102
QString GetXMonthLastDay(QString& strCurrentDate, int nMonthAfter); // 得到过几个月后的月份最后一天，输入为20241101的格式，返回也是同样的格式
QString GetXYearBefore(QString& strCurrentDate, int nYearBefore);   // 得到几年前的某一天，输入20250216，2年前就是20230216
int GetMonthBetween(QString& strStart, QString& strEnd); // 得到两个日期之间相隔的月份数，输入和输出都是2024-12-03的格式
void GetNBetween(QString &strStart, QString &strEnd, int& nYear, int& nLeftStatus); // nLeftStatus：0本月整年，1半年以内，2半年到1年以内，得到离职补偿金的N，输入和输出都是2024-12-03的格式
QString excelDateToString(int excelDate); // 将excel中日期格式的整数，转化成日期；例如输入的是38443，返回20050401

QString GetAreaName(QString& strAreaId);
bool IsValidNsrsbh(QString strSBH);
bool IsValidSFZ(QString strSFZ);
bool IsStringContentEqual(QString strA, QString strB); // A中是否含有B
bool isDateFormat(const char* formatStr); // excel的单元格是否是日期格式的
QStringList findTextInParentheses(const QString& input); // 找到一个字符串里面，（**）这样的字符串，这里的括号有可能是中文或者英文的

bool deleteDir(const QString &path); // 删除文件夹
bool isDigitStr(QString src);
bool isJEStr(QString& src);
QString FullWidthToHalfWidth(const QString& fullWidthStr); // 全角转半角函数
void WriteLog(char* szFormat, ...);
void WriteLog(QString strLog);
QString GetMD5(const QString& strSrc);
string DPToHalf(string str);
void CutDoubleStringTailZero(QString& strDoulbe);
bool isValidEmail(const QString &email);
int findMinNumberWithSameDigits(int input); // 返回跟input位数相同的最小整数，例如输入2500，返回1000
int findNumberWithSameFirstDigit(int input, int nSaveDigit=1); // 返回跟input最高位相同，其他位都为0的整数，例如输入2500，返回2000，第2个参数表示要保留最高的几位
int transformNumber1dot1(int input, double dxs=1.1); // 把1个数放大1.1倍后，再将除最高位和次高位以外的部分置0，例如3500放到1.1倍后是3850，再保留最高位和次高位是3800
int transformDouble14int(double input); // 取一个浮点数的1/4，然后再只保留最高位，其他位置0，例如220000，1/4是55000，只保留最高位是50000
int getNextGreaterInteger(double value); // 计算严格大于double值的最接近整数
int getNextSmallerInteger(double value); // 计算严格小于double值的最接近整数
bool copyFilePathToClipboard(const QString &filePath); // 复制文件路径到剪贴板

QString EncodeContent(QString& strQSQL, char* pKey);
QString DecodeContent(QString& strRow, char* pKey);
QString EncodeBase64(QString& strContent);
QString DecodeBase64(QString& strContent);
void SaveIni(QString strKey, QString strValue);
QString GetRMBJE(QString& strJE);
QString GetZK(double dzk);

// 返回true表示应该合并计税，返回false表示单独计税；返回true的时候，dhbgs是最小的个税值，返回false的时候，看dgzgs和dnzjgs的值，dyjOptgs里面是最小的那个个税
bool GetGZOptgs(double dgzynssde, double dnzjynssde, double& dgzgs, double& dnzjgs, double& dhbgs, double& dyjOptgs, bool bOnlyddjs=false);
// 返回true表示合并计税，返回false表示单独计税
bool GetMingsGZNZJ(double dzr, double dAllCKX, int nffyf, double& dygz, double& dnzj, double& dMings, double& dTotalgzgs);
double GetGZGS(double dgzynssde);
double GetNZJGS(double dnzjynssde);
int GetLWBC_yjse(double dlwbc, int nfjsdq, double& dynssde, double& dcb, double& dzzs, double& dfjs, double& dyjgs);
double GetCZGTH_GS(double dlr);
void GetGZSL_KCS(double dgzynssde, int& nsl, int& nkcs);
void GetNZJSL_KCS(double dnzj, int& nsl, int& nkcs);
void GetLWBCSL_KCS(double dlwbcynssde, int& nsl, int& nkcs);
void GetGTHSL_KCS(double dlr, int& nsl, int& nkcs);
QString GetCutZeroDouble(double dvalue);
int GetYBNSR_ZZSSL(QString strHY, QString& strMS);

QString GetSetMealName(int eSetMeal);

#endif // FUNC_H
