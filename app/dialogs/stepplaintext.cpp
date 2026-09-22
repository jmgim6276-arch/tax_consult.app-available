#include "stepplaintext.h"
#include <QPlainTextEdit>
#include <QTextCursor>
namespace { enum ENUM_PLAIN_TYPE { ePType, eStrongType, eSpanType }; }
bool StepShowPlainText(int &nLineIndex, int &nTimeIndex, QPlainTextEdit *plainTextEdit, QStringList &strList)
{
    if (!plainTextEdit || nLineIndex < 0 || nLineIndex >= strList.size()) return true;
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
            return true;
        }
        else
            nTimeIndex = 0;
    }

    return false;
}
