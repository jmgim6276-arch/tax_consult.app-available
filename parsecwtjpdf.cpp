#include "parsecwtjpdf.h"
#include "func.h"

bool ParseCWTJPDF::ParseZCFZB(QString &strPDFPath, CWBB &cwbb, QString &strError)
{
    Poppler::Document* document = Poppler::Document::load(strPDFPath);
    if (!document)
    {
        strError = strPDFPath + "\n该文件加载失败";
        return false;
    }
    if (document->isLocked())
    {
        strError = strPDFPath + "\n该文件已打开被占用，无法处理";
        delete document;
        return false;
    }

    int nPageCount = document->numPages();
    if (nPageCount < 2)
    {
        strError = strPDFPath + "\n该文件页数错误，电子税局导出的报表应该至少有 2 页内容";
        delete document;
        return false;
    }

    QString strTemp;
    for (int i=0; i<nPageCount; ++i)
    {
        Poppler::Page* pdfPage = document->page(i);
        if (pdfPage == 0)
        {
            strTemp.sprintf("\n该文件获取第 %d 页内容失败", i+1);
            strError = strPDFPath + strTemp;
            delete document;
            return false;
        }

        ENUM_CWBB_Type eType = GetCWBBType(pdfPage);
        switch (eType)
        {
        case eCWBB_none:
            break;
        case eCWBB_zcfzb:
            if (!GetZCFZB_Content(pdfPage, cwbb.zcfzb, strError))
            {
                strError = strPDFPath + "\n该文件解析资产负债表失败【" + strError + "】";
                delete pdfPage;
                delete document;
                return false;
            }
            break;
        case eCWBB_lrb:
#if 0 // 不解析利润表的内容
            if (!GetLRB_Content(pdfPage, cwbb.lrb, strError))
            {
                strError = strPDFPath + "\n该文件解析利润表失败【" + strError + "】";
                delete pdfPage;
                delete document;
                return false;
            }
#endif
            break;
        }

        delete pdfPage;
    }
    delete document;

    if (cwbb.zcfzb.isEmpty())
    {
        strError = strPDFPath + "\n该文件未解析出资产负债表中的元素";
        return false;
    }

    return true;
}

bool ParseCWTJPDF::ParseSelectFiles(vector<QString> &vecFileFullPath, vector<CWBB> &vecCWBB, QString &strError)
{
    for (QString strPDFPath : vecFileFullPath)
    {
        CWBB cwbb; // 每次进来都是重新初始化过的
        if (!GetPDFContent(strPDFPath, cwbb, strError))
            return false;
        else
        {
            if (vecCWBB.empty())
                vecCWBB.push_back(cwbb);
            else
            {
                vector<CWBB>::iterator it = vecCWBB.begin();
                for (; it!=vecCWBB.end(); ++it)
                {
                    if (!cwbb.zcfzb.dateSSQEnd.isNull())
                    {
                        if (!it->zcfzb.dateSSQEnd.isNull() && it->zcfzb.dateSSQEnd>cwbb.zcfzb.dateSSQEnd)
                        {
                            it = vecCWBB.insert(it, cwbb); // 插入到it之前，返回的是新插入的元素
                            break;
                        }
                        else if (!it->zcfzb.dateBSRQ.isNull() && it->zcfzb.dateBSRQ>cwbb.zcfzb.dateSSQEnd)
                        {
                            it = vecCWBB.insert(it, cwbb); // 插入到it之前，返回的是新插入的元素
                            break;
                        }
                    }
                    else if (!cwbb.zcfzb.dateBSRQ.isNull())
                    {
                        if (!it->zcfzb.dateSSQEnd.isNull() && it->zcfzb.dateSSQEnd>cwbb.zcfzb.dateBSRQ)
                        {
                            it = vecCWBB.insert(it, cwbb); // 插入到it之前，返回的是新插入的元素
                            break;
                        }
                        else if (!it->zcfzb.dateBSRQ.isNull() && it->zcfzb.dateBSRQ>cwbb.zcfzb.dateBSRQ)
                        {
                            it = vecCWBB.insert(it, cwbb); // 插入到it之前，返回的是新插入的元素
                            break;
                        }
                    }
                }
                if (it == vecCWBB.end())
                    vecCWBB.push_back(cwbb);
            }
        }
    }

    if (vecCWBB.empty())
    {
        strError = "未解析到任何的财务报表数据";
        return false;
    }

    return true;
}

bool ParseCWTJPDF::GetPDFContent(QString &strPDFPath, CWBB &cwbb, QString &strError)
{
    Poppler::Document* document = Poppler::Document::load(strPDFPath);
    if (!document)
    {
        strError = strPDFPath + "\n该文件加载失败";
        return false;
    }
    if (document->isLocked())
    {
        strError = strPDFPath + "\n该文件已打开被占用，无法处理";
        delete document;
        return false;
    }

    int nPageCount = document->numPages();
    if (nPageCount < 2)
    {
        strError = strPDFPath + "\n该文件页数错误，电子税局导出的报表应该至少有 2 页内容";
        delete document;
        return false;
    }

    QString strTemp;
    for (int i=0; i<nPageCount; ++i)
    {
        Poppler::Page* pdfPage = document->page(i);
        if (pdfPage == 0)
        {
            strTemp.sprintf("\n该文件获取第 %d 页内容失败", i+1);
            strError = strPDFPath + strTemp;
            delete document;
            return false;
        }

        ENUM_CWBB_Type eType = GetCWBBType(pdfPage);
        switch (eType)
        {
        case eCWBB_none:
            break;
        case eCWBB_zcfzb:
            if (!GetZCFZB_Content(pdfPage, cwbb.zcfzb, strError))
            {
                strError = strPDFPath + "\n该文件解析资产负债表失败【" + strError + "】";
                delete pdfPage;
                delete document;
                return false;
            }
            break;
        case eCWBB_lrb:
            if (!GetLRB_Content(pdfPage, cwbb.lrb, strError))
            {
                strError = strPDFPath + "\n该文件解析利润表失败【" + strError + "】";
                delete pdfPage;
                delete document;
                return false;
            }
            break;
        }

        delete pdfPage;
    }
    delete document;

    if (cwbb.zcfzb.isEmpty())
    {
        strError = strPDFPath + "\n该文件未解析出资产负债表中的元素";
        return false;
    }

    if (cwbb.lrb.isEmpty())
    {
        strError = strPDFPath + "\n该文件未解析出利润表中的元素";
        return false;
    }

    return true;
}

ENUM_CWBB_Type ParseCWTJPDF::GetCWBBType(Poppler::Page *pdfPage)
{
    ENUM_CWBB_Type eType = eCWBB_none;
    QList<Poppler::TextBox*> texts = pdfPage->textList();
    int nMinTop = 0;
    QString strTop;
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();

        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (strText.isEmpty())
            continue;

        if (strText.indexOf("资产负债表") == 0) // 目前只看“资产负债表”和“利润表”的内容
        {
            eType = eCWBB_zcfzb;
            break;
        }
        else if (strText.indexOf("利润表") == 0)
        {
            eType = eCWBB_lrb;
            break;
        }

        if (nMinTop == 0)
        {
            nMinTop = rectTemp.top();
            strTop  = strText;
        }
        else
        {
            if (rectTemp.top() < nMinTop)
            {
                nMinTop = rectTemp.top();
                strTop  = strText;
            }
            else if (rectTemp.top() == nMinTop)
                strTop += strText;
        }
    }

    if (!strTop.isEmpty() && eType==eCWBB_none)
    {
        if (strTop.indexOf("表")>=0 && strTop.indexOf("资")>=0)
            eType = eCWBB_zcfzb;
        else if (strTop.indexOf("表")>=0 && strTop.indexOf("利")>=0)
            eType = eCWBB_lrb;
    }

    for (size_t i=0; i<texts.count(); ++i)
    {
        delete texts.at(i);
    }

    return eType;
}

bool ParseCWTJPDF::ParseSelectFiles(vector<QString> &vecFileFullPath, vector<CW3B> &vecCW3B, QString &strError)
{
    for (QString strPDFPath : vecFileFullPath)
    {
        CW3B cw3b; // 每次进来都是重新初始化过的
        if (!GetPDFContent(strPDFPath, cw3b, strError))
            return false;
        else
            vecCW3B.push_back(cw3b);
    }

    if (vecCW3B.empty())
    {
        strError = "未解析到任何的财务报表数据";
        return false;
    }

    // 对其进行排序，按照时间顺序，从早到晚来排序
    vector<CW3B> vecCW3BOrder;
    for (CW3B cw3b : vecCW3B)
    {
        if (!cw3b.zcfzb.dateSSQEnd.isNull()) // 如果解析到了所属期截止时间，就以此为准
        {
            if (vecCW3BOrder.empty())
                vecCW3BOrder.push_back(cw3b);
            else
            {
                vector<CW3B>::iterator it=vecCW3BOrder.begin();
                for (; it!=vecCW3BOrder.end(); ++it)
                {
                    if (!it->zcfzb.dateSSQEnd.isNull() && it->zcfzb.dateSSQEnd>cw3b.zcfzb.dateSSQEnd)
                    {
                        it = vecCW3BOrder.insert(it, cw3b); // 插入到it之前，返回的是新插入的元素
                        break;
                    }
                }
                if (it == vecCW3BOrder.end())
                    vecCW3BOrder.push_back(cw3b);
            }
        }
        else if (!cw3b.zcfzb.dateBSRQ.isNull()) // 此时就以报税日期为准
        {
            if (vecCW3BOrder.empty())
                vecCW3BOrder.push_back(cw3b);
            else
            {
                vector<CW3B>::iterator it=vecCW3BOrder.begin();
                for (; it!=vecCW3BOrder.end(); ++it)
                {
                    if (!it->zcfzb.dateBSRQ.isNull() && it->zcfzb.dateBSRQ>cw3b.zcfzb.dateBSRQ)
                    {
                        it = vecCW3BOrder.insert(it, cw3b); // 插入到it之前，返回的是新插入的元素
                        break;
                    }
                }
                if (it == vecCW3BOrder.end())
                    vecCW3BOrder.push_back(cw3b);
            }
        }
        else
            vecCW3BOrder.push_back(cw3b);
    }
    vecCW3B = vecCW3BOrder;

    return true;
}

bool ParseCWTJPDF::GetPDFContent(QString &strPDFPath, CW3B &cw3b, QString &strError)
{
    Poppler::Document* document = Poppler::Document::load(strPDFPath);
    if (!document)
    {
        strError = strPDFPath + "\n该文件加载失败";
        return false;
    }
    if (document->isLocked())
    {
        strError = strPDFPath + "\n该文件已打开被占用，无法处理";
        delete document;
        return false;
    }

    int nPageCount = document->numPages();
    if (nPageCount < 2)
    {
        strError = strPDFPath + "\n该文件页数错误，电子税局导出的报表应该有 2 页内容";
        delete document;
        return false;
    }

    Poppler::Page* pdfPage1 = document->page(0);
    if (pdfPage1 == 0)
    {
        strError = strPDFPath + "\n该文件获取第 1 页内容失败";
        delete document;
        return false;
    }

    WriteLog(strPDFPath);
    if (!GetZCFZB_Content(pdfPage1, cw3b.zcfzb, strError))
    {
        strError = strPDFPath + "\n该文件解析资产负债表失败【" + strError + "】";
        delete pdfPage1;
        delete document;
        return false;
    }
    delete pdfPage1;

    if (cw3b.zcfzb.isEmpty())
    {
        strError = strPDFPath + "\n该文件未解析出资产负债表中的元素";
        delete document;
        return false;
    }

    Poppler::Page* pdfPage2 = document->page(1);
    if (pdfPage2 == 0)
    {
        strError = strPDFPath + "\n该文件获取第 2 页内容失败";
        delete document;
        return false;
    }

    if (!GetLRB_Content(pdfPage2, cw3b.lrb, strError))
    {
        strError = strPDFPath + "\n该文件解析利润表失败【" + strError + "】";
        delete pdfPage2;
        delete document;
        return false;
    }
    delete pdfPage2;

    if (cw3b.lrb.isEmpty())
    {
        strError = strPDFPath + "\n该文件未解析出利润表中的元素";
        delete document;
        return false;
    }

    delete document;
    return true;
}

bool ParseCWTJPDF::GetZCFZB_Content(Poppler::Page *pdfPage, ZCFZB_New &zcfzb, QString &strError)
{
    int nPageWidth   = pdfPage->pageSize().width();  // 整个页面的宽度
    int nPageHeight  = pdfPage->pageSize().height(); // 整个页面的高度

    QString strLog, strTemp;
#ifdef QT_DEBUG // 调试状态会打印发票内容
    strLog.sprintf("【资产负债表】页面宽度：%d，页面高度：%d", nPageWidth, nPageHeight);
    WriteLog(strLog);
#endif

    // 第一次循环：确定标题所在位置
    QRect rectbsrq, rectssq, rectbzdw, rectldzc, rectldfz, recthcleft, recthcright, rectzc, rectfzhsyzqy, rectqmleft, rectqmright, rectqcleft, rectqcright;
    QRect rectleftMaxtop;
    QList<Poppler::TextBox*> texts = pdfPage->textList();
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        if (rectTemp.top()>rectleftMaxtop.top() && rectTemp.right()<nPageWidth/2)
            rectleftMaxtop = rectTemp;

#ifdef QT_DEBUG
        /*if (!strText.isEmpty())
        {
            strLog = "【" + strText;
            strTemp.sprintf("】, %d, %d, %d, %d, length=%d", rectTemp.left(), rectTemp.top(), rectTemp.right(), rectTemp.bottom(), strText.length());
            strLog += strTemp;
            WriteLog(strLog);
        }*/
#endif

        if (strText.indexOf("20")==0 && rectTemp.top()<95)
            rectssq = rectTemp;

        QStringList lstText;
        GetChineseStr(strText, lstText);
        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (lstText.isEmpty())
            continue;

        for (QString strLstText : lstText) // 多段中文拼接在一起的，也能够正常处理
        {
            if (strLstText.right(2) == "公司") // 编制单位
            {
                zcfzb.strGS = GetColonContent(strLstText);
                rectbzdw    = rectTemp;
            }
            else if (strText.indexOf("税款所属")==0 || strText.indexOf("申报属期")==0) // 陶良升于2026-08-04将这个和下面的顺序颠倒了一下
                rectssq = rectTemp;
            else if (strLstText.indexOf("日期") >= 0)
                rectbsrq = rectTemp;
            else if (strLstText.right(1) == "元") // 单位：元
                zcfzb.strDW = GetColonContent(strLstText);
            else if (strLstText.indexOf("流动资产")==0 && strLstText.indexOf("合计")<0 && strLstText.indexOf("总计")<0)
                rectldzc = rectTemp;
            else if ((strLstText.indexOf("流动负债")==0 || strLstText.indexOf("短期负债")==0) && strLstText.indexOf("合计")<0 && strLstText.indexOf("总计")<0)
                rectldfz = rectTemp;
            else if (strLstText.indexOf(":")>=0 || strLstText.indexOf("：")>=0)
            {
                int nColonIndex = strLstText.indexOf(":");
                if (nColonIndex < 0)
                    nColonIndex = strLstText.indexOf("：");
                strTemp = strLstText.right(strLstText.length()-nColonIndex-1);
                if (!strTemp.isEmpty())
                {
                    if (!(CityDataManager::getInstance()->matchCity(strTemp).isEmpty()))
                    {
                        rectbzdw    = rectTemp;
                        zcfzb.strGS = strTemp;
                    }
                    else if (strLstText.left(nColonIndex) == "编制单位")
                    {
                        rectbzdw    = rectTemp;
                        zcfzb.strGS = strTemp;
                    }
                }
            }
            else if (!(CityDataManager::getInstance()->matchCity(strLstText).isEmpty()))
            {
                rectbzdw    = rectTemp;
                zcfzb.strGS = strLstText;
            }
        }
    }
    if (rectbzdw.left() == 0)
    {
        strError = "资产负债表未包含编制单位内容";
        return DeleteTextsReturn(texts);
    }
    if (rectssq.left() == 0)
    {
        strError = "资产负债表未包含税款所属期内容";
        return DeleteTextsReturn(texts);
    }
    if (zcfzb.strDW.isEmpty())
    {
        zcfzb.strDW = "元"; // 没找到单位就默认为元，2026-08-04修改
        //strError = "资产负债表未包含单位内容";
        //return DeleteTextsReturn(texts);
    }
    if (rectldzc.left() == 0)
    {
        strError = "资产负债表未包含流动资产项目";
        return DeleteTextsReturn(texts);
    }
    if (rectldfz.left() == 0)
    {
        strError = "资产负债表未包含流动负债项目";
        return DeleteTextsReturn(texts);
    }

    // 第二次循环，解析标题内容
    vector<ZCFZB_Item> veczc_Item;
    vector<ZCFZB_Item> vecfzhsyzqy_Item;
    vector<QRect> veczc_Number;
    vector<QRect> vecfzhsyzqy_Number;
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        QStringList lstText;
        GetChineseStr(strText, lstText); // lstText中的中文，也都是去除了空格之类的
        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (strText.isEmpty())
            continue;

        for (QString strLstText : lstText) // 多段中文拼接在一起的，也能够正常处理
        {
            if (rectTemp.top()>rectbzdw.bottom() && rectTemp.bottom()<rectldzc.top())
            {
                if (strLstText.indexOf("期末")==0 || strLstText.indexOf("本期")==0 || strLstText.indexOf("年末")==0
                         || strLstText.indexOf("月末")==0 || strLstText.indexOf("季末")==0 || strLstText.indexOf("半年末")==0
                         || strLstText.indexOf("报告期")==0 || strLstText.indexOf("当期")==0 || strLstText.indexOf("年终")==0 || strLstText.indexOf("年度")==0)
                    SetLeftRightRect(rectqmleft, rectqmright, rectTemp);
                else if (strLstText=="序号" || strLstText=="行次" || strLstText=="行号" || strLstText=="编号")
                    SetLeftRightRect(recthcleft, recthcright, rectTemp);
                else if (strLstText.left(1)=="资" || strLstText.left(1)=="产" && rectTemp.left()<nPageWidth/2)
                    rectzc = rectTemp;
                else if (strLstText.indexOf("负债")==0)
                    rectfzhsyzqy = rectTemp;
            }
        }

        strText = texts.at(i)->text();
        if (isInSameRow(rectTemp, rectssq))
            GetSSQDate(strText, zcfzb.dateSSQStart, zcfzb.dateSSQEnd);
        if (isInSameRow(rectTemp, rectbsrq))
            GetBSRQDate(strText, zcfzb.dateBSRQ);

        lstText.clear();
        GetNumberStr(strText, lstText);
        for (QString strLstText : lstText)
        {
            if (rectTemp.top()>=rectldzc.top()
                    && (strLstText.indexOf(".")>=0 || strLstText=="0" || isDigitStr(strLstText.left(1)) || strLstText.left(1)=="-")) // 必须带有小数点，防止行次的数字进来了
            {
                if (rectTemp.right()<nPageWidth/2 && (recthcleft.left()==0 || (recthcleft.left()!=0&&rectTemp.left()>recthcleft.right())))
                    InsertNumber(veczc_Number, rectTemp); // 得到所有的关键数字所在的位置
                else if (rectTemp.left()>nPageWidth/2 && (recthcright.left()==0 || (recthcright.left()!=0&&rectTemp.left()>recthcright.right())))
                    InsertNumber(vecfzhsyzqy_Number, rectTemp); // 得到所有的关键数字所在的位置
            }
        }
    }
    if (rectqmleft.left()==0 || rectqmright.left()==0)
    {
        strError = "资产负债表未包含期末列";
        return DeleteTextsReturn(texts);
    }
    if (rectzc.left() == 0)
    {
        strError = "资产负债表未包含资产列";
        return DeleteTextsReturn(texts);
    }
    if (rectfzhsyzqy.left() == 0)
    {
        strError = "资产负债表未包含负债和所有者权益列";
        return DeleteTextsReturn(texts);
    }
    if (zcfzb.dateSSQStart.month()==1 && zcfzb.dateSSQEnd.month()==12) // 就从报税起止日期来判断
        zcfzb.bNB = true;
    else
        zcfzb.bNB = false;

    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        QStringList lstText;
        GetChineseStrHaveSpace(strText, lstText);

        if (lstText.empty())
            continue;

        for (QString strLstText : lstText)
        {
            // 陶良升于2026-08-04添加了要高于所属期的判断，浙江省的报表，所属期在编制单位的下面
            if (rectTemp.top()>rectbzdw.bottom() && rectTemp.bottom()<rectldzc.top() && rectTemp.top()>rectssq.bottom())
            {
                if ((rectTemp.left()+rectTemp.right())/2>rectzc.right()
                        && (rectTemp.left()+rectTemp.right())/2>(recthcleft.left()+recthcleft.right())/2
                        && rectTemp.right()<rectfzhsyzqy.left()
                        && (rectTemp.left()+rectTemp.right())/2!=(rectqmleft.left()+rectqmleft.right())/2)
                    SetLeftRightRect(rectqcleft, rectqcright, rectTemp);
                else if ((rectTemp.left()+rectTemp.right())/2>rectfzhsyzqy.right()
                         && (rectTemp.left()+rectTemp.right())/2>(recthcright.left()+recthcright.right())/2
                         && (rectTemp.left()+rectTemp.right())/2!=(rectqmright.left()+rectqmright.right())/2)
                    SetLeftRightRect(rectqcleft, rectqcright, rectTemp);
            }

            if (rectTemp.top() >= rectldzc.top()/* && rectTemp.bottom()<=rectleftMaxtop.bottom()*/)
            {
                ZCFZB_Item item;
                strLstText.replace("（", "(");
                strLstText.replace("）", ")");
                item.strName  = strLstText;
                item.rectThis = rectTemp;

                if (rectTemp.right() < nPageWidth/2)
                    InsertZCFZBItem(veczc_Item, item);
                else
                    InsertZCFZBItem(vecfzhsyzqy_Item, item);
            }
        }
    }
    if (rectqcleft.left()==0 || rectqcright.left()==0)
    {
        strError = "资产负债表未包含期初列";
        return DeleteTextsReturn(texts);
    }

    SortZCFZB(veczc_Item, zcfzb, veczc_Number);
    SortZCFZB(vecfzhsyzqy_Item, zcfzb, vecfzhsyzqy_Number); // 所以最后zcfzb中的几个大类，就是从左到右、从上到下排序的

    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();

        if (rectTemp.top()>rectbzdw.bottom() && rectTemp.bottom()<rectldzc.top()) // 是标题里面的内容
        {
            if (abs((rectTemp.left()+rectTemp.right())/2 - (rectqcleft.left()+rectqcleft.right())/2) <= 5)
            {
                if (zcfzb.strQCName.isEmpty())
                    zcfzb.strQCName = strText.remove(QRegExp("\\s"));
                else
                {
                    if ((rectTemp.top()+rectTemp.bottom())/2 > (rectzc.top()+rectzc.bottom())/2)
                        zcfzb.strQCName += strText.remove(QRegExp("\\s"));
                    else
                        zcfzb.strQCName = strText.remove(QRegExp("\\s")) + zcfzb.strQCName;
                }
            }
            if (abs((rectTemp.left()+rectTemp.right())/2 - (rectqmleft.left()+rectqmleft.right())/2) <= 5)
            {
                if (zcfzb.strQMName.isEmpty())
                    zcfzb.strQMName = strText.remove(QRegExp("\\s"));
                else
                {
                    if ((rectTemp.top()+rectTemp.bottom())/2 > (rectzc.top()+rectzc.bottom())/2)
                        zcfzb.strQMName += strText.remove(QRegExp("\\s"));
                    else
                        zcfzb.strQMName = strText.remove(QRegExp("\\s")) + zcfzb.strQMName;
                }
            }
        }

        QStringList lstText;
        GetNumberStr(strText, lstText);
        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (strText.isEmpty())
            continue;
        if (lstText.isEmpty())
        {
            QString strLeft1 = strText.left(1);
            if (isDigitStr(strLeft1) || strLeft1=="-")
                lstText.push_back(strText);
        }
        if (lstText.isEmpty()) // 中间没有数字
            continue;

        for (QString strLstText : lstText)
        {
            strLstText.remove(',');
            strLstText.remove('，');

            if (rectTemp.top()<rectldzc.top() || /*strLstText.indexOf(".")<0*/(!isDigitStr(strLstText.left(1)) && strLstText.left(1)!="-")) // 是数字
                continue;

            if (rectTemp.left()<rectfzhsyzqy.left() && (recthcleft.left()==0 || (recthcleft.left()!=0&&rectTemp.left()>recthcleft.right()))) // 是左侧的资产部分
            {
                if (rectqmleft.left() < rectqcleft.left()) // 期末在期初左侧
                {
                    if (rectTemp.right() < rectqcleft.left()) // 是期末的内容
                        InsertItem(zcfzb, veczc_Item, strLstText.toDouble(), rectTemp, true, false);
                    else // 是期初的内容
                        InsertItem(zcfzb, veczc_Item, strLstText.toDouble(), rectTemp, true, true);
                }
                else // 期末在期初右侧
                {
                    if (rectTemp.right() < rectqmleft.left()) // 是期初内容
                        InsertItem(zcfzb, veczc_Item, strLstText.toDouble(), rectTemp, true, true);
                    else
                        InsertItem(zcfzb, veczc_Item, strLstText.toDouble(), rectTemp, true, false);
                }
            }
            else if (rectTemp.left()>rectfzhsyzqy.right() && (recthcright.left()==0 || (recthcright.left()!=0&&rectTemp.left()>recthcright.right()))) // 是右侧的负债和所有者权益
            {
                if (rectqmleft.left() < rectqcleft.left()) // 期末在期初左侧
                {
                    if (rectTemp.right() < rectqcright.left()) // 是期末的内容
                        InsertItem(zcfzb, vecfzhsyzqy_Item, strLstText.toDouble(), rectTemp, false, false);
                    else // 是期初的内容
                        InsertItem(zcfzb, vecfzhsyzqy_Item, strLstText.toDouble(), rectTemp, false, true);
                }
                else // 期末在期初右侧
                {
                    if (rectTemp.right() < rectqmright.left()) // 是期初内容
                        InsertItem(zcfzb, vecfzhsyzqy_Item, strLstText.toDouble(), rectTemp, false, true);
                    else
                        InsertItem(zcfzb, vecfzhsyzqy_Item, strLstText.toDouble(), rectTemp, false, false);
                }
            }
        }
    }

    for (size_t i=0; i<zcfzb.vecItem.size(); ++i)
    {
        ZCFZB_Item item = zcfzb.vecItem.at(i);
        if (item.dqc==0.0f && item.dqm==0.0f)
        {
            double dqc = 0.0f;
            double dqm = 0.0f;
            for (size_t j=0; j<item.vecSubItem.size(); ++j)
            {
                dqc += item.vecSubItem.at(j).dqc;
                dqm += item.vecSubItem.at(j).dqm;
            }

            zcfzb.vecItem.at(i).dqc = dqc;
            zcfzb.vecItem.at(i).dqm = dqm;
        }
    } // 做了防止合计部分没有值，自动取子科目的值相加

    DeleteTextsReturn(texts);
    return true;
}

void ParseCWTJPDF::InsertItem(ZCFZB_New& zcfzb, vector<ZCFZB_Item>& vecTextItem, double dValue, QRect rectTemp, bool bzc/*=true*/, bool bqc/*=true*/)
{
    QString strName, strTemp;
    for (size_t itext=0; itext<vecTextItem.size(); ++itext)
    {
        ZCFZB_Item item = vecTextItem.at(itext);
        if (abs((item.rectThis.top()+item.rectThis.bottom())/2 - (rectTemp.top()+rectTemp.bottom())/2) <= 10) // 就认为是对应的文字
            strName += item.strName;

        if ((item.rectThis.top()+item.rectThis.bottom())/2 - (rectTemp.top()+rectTemp.bottom())/2 > 10)
            break;
    }

    if (strName.isEmpty())
        return;

    strName = strName.remove(QRegExp("\\s"));
    if (strName.right(1)==":" || strName.right(1)=="：")
        strName = strName.left(strName.length()-1);
    size_t i = 0;
    for (i=0; i<zcfzb.vecItem.size(); ++i)
    {
        strTemp = zcfzb.vecItem.at(i).strName;
        if (strTemp.indexOf("负债") >= 0)
            break;
    }

    if (bzc)
    {
        for (int j=0; j<i; ++j)
        {
            ZCFZB_Item item = zcfzb.vecItem.at(j);
            if (item.strName == strName)
            {
                if (bqc)
                    zcfzb.vecItem.at(j).dqc = dValue;
                else
                    zcfzb.vecItem.at(j).dqm = dValue;
            }
            else
            {
                if (item.rectTop.top()<(rectTemp.top()+rectTemp.bottom())/2 && item.rectBottom.bottom()>(rectTemp.top()+rectTemp.bottom())/2) // 是在这个区间的
                {
                    int k = 0;
                    for (; k<zcfzb.vecItem.at(j).vecSubItem.size(); ++k)
                    {
                        ZCFZB_Item subitem = zcfzb.vecItem.at(j).vecSubItem.at(k);
                        if (subitem.strName == strName)
                        {
                            if (bqc)
                                zcfzb.vecItem.at(j).vecSubItem.at(k).dqc = dValue;
                            else
                                zcfzb.vecItem.at(j).vecSubItem.at(k).dqm = dValue;
                            break;
                        }
                    }

                    if (k == zcfzb.vecItem.at(j).vecSubItem.size()) // 没找到
                    {
                        ZCFZB_Item insertitem;
                        insertitem.strName = strName;
                        if (bqc)
                            insertitem.dqc = dValue;
                        else
                            insertitem.dqm = dValue;
                        zcfzb.vecItem.at(j).vecSubItem.push_back(insertitem);
                    }
                }
            }
        }
    }
    else
    {
        for (; i<zcfzb.vecItem.size(); ++i)
        {
            ZCFZB_Item item = zcfzb.vecItem.at(i);
            if (item.strName == strName)
            {
                if (bqc)
                    zcfzb.vecItem.at(i).dqc = dValue;
                else
                    zcfzb.vecItem.at(i).dqm = dValue;
            }
            else
            {
                if (item.rectTop.top()<(rectTemp.top()+rectTemp.bottom())/2 && item.rectBottom.bottom()>(rectTemp.top()+rectTemp.bottom())/2) // 是在这个区间的
                {
                    int k = 0;
                    for (; k<zcfzb.vecItem.at(i).vecSubItem.size(); ++k)
                    {
                        ZCFZB_Item subitem = zcfzb.vecItem.at(i).vecSubItem.at(k);
                        if (subitem.strName == strName)
                        {
                            if (bqc)
                                zcfzb.vecItem.at(i).vecSubItem.at(k).dqc = dValue;
                            else
                                zcfzb.vecItem.at(i).vecSubItem.at(k).dqm = dValue;
                            break;
                        }
                    }

                    if (k == zcfzb.vecItem.at(i).vecSubItem.size()) // 没找到
                    {
                        ZCFZB_Item insertitem;
                        insertitem.strName = strName;
                        if (bqc)
                            insertitem.dqc = dValue;
                        else
                            insertitem.dqm = dValue;
                        zcfzb.vecItem.at(i).vecSubItem.push_back(insertitem);
                    }
                }
            }
        }
    }
}

void ParseCWTJPDF::InsertNumber(vector<QRect> &vec, QRect rectTemp)
{
    if (vec.empty())
        vec.push_back(rectTemp);
    else
    {
        vector<QRect>::iterator it = vec.begin();
        for (; it!=vec.end(); ++it)
        {
            if (it->top() > rectTemp.top())
            {
                it = vec.insert(it, rectTemp);
                break;
            }
            else if (it->top() == rectTemp.top()) // 相等就不插入了
                return;
        }

        if (it == vec.end())
            vec.push_back(rectTemp);
    }
}

bool ParseCWTJPDF::IsInNumbers(QRect rectTemp, vector<QRect> &vec)
{
    for (QRect rc : vec)
    {
        if (abs((rectTemp.top()+rectTemp.bottom())/2 - (rc.top()+rc.bottom())/2) <= 2)
            return true;
    }
    return false;
}

void ParseCWTJPDF::SortZCFZB(vector<ZCFZB_Item> &vecItem, ZCFZB_New &zcfzb, vector<QRect>& vec)
{
    QString strBegin, strTemp;
    QRect rectbegin;
    for (size_t i=0; i<vecItem.size(); ++i)
    {
        ZCFZB_Item subitem = vecItem.at(i);

        if (strBegin.isEmpty())
            strBegin = subitem.strName;
        if (rectbegin.left() == 0)
            rectbegin = subitem.rectThis;

        strTemp = subitem.strName.remove(QRegExp("\\s"));
        if (strTemp.right(1)=="计" || strTemp.right(2)=="合计" || strTemp.right(2)=="总计" || strTemp.right(3)=="合计：" || strTemp.right(3)=="合计:"
                || strTemp.right(3)=="总计：" || strTemp.right(3)=="总计:") // 其实不管配对与不配对，都得这样处理
        {
            strTemp = strBegin;
            if (strTemp.right(1)==":" || strTemp.right(1)=="：")
                strTemp = strTemp.left(strTemp.length()-1);
            strTemp = strTemp.remove(QRegExp("\\s"));

            QString strName = subitem.strName;
            if (!IsInNumbers(subitem.rectThis, vec))
            {
                if (i > 0)
                {
                    if (!IsInNumbers(vecItem.at(i-1).rectThis, vec))
                        strName = vecItem.at(i-1).strName + strName;
                }
            } // 把名称完善，名称有可能是两行拼起来的

            if (strName.indexOf(strTemp) >= 0) // 其实像负债合计，前面没有对应内容的，也会进入到这里，是前后呼应的
            {
                ZCFZB_Item item;
                item.strName = strName;
                if (item.strName.right(1)==":" || item.strName.right(1)=="：")
                    item.strName = item.strName.left(item.strName.length()-1);
                item.strName = item.strName.remove(QRegExp("\\s"));
                item.rectTop = rectbegin;
                item.rectBottom = subitem.rectThis;
                zcfzb.vecItem.push_back(item); // 流动资产合计、非流动资产合计 或者 流动资产合计、长期投资合计、固定资产合计、无形资产及其他资产

                strBegin.clear();
                rectbegin.setLeft(0);
                continue;
            }
            else
            {
                if (rectbegin.top() == subitem.rectThis.top()) // 自己独成一行
                {
                    ZCFZB_Item item;
                    item.strName = strName;
                    if (item.strName.right(1)==":" || item.strName.right(1)=="：")
                        item.strName = item.strName.left(item.strName.length()-1);
                    item.strName = item.strName.remove(QRegExp("\\s"));
                    item.rectTop = rectbegin;
                    item.rectBottom = subitem.rectThis;
                    zcfzb.vecItem.push_back(item); // 资产合计、负债和所有者权益（或股东权益）合计

                    strBegin.clear();
                    rectbegin.setLeft(0);
                    continue;
                }
                else // 前面没有呼应的，自己也不是独立成行，那前面有不配对的内容，这里会出现超长换行的情况吗？看似好像不会
                {
                    if (i > 0)
                    {
                        for (int j=i-1; j>=0; --j)
                        {
                            ZCFZB_Item deleitem = vecItem.at(j);
                            if (deleitem.rectThis == rectbegin)
                            {
                                ZCFZB_Item item;
                                item.strName = deleitem.strName;
                                if (item.strName.right(1)==":" || item.strName.right(1)=="：")
                                    item.strName = item.strName.left(item.strName.length()-1);
                                item.strName = item.strName.remove(QRegExp("\\s"));
                                item.rectTop = rectbegin;
                                item.rectBottom = vecItem.at(i-1).rectThis;
                                zcfzb.vecItem.push_back(item);
                                break;
                            }
                        }

                        subitem = vecItem.at(i);
                        ZCFZB_Item item2;
                        item2.strName = subitem.strName;
                        if (item2.strName.right(1)==":" || item2.strName.right(1)=="：")
                            item2.strName = item2.strName.left(item2.strName.length()-1);
                        item2.strName = item2.strName.remove(QRegExp("\\s"));
                        item2.rectTop = subitem.rectThis;
                        item2.rectBottom = subitem.rectThis;
                        zcfzb.vecItem.push_back(item2);

                        strBegin.clear();
                        rectbegin.setLeft(0);
                        continue;
                    }
                }
            }
        }
    }
}

void ParseCWTJPDF::GetBSRQDate(QString strText, QDate &date)
{
    QStringList lstDate;
    GetDateStr(strText, lstDate);
    if (lstDate.count() == 1)
        SetDate(lstDate.at(0), date);
}

void ParseCWTJPDF::GetSSQDate(QString strText, QDate &dateStart, QDate &dateEnd)
{
    QStringList lstDate;
    GetDateStr(strText, lstDate);
    if (lstDate.count() == 2)
    {
        if (lstDate.at(0) < lstDate.at(1))
        {
            SetDate(lstDate.at(0), dateStart);
            SetDate(lstDate.at(1), dateEnd);
        }
        else
        {
            SetDate(lstDate.at(0), dateEnd);
            SetDate(lstDate.at(1), dateStart);
        }
    }
    else if (lstDate.count() == 1)
    {
        if (dateStart.isNull()) // 还未赋值
            SetDate(lstDate.at(0), dateStart);
        else
        {
            QDate dateTemp;
            SetDate(lstDate.at(0), dateTemp);
            if (dateTemp > dateStart)
                dateEnd = dateTemp;
            else
            {
                dateEnd = dateStart;
                dateStart = dateTemp;
            }
        }
    }
}

void ParseCWTJPDF::InsertZCFZBItem(vector<ZCFZB_Item> &vecZCFZB_Item, ZCFZB_Item &item)
{
    if (vecZCFZB_Item.empty())
        vecZCFZB_Item.push_back(item);
    else
    {
        vector<ZCFZB_Item>::iterator it = vecZCFZB_Item.begin();
        for (; it!=vecZCFZB_Item.end(); ++it)
        {
            if (it->rectThis.top() > item.rectThis.top())
            {
                it = vecZCFZB_Item.insert(it, item);
                break;
            }
        }
        if (it == vecZCFZB_Item.end())
            vecZCFZB_Item.push_back(item);
    }
}

void ParseCWTJPDF::SetLeftRightRect(QRect &rectleft, QRect &rectright, QRect &rectTemp)
{
    if (rectleft.left() == 0)
        rectleft = rectTemp;
    else
    {
        if (rectTemp.left() > rectleft.left())
            rectright = rectTemp;
        else
        {
            rectright = rectleft;
            rectleft  = rectTemp;
        }
    }
}

bool ParseCWTJPDF::DeleteTextsReturn(QList<Poppler::TextBox *> &texts)
{
    for (size_t i=0; i<texts.count(); ++i)
    {
        delete texts.at(i);
    }
    return false;
}

QString ParseCWTJPDF::GetColonContent(QString &strLstText)
{
    QString strReturn;
    int nIndex = strLstText.indexOf(":");
    if (nIndex < 0)
        nIndex = strLstText.indexOf("：");

    if (nIndex < 0)
        strReturn = strLstText;
    else
        strReturn = strLstText.right(strLstText.length()-nIndex-1);

    return strReturn;
}

bool ParseCWTJPDF::GetZCFZB_Content(Poppler::Page *pdfPage, ZCFZB &zcfzb, QString &strError)
{
    int nPageWidth   = pdfPage->pageSize().width();  // 整个页面的宽度
    int nPageHeight  = pdfPage->pageSize().height(); // 整个页面的高度
    double dOriWidth = 595.0f;

    QString strLog, strTemp;

#ifdef QT_DEBUG // 调试状态会打印发票内容
    strLog.sprintf("【资产负债表】页面宽度：%d，页面高度：%d", nPageWidth, nPageHeight);
    WriteLog(strLog);
#endif

    QRect recthbzj, rectch, rectldzchj, rectgdzc, rectgdzcyj, rectgdzcljzj, rectgdzcjz, rectgdzcjzzb, rectgdzcje, rectgdzczmjz;
    QRect rectfldzchj, rectzchj, rectldfzhj, rectcqjk, rectyfzq, rectcqyfk, rectzxyfk, rectqtcqfz, rectcqfzhj, rectfldfzhj, rectfzhj;
    QRect rectsyzqyhj, rectfzhsyzqyhj;
    QRect rectqmleft, rectqmright, rectqcleft, rectqcright, rectfzhsyzqy, rectzc; // 标题的部分，资产和“负债和所有者权益（或股东权益）”
    QRect rectldzc, rectldfz, recthcleft, recthcright;
    QRect rectbzdw, rectbsrq, rectssq, rectdw; // 电子税局导出的，这里都是连接在一起的一个完整的句子
    bool bHaveHC = false;
    int nMaxBottom = 0;
    QList<Poppler::TextBox*> texts = pdfPage->textList();
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();

#ifdef QT_DEBUG
        if (!strText.isEmpty())
        {
            int nTextLength = strText.length();
            strLog = "【" + strText;
            strTemp.sprintf("】, %d, %d, %d, %d, length=%d", rectTemp.left(), rectTemp.top(), rectTemp.right(), rectTemp.bottom(), nTextLength);
            strLog += strTemp;
            WriteLog(strLog);
        }
#endif

        QStringList lstText;
        GetChineseStr(strText, lstText);

        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (strText.isEmpty() && lstText.isEmpty())
            continue;

        if (lstText.isEmpty())
            lstText.push_back(strText);

        int nIndex = 0;
        if (strText.right(2) == "公司") // 编制单位
        {
            nIndex = strText.indexOf(":");
            if (nIndex < 0)
                nIndex = strText.indexOf("：");

            if (nIndex < 0)
                zcfzb.strGS = strText;
            else
                zcfzb.strGS = strText.right(strText.length()-nIndex-1);
        }
        else if (strText.indexOf("报送日期")==0 || strText.indexOf("编制日期")==0)
            rectbsrq = rectTemp;
        else if (strText.indexOf("税款所属期")==0 || (strText.indexOf("20")==0&&rectTemp.top()<95))
            rectssq = rectTemp;
        else if (strText.right(1) == "元") // 单位：元
        {
            nIndex = strText.indexOf(":");
            if (nIndex < 0)
                nIndex = strText.indexOf("：");

            if (nIndex<0 )
                zcfzb.strDW = strText;
            else
                zcfzb.strDW = strText.right(strText.length()-nIndex-1);
        }

        if (rectTemp.bottom() > nMaxBottom)
            nMaxBottom = rectTemp.bottom();
        for (QString strLstText : lstText) // 多段中文拼接在一起的，也能够正常处理
        {
            if (strLstText.left(1)=="资" && rectTemp.left()<nPageWidth/2 && rectTemp.bottom()<nPageHeight/2 && strLstText.length()<=2)
                rectzc = rectTemp;
            else if (strLstText.indexOf("负债和所有者权益")==0 && rectTemp.top()<nPageHeight/2)
                rectfzhsyzqy = rectTemp;
            else if (strLstText.indexOf("期末")==0 || strLstText.indexOf("本期")==0 || strLstText.indexOf("年末")==0) // 除了叫“期末**”之外，AI说也可能叫“本期金额”、“年末余额”
            {
                if (rectqmleft.left() == 0)
                    rectqmleft = rectTemp;
                else
                {
                    if (rectTemp.left() > rectqmleft.left())
                        rectqmright = rectTemp;
                    else
                    {
                        rectqmright = rectqmleft;
                        rectqmleft  = rectTemp;
                    }
                }
            }
            else if (strLstText=="序号" || strLstText=="行次" || strLstText=="行号" || strLstText=="编号")
            {
                bHaveHC = true;
                if (recthcleft.left() == 0)
                    recthcleft = rectTemp;
                else
                {
                    if (rectTemp.left() > recthcleft.left())
                        recthcright = rectTemp;
                    else
                    {
                        recthcright = recthcleft;
                        recthcleft  = rectTemp;
                    }
                }
            }
            else if (strLstText.indexOf("编制单位") == 0)
                rectbzdw = rectTemp;
            else if (strLstText=="流动资产：" || strLstText=="流动资产:")
                rectldzc = rectTemp;
            else if (strLstText=="流动负债：" || strLstText=="流动负债:")
                rectldfz = rectTemp;
            else if (strLstText == "货币资金")
                recthbzj = rectTemp;
            else if (strLstText == "存货")
                rectch = rectTemp;
            else if (strLstText.indexOf("流动资产合计") == 0)
                rectldzchj = rectTemp;
            else if (strLstText == "固定资产")
                rectgdzc = rectTemp;
            else if (strLstText.contains("固定资产原价"))
                rectgdzcyj = rectTemp;
            else if (strLstText.contains("累计折旧"))
                rectgdzcljzj = rectTemp;
            else if (strLstText.contains("固定资产净值"))
                rectgdzcjz = rectTemp;
            else if (strLstText.contains("固定资产减值准备"))
                rectgdzcjzzb = rectTemp;
            else if (strLstText.contains("固定资产净额"))
                rectgdzcje = rectTemp;
            else if (strLstText.contains("固定资产账面价值"))
                rectgdzczmjz = rectTemp;
            else if (strLstText == "非流动资产合计")
                rectfldzchj = rectTemp;
            else if (strLstText=="资产合计" || strLstText=="资产总计")
                rectzchj = rectTemp;
            else if (strLstText == "流动负债合计")
                rectldfzhj = rectTemp;
            else if (strLstText == "长期借款")
                rectcqjk = rectTemp;
            else if (strLstText == "应付债券")
                rectyfzq = rectTemp;
            else if (strLstText == "长期应付款")
                rectcqyfk = rectTemp;
            else if (strLstText == "专项应付款")
                rectzxyfk = rectTemp;
            else if (strLstText == "其他长期负债")
                rectqtcqfz = rectTemp;
            else if (strLstText == "长期负债合计")
                rectcqfzhj = rectTemp;
            else if (strLstText == "非流动负债合计")
                rectfldfzhj = rectTemp;
            else if (strLstText == "负债合计")
                rectfzhj = rectTemp;
        }
    }

    if (rectcqfzhj.left() != 0)
        zcfzb.bUseFldfz = false; // 使用的是长期负债合计，而不是“非流动负债”

    if (rectqmleft.left()==0 || rectqmright.left()==0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "资产负债表未包含【期末】数据";
        return false;
    }

    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();

        QStringList lstText;
        GetChineseStr(strText, lstText);

        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (strText.isEmpty() && lstText.isEmpty())
            continue;

        if (lstText.isEmpty())
            lstText.push_back(strText);

        if (isInSameRow(rectTemp, rectssq))
        {
            QStringList lstDate;
            GetDateStr(strText, lstDate);
            if (lstDate.count() == 2)
            {
                if (lstDate.at(0) < lstDate.at(1))
                {
                    SetDate(lstDate.at(0), zcfzb.dateSSQStart);
                    SetDate(lstDate.at(1), zcfzb.dateSSQEnd);
                }
                else
                {
                    SetDate(lstDate.at(0), zcfzb.dateSSQEnd);
                    SetDate(lstDate.at(1), zcfzb.dateSSQStart);
                }
            }
            else if (lstDate.count() == 1)
            {
                if (zcfzb.dateSSQStart.isNull()) // 还未赋值
                    SetDate(lstDate.at(0), zcfzb.dateSSQStart);
                else
                {
                    QDate dateTemp;
                    SetDate(lstDate.at(0), dateTemp);
                    if (dateTemp > zcfzb.dateSSQStart)
                        zcfzb.dateSSQEnd = dateTemp;
                    else
                    {
                        zcfzb.dateSSQEnd = zcfzb.dateSSQStart;
                        zcfzb.dateSSQStart = dateTemp;
                    }
                }
            }
        }
        if (isInSameRow(rectTemp, rectbsrq))
        {
            QStringList lstDate;
            GetDateStr(strText, lstDate);
            if (lstDate.count() == 1)
                SetDate(lstDate.at(0), zcfzb.dateBSRQ);
        }

        for (QString strLstText : lstText) // 多段中文拼接在一起的，也能够正常处理
        {
            if (rectTemp.top()>rectbzdw.bottom() && rectTemp.bottom()<rectldzc.top()) // 是标题部分的内容
            {
                if (strLstText.left(1)=="资" || strLstText.left(1)=="行" || strLstText.left(1)=="编" || strLstText.left(1)=="序"
                        || strLstText.indexOf("负债和所有者")==0
                        || abs((rectTemp.left()+rectTemp.right())/2-(rectqmleft.left()+rectqmleft.right())/2)<10
                        || abs((rectTemp.left()+rectTemp.right())/2-(rectqmright.left()+rectqmright.right())/2)<10)
                    continue; // 把非期初的内容都过滤掉

                 if (rectTemp.left() < rectfzhsyzqy.left())
                     rectqcleft = rectTemp;
                 else if (rectTemp.left() > rectfzhsyzqy.right())
                     rectqcright = rectTemp;
            }

            if (strLstText.indexOf("所有者权益")==0 && nMaxBottom-rectTemp.top()<55)
                rectsyzqyhj = rectTemp;
            if (strLstText.indexOf("负债和所有者")==0 && nMaxBottom-rectTemp.top()<55)
                rectfzhsyzqyhj = rectTemp;
        }
    }

    if (zcfzb.dateSSQStart.month()==1 && zcfzb.dateSSQEnd.month()==12) // 就从报税起止日期来判断
        zcfzb.bNB = true;
    else
        zcfzb.bNB = false;

    if (rectqcleft.left()==0 || rectqcright.left()==0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "资产负债表未包含【期初】数据";
        return false;
    }

    int nSep = abs((rectqmleft.left()+rectqmleft.right())/2 - (rectqcleft.left()+rectqcleft.right())/2);
    if ((rectqcleft.left()+rectqcleft.right())/2-nSep/2 < rectqcleft.left())
        rectqcleft.setLeft((rectqcleft.left()+rectqcleft.right())/2-nSep/2);
    if ((rectqcleft.left()+rectqcleft.right())/2+nSep/2 > rectqcleft.right())
        rectqcleft.setRight((rectqcleft.left()+rectqcleft.right())/2+nSep/2);
    if ((rectqmleft.left()+rectqmleft.right())/2-nSep/2 < rectqmleft.left())
        rectqmleft.setLeft((rectqmleft.left()+rectqmleft.right())/2-nSep/2);
    if ((rectqmleft.left()+rectqmleft.right())/2+nSep/2 > rectqmleft.right())
        rectqmleft.setRight((rectqmleft.left()+rectqmleft.right())/2+nSep/2);
    if ((rectqcright.left()+rectqcright.right())/2-nSep/2 < rectqcright.left())
        rectqcright.setLeft((rectqcright.left()+rectqcright.right())/2-nSep/2);
    if ((rectqcright.left()+rectqcright.right())/2+nSep/2 > rectqcright.right())
        rectqcright.setRight((rectqcright.left()+rectqcright.right())/2+nSep/2);
    if ((rectqmright.left()+rectqmright.right())/2-nSep/2 < rectqmright.left())
        rectqmright.setLeft((rectqmright.left()+rectqmright.right())/2-nSep/2);
    if ((rectqmright.left()+rectqmright.right())/2+nSep/2 > rectqmright.right())
        rectqmright.setRight((rectqmright.left()+rectqmright.right())/2+nSep/2);

    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();

        QStringList lstText;
        GetNumberStr(strText, lstText);

        strText = strText.remove(QRegExp("\\s"));
        strText = FullWidthToHalfWidth(strText);
        if (strText.isEmpty())
            continue;

        if (rectTemp.top()>rectbzdw.bottom() && rectTemp.bottom()<rectldzc.top()) // 是标题里面的内容
        {
            if (abs((rectTemp.left()+rectTemp.right())/2 - (rectqcleft.left()+rectqcleft.right())/2) <= nSep/3)
                zcfzb.strQCName += strText;
            if (abs((rectTemp.left()+rectTemp.right())/2 - (rectqmleft.left()+rectqmleft.right())/2) <= nSep/3)
                zcfzb.strQMName += strText;
        }

        if (lstText.isEmpty())
        {
            QString strLeft1 = strText.left(1);
            if (isDigitStr(strLeft1) || strLeft1=="-")
                lstText.push_back(strText);
        }

        if (lstText.isEmpty()) // 中间没有数字
            continue;

        for (QString strLstText : lstText)
        {
            strLstText.remove(',');
            strLstText.remove('，');
            if (rectTemp.left() < rectldfz.left()) // 是左边的资产
            {
                GetZCFZB_Item(rectTemp, recthbzj, rectqcleft, rectqmleft, zcfzb.dhbzj_qc, zcfzb.dhbzj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectch, rectqcleft, rectqmleft, zcfzb.dch_qc, zcfzb.dch_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectldzchj, rectqcleft, rectqmleft, zcfzb.dldzchj_qc, zcfzb.dldzchj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzc, rectqcleft, rectqmleft, zcfzb.dgdzc_qc, zcfzb.dgdzc_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzcyj, rectqcleft, rectqmleft, zcfzb.dgdzcyj_qc, zcfzb.dgdzcyj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzcljzj, rectqcleft, rectqmleft, zcfzb.dgdzcljzj_qc, zcfzb.dgdzcljzj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzcjz, rectqcleft, rectqmleft, zcfzb.dgdzcjz_qc, zcfzb.dgdzcjz_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzcjzzb, rectqcleft, rectqmleft, zcfzb.dgdzcjzzb_qc, zcfzb.dgdzcjzzb_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzcje, rectqcleft, rectqmleft, zcfzb.dgdzcje_qc, zcfzb.dgdzcje_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectgdzczmjz, rectqcleft, rectqmleft, zcfzb.dgdzczmjz_qc, zcfzb.dgdzczmjz_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectfldzchj, rectqcleft, rectqmleft, zcfzb.dfldzchj_qc, zcfzb.dfldzchj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectzchj, rectqcleft, rectqmleft, zcfzb.dzchj_qc, zcfzb.dzchj_qm, strLstText);
            }
            else // 是右边的负债和所有者权益
            {
                GetZCFZB_Item(rectTemp, rectldfzhj, rectqcright, rectqmright, zcfzb.dldfzhj_qc, zcfzb.dldfzhj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectcqjk, rectqcright, rectqmright, zcfzb.dcqjk_qc, zcfzb.dcqjk_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectyfzq, rectqcright, rectqmright, zcfzb.dyfzq_qc, zcfzb.dyfzq_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectcqyfk, rectqcright, rectqmright, zcfzb.dcqyfk_qc, zcfzb.dcqyfk_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectzxyfk, rectqcright, rectqmright, zcfzb.dzxyfk_qc, zcfzb.dzxyfk_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectqtcqfz, rectqcright, rectqmright, zcfzb.dqtcqfz_qc, zcfzb.dqtcqfz_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectcqfzhj, rectqcright, rectqmright, zcfzb.dcqfzhj_qc, zcfzb.dcqfzhj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectfldfzhj, rectqcright, rectqmright, zcfzb.dfldfzhj_qc, zcfzb.dfldfzhj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectfzhj, rectqcright, rectqmright, zcfzb.dfzhj_qc, zcfzb.dfzhj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectsyzqyhj, rectqcright, rectqmright, zcfzb.dsyzqyhj_qc, zcfzb.dsyzqyhj_qm, strLstText);
                GetZCFZB_Item(rectTemp, rectzchj, rectqcright, rectqmright, zcfzb.dfzhsyzqyhj_qc, zcfzb.dfzhsyzqyhj_qm, strLstText);
            }
        }
    }

    if (zcfzb.dzchj_qc!=0.0f && qFuzzyCompare(zcfzb.dfldzchj_qc, 0.0f) && !qFuzzyCompare(zcfzb.dldzchj_qc, 0.0f))
        zcfzb.dfldzchj_qc = zcfzb.dzchj_qc - zcfzb.dldzchj_qc;
    if (zcfzb.dzchj_qm!=0.0f && qFuzzyCompare(zcfzb.dfldzchj_qm, 0.0f) && !qFuzzyCompare(zcfzb.dldzchj_qm, 0.0f))
        zcfzb.dfldzchj_qm = zcfzb.dzchj_qm - zcfzb.dldzchj_qm;

    for (int i=0; i<texts.count(); ++i)
    {
        delete texts.at(i);
    }
    return true;
}

void ParseCWTJPDF::GetZCFZB_Item(QRect &rectTemp, QRect &rectItem, QRect &rectqc, QRect &rectqm, double &dqc, double &dqm, QString& strText)
{
    if (isInSameRow(rectTemp, rectItem))
    {
        if (rectqc.left() < rectqm.left()) // 期初在期末左侧
        {
            if (rectTemp.left()<=rectqc.right() && rectTemp.left()>=rectqc.left())
                dqc = strText.toDouble();
            else if (rectTemp.left() >= rectqm.left())
                dqm = strText.toDouble();
        }
        else // 期初在期末右侧
        {
            if (rectTemp.left()<=rectqm.right() && rectTemp.left()>=rectqm.left())
                dqm = strText.toDouble();
            else if (rectTemp.left() >= rectqc.left())
                dqc = strText.toDouble();
        }
    }
}

bool ParseCWTJPDF::isInSameRow(QRect &rc1, QRect &rc2)
{
    if (abs((rc1.bottom()+rc1.top())/2 - (rc2.bottom()+rc2.top())/2) < 7) // 以前是小于4，陶良升于2026-08-04改为7
        return true;
    else
        return false;
}

// 利润表就没出现像不同地区的字段连接在一起的问题了
bool ParseCWTJPDF::GetLRB_Content(Poppler::Page *pdfPage, LRB &lrb, QString &strError)
{
    int nPageWidth   = pdfPage->pageSize().width();  // 整个页面的宽度
    int nPageHeight  = pdfPage->pageSize().height(); // 整个页面的高度
    double dOriWidth = 595.0f;

    QString strLog, strTemp;

#ifdef QT_DEBUG // 调试状态会打印发票内容
    strLog.sprintf("【利润表】页面宽度：%d，页面高度：%d", nPageWidth, nPageHeight);
    WriteLog(strLog);
#endif

    QRect rectyysr, rectyycb, rectsjjfj, rectxsfy, rectglfy, rectyffy, rectcwfy, rectlxfy, recttzsy, rectyylr, rectlrze, rectjlr;
    QRect rectqtsy, rectjcktqsy, rectgyjzbdsy, rectxyjzss, rectzcjzss, rectzcczsy, rectyywsr, rectyywzc, rectsdsfy, rectywzdf, rectlxsr, rectcswhjss;
    QRect rectbqlj, rectxm, rectsqlj, recthc;
    QRect rectbzdw, rectbsrq, rectssq; // 电子税局导出的，这里都是连接在一起的一个完整的句子
    QList<Poppler::TextBox*> texts = pdfPage->textList();
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        strText         = strText.remove(QRegExp("\\s")); // 去除所有空格

        if (strText.isEmpty())
            continue;

        strText = FullWidthToHalfWidth(strText);

#ifdef QT_DEBUG
        /*int nTextLength = strText.length();
        strLog = "【" + strText;
        strTemp.sprintf("】, %d, %d, %d, %d, length=%d", rectTemp.left(), rectTemp.top(), rectTemp.right(), rectTemp.bottom(), nTextLength);
        strLog += strTemp;
        WriteLog(strLog);*/
#endif

        int nIndex = 0;
        if (strText.right(2) == "公司") // 编制单位
        {
            lrb.strGS = GetColonContent(strText);
            rectbzdw  = rectTemp;
        }
        else if (strText.indexOf("报送日期")==0 || strText.indexOf("编制日期")==0)
            rectbsrq = rectTemp;
        else if (strText.indexOf("税款所属")==0 || (strText.indexOf("20")==0&&rectTemp.top()<95))
            rectssq = rectTemp;
        else if (strText.right(1) == "元") // 单位：元
        {
            nIndex = strText.indexOf(":");
            if (nIndex < 0)
                nIndex = strText.indexOf("：");

            if (nIndex<0 )
                lrb.strDW = strText;
            else
                lrb.strDW = strText.right(strText.length()-nIndex-1);
        }
        else if (strText.indexOf(":")>=0 || strText.indexOf("：")>=0)
        {
            int nColonIndex = strText.indexOf(":");
            if (nColonIndex < 0)
                nColonIndex = strText.indexOf("：");
            strTemp = strText.right(strText.length()-nColonIndex-1);
            if (!strTemp.isEmpty())
            {
                if (!(CityDataManager::getInstance()->matchCity(strTemp).isEmpty()))
                {
                    rectbzdw  = rectTemp;
                    lrb.strGS = strTemp;
                }
            }
        }
        else if (!(CityDataManager::getInstance()->matchCity(strText).isEmpty()))
        {
            rectbzdw  = rectTemp;
            lrb.strGS = strText;
        }

        if (strText.indexOf("营业收入") >= 0)
            rectyysr = rectTemp;
        else if (strText.indexOf("营业成本") >= 0)
            rectyycb = rectTemp;
        else if (strText.indexOf("税金及附加") >= 0)
            rectsjjfj = rectTemp;
        else if (strText.indexOf("城市维护建设税") >= 0)
        {
            rectcswhjss = rectTemp;
            lrb.bHaveCSWHJSS = true;
        }
        else if (strText.indexOf("销售费用")>=0 || strText.indexOf("营业费用")>=0)
            rectxsfy = rectTemp;
        else if (strText.indexOf("管理费用") >= 0)
            rectglfy = rectTemp;
        else if (strText.indexOf("业务招待费") >= 0)
            rectywzdf = rectTemp;
        else if (strText.indexOf("研发费用")>=0 || strText.indexOf("研究费用")>=0)
            rectyffy = rectTemp;
        else if (strText.indexOf("财务费用") >= 0)
            rectcwfy = rectTemp;
        else if (strText.indexOf("利息费用") >= 0)
            rectlxfy = rectTemp;
        else if (strText.indexOf("利息收入") >= 0)
            rectlxsr = rectTemp;
        else if (strText.indexOf("投资收益")>=0 && strText.indexOf("企业")<0) // 有可能出现这样的科目：其中：对联营企业和合营企业的投资收益
            recttzsy = rectTemp;
        else if (strText.indexOf("其他收益") >= 0)
            rectqtsy = rectTemp;
        else if (strText.indexOf("净敞口套期收益") >= 0)
            rectjcktqsy = rectTemp;
        else if (strText.indexOf("公允价值变动收益") >= 0)
            rectgyjzbdsy = rectTemp;
        else if (strText.indexOf("信用减值损失") >= 0)
            rectxyjzss = rectTemp;
        else if (strText.indexOf("资产减值损失") >= 0)
            rectzcjzss = rectTemp;
        else if (strText.indexOf("资产处置收益") >= 0)
            rectzcczsy = rectTemp;
        else if (strText.indexOf("营业利润") >= 0)
            rectyylr = rectTemp;
        else if (strText.indexOf("营业外收入") >= 0)
            rectyywsr = rectTemp;
        else if (strText.indexOf("营业外支出") >= 0)
            rectyywzc = rectTemp;
        else if (strText.indexOf("利润总额") >= 0)
            rectlrze = rectTemp;
        else if (strText.indexOf("所得税费用")>=0 || strText.right(3)=="所得税")
            rectsdsfy = rectTemp;
        else if (strText.indexOf("净利润")>=0 && strText.indexOf("经营")<0) // 有可能出现这样的科目： （一）持续经营净利润（净亏损以“-”号填列）
            rectjlr = rectTemp;
    }

    if (rectlrze.left()!=0 && rectjlr.left()!=0 && rectlrze.top()>rectjlr.top())
    {
        for (size_t i=0; i<texts.count(); ++i)
        {
            QString strText = texts.at(i)->text();
            QRect rectTemp  = texts.at(i)->boundingBox().toRect();
            strText         = strText.remove(QRegExp("\\s")); // 去除所有空格

            if (strText.isEmpty())
                continue;

            strText = FullWidthToHalfWidth(strText);

            if (strText.indexOf("利润总额")>=0 && rectTemp.top()<rectjlr.top())
            {
                rectlrze = rectTemp;
                break;
            }
        }
    }

    if (rectyysr.left()==0 || rectyycb.left()==0)
    {
        for (size_t i=0; i<texts.count(); ++i)
        {
            QString strText = texts.at(i)->text();
            QRect rectTemp  = texts.at(i)->boundingBox().toRect();
            strText         = strText.remove(QRegExp("\\s")); // 去除所有空格

            if (strText.isEmpty())
                continue;

            strText = FullWidthToHalfWidth(strText);

            if (strText.indexOf("主营业务收入") >= 0)
                rectyysr = rectTemp;
            else if (strText.indexOf("主营业务成本") >= 0)
                rectyycb = rectTemp;

            if (rectyysr.left()!=0 && rectyycb.left()!=0)
                break;
        }
    }

    if (rectyysr.left() == 0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "利润表中未包含营业收入";
        return false;
    }
    if (rectyycb.left() == 0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "利润表中未包含营业成本";
        return false;
    }

    QList<Poppler::TextBox*> lstTitle;
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        strText         = strText.remove(QRegExp("\\s")); // 去除所有空格

        if (strText.isEmpty())
            continue;

        strText = FullWidthToHalfWidth(strText);

        if (rectTemp.top()>rectbzdw.bottom() && rectTemp.bottom()<rectyysr.top())
        {
            /*if (strText.indexOf("本年累计")>=0 || strText.indexOf("本年")>=0 || strText.indexOf("本期")>=0 || strText.indexOf("本次")>=0)
                rectbqlj = rectTemp;
            else
            if (strText.indexOf("项") == 0)
                rectxm = rectTemp;
            else if (strText.indexOf("行") == 0)
                recthc = rectTemp;
            else
                rectsqlj = rectTemp;*/
            lstTitle.push_back(texts.at(i));
        }

        if (isInSameRow(rectTemp, rectssq))
        {
            QStringList lstDate;
            GetDateStr(strText, lstDate);
            if (lstDate.count() == 2)
            {
                if (lstDate.at(0) < lstDate.at(1))
                {
                    SetDate(lstDate.at(0), lrb.dateSSQStart);
                    SetDate(lstDate.at(1), lrb.dateSSQEnd);
                }
                else
                {
                    SetDate(lstDate.at(0), lrb.dateSSQEnd);
                    SetDate(lstDate.at(1), lrb.dateSSQStart);
                }
            }
            else if (lstDate.count() == 1)
            {
                if (lrb.dateSSQStart.isNull()) // 还未赋值
                    SetDate(lstDate.at(0), lrb.dateSSQStart);
                else
                {
                    QDate dateTemp;
                    SetDate(lstDate.at(0), dateTemp);
                    if (dateTemp > lrb.dateSSQStart)
                        lrb.dateSSQEnd = dateTemp;
                    else
                    {
                        lrb.dateSSQEnd   = lrb.dateSSQStart;
                        lrb.dateSSQStart = dateTemp;
                    }
                }
            }
        }
        if (isInSameRow(rectTemp, rectbsrq))
        {
            QStringList lstDate;
            GetDateStr(strText, lstDate);
            if (lstDate.count() == 1)
                SetDate(lstDate.at(0), lrb.dateBSRQ);
        }
    }

    if (!lrb.dateSSQStart.isNull() && lrb.dateSSQEnd.isNull())
        lrb.dateSSQEnd = lrb.dateSSQStart;
    else if (lrb.dateSSQStart.isNull() && !lrb.dateSSQEnd.isNull())
        lrb.dateSSQStart = lrb.dateSSQEnd;

    if (lrb.dateSSQStart.isNull() || lrb.dateSSQEnd.isNull())
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "利润表中未解析出税款所属期起止";
        return false;
    }

    if (lrb.dateSSQStart.month()==1 && lrb.dateSSQEnd.month()==12) // 注意年报当中也有可能出现月报的情况，比如是当年刚成立的公司，那么可能出现的是“本月数”和“全年累计数”
        lrb.bNB = true;
    else // 月报、季报中也可能出现：比如第一季度的季报，就是“本期金额”和“上期金额”的情况
        lrb.bNB = false;

    for (size_t i=0; i<lstTitle.count(); ++i) // 这些都是标题
    {
        QString strText = lstTitle.at(i)->text();
        QRect rectTemp  = lstTitle.at(i)->boundingBox().toRect();
        strText         = strText.remove(QRegExp("\\s")); // 去除所有空格
        strText         = FullWidthToHalfWidth(strText);

        if (strText.indexOf("序号")>=0 || strText.indexOf("行次")>=0 || strText.indexOf("行号")>=0 || strText.indexOf("编号")>=0)
            recthc = rectTemp;
        else if (strText.indexOf("项目")>=0 || strText.indexOf("科目")>=0)
            rectxm = rectTemp;
        else
        {
            // 要确定是月报还是年报
            // 月报已知的有：“本月数”和“本年累计数”、“本月金额”和“本年累计金额”、“本期金额”和“本年累计金额”，AI说还有“本月发生额”、“当月金额”、“本期数” 以及 “上月金额”、“上季度金额”、“上期”
            // 年报已知的有：“本年累计金额”和“上年金额”、“本期金额”和“上期金额”，AI说还有“本年金额”、“本年累计数”、“全年合计” 以及 “上年度金额”、“去年同期金额”、同期金额（上年）、上年同期金额、“去年合计”
            if (lrb.bNB) // 注意一个新成立的公司，年报中也可能出现“本月数”和“本年累计数”的情况，但这两个值是相同的
            {
                if (strText.indexOf("本年")==0 || strText.indexOf("本期")==0 || strText.indexOf("全年")==0)
                {
                    rectbqlj = rectTemp;
                    lrb.strBQName = strText;
                }
                else
                {
                    rectsqlj = rectTemp;
                    lrb.strSQName = strText;
                }

                if (rectbqlj.left()!=0 && rectsqlj.left()!=0
                        && (lrb.strSQName.indexOf("本月")>=0||lrb.strSQName.indexOf("本期")>=0||lrb.strSQName.indexOf("当月")>=0
                            || lrb.strSQName.indexOf("本次")>=0 || lrb.strSQName.indexOf("当季")>=0 || lrb.strSQName.indexOf("本季")>=0)
                        && lrb.strBQName.indexOf("累计")>=0) // 本期和上期都找到了，但是有特殊情况
                {
                    QString strNBTem = lrb.strBQName;
                    QRect rectNBTemp = rectbqlj;
                    lrb.strBQName = lrb.strSQName;
                    rectbqlj = rectsqlj;
                    lrb.strSQName = strNBTem;
                    rectsqlj = rectNBTemp;
                    lrb.bSQIsBNLJ = true;
                }
            }
            else // 月报或者季报的情况，一般都是当期的数据+全年累计的情况
            {
                if (strText.indexOf("本月")==0 || strText.indexOf("本期")==0 || strText.indexOf("当月")==0
                        || strText.indexOf("本次")==0 || strText.indexOf("当季")==0 || strText.indexOf("本季")==0)
                {
                    rectbqlj = rectTemp; // 本期还是本期的数据
                    lrb.strBQName = strText;
                }
                else
                {
                    rectsqlj = rectTemp; // 上期就是全年的累计数据了
                    lrb.strSQName = strText;

                    if (strText.indexOf("累计")>=0 || strText.indexOf("合计")>=0)
                        lrb.bSQIsBNLJ = true;
                }
            }
        }
    }

    if (rectbqlj.left() == 0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "利润表中未包含本期金额列";
        return false;
    }
    if (rectxm.left() == 0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "利润表中未包含项目列";
        return false;
    }
    if (rectsqlj.left() == 0)
    {
        for (int i=0; i<texts.count(); ++i)
        {
            delete texts.at(i);
        }
        strError = "利润表中未包含上期金额或本年累计金额列";
        return false;
    }

    if (recthc.left()!=0 && recthc.right()>rectxm.right() && recthc.right()<rectbqlj.left() && recthc.right()<rectsqlj.left())
        rectxm.setRight(recthc.right());

    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        strText         = strText.remove(QRegExp("\\s")); // 去除所有空格

        if (strText.isEmpty())
            continue;

        strText = FullWidthToHalfWidth(strText);
        QString strOne = strText.left(1);
        if (!isDigitStr(strOne) && strOne!="-")
            continue;

        strText.remove(",");
        strText.remove("，");
        GetLRB_Item(rectTemp, rectyysr, rectbqlj, rectsqlj, rectxm, lrb.dyysr_bq, strText);
        GetLRB_Item(rectTemp, rectyycb, rectbqlj, rectsqlj, rectxm, lrb.dyycb_bq, strText);
        GetLRB_Item(rectTemp, rectsjjfj, rectbqlj, rectsqlj, rectxm, lrb.dsjjfj_bq, strText);
        GetLRB_Item(rectTemp, rectcswhjss, rectbqlj, rectsqlj, rectxm, lrb.dcswhjss_bq, strText);
        GetLRB_Item(rectTemp, rectxsfy, rectbqlj, rectsqlj, rectxm, lrb.dxsfy_bq, strText);
        GetLRB_Item(rectTemp, rectglfy, rectbqlj, rectsqlj, rectxm, lrb.dglfy_bq, strText);
        GetLRB_Item(rectTemp, rectywzdf, rectbqlj, rectsqlj, rectxm, lrb.dywzdf_bq, strText);
        GetLRB_Item(rectTemp, rectyffy, rectbqlj, rectsqlj, rectxm, lrb.dyffy_bq, strText);
        GetLRB_Item(rectTemp, rectcwfy, rectbqlj, rectsqlj, rectxm, lrb.dcwfy_bq, strText);
        GetLRB_Item(rectTemp, rectlxfy, rectbqlj, rectsqlj, rectxm, lrb.dlxfy_bq, strText);
        GetLRB_Item(rectTemp, rectlxsr, rectbqlj, rectsqlj, rectxm, lrb.dlxsr_bq, strText);
        GetLRB_Item(rectTemp, recttzsy, rectbqlj, rectsqlj, rectxm, lrb.dtzsy_bq, strText);
        GetLRB_Item(rectTemp, rectqtsy, rectbqlj, rectsqlj, rectxm, lrb.dqtsy_bq, strText);
        GetLRB_Item(rectTemp, rectjcktqsy, rectbqlj, rectsqlj, rectxm, lrb.djcktqsy_bq, strText);
        GetLRB_Item(rectTemp, rectgyjzbdsy, rectbqlj, rectsqlj, rectxm, lrb.dgyjzbdsy_bq, strText);
        GetLRB_Item(rectTemp, rectxyjzss, rectbqlj, rectsqlj, rectxm, lrb.dxyjzss_bq, strText);
        GetLRB_Item(rectTemp, rectzcjzss, rectbqlj, rectsqlj, rectxm, lrb.dzcjzss_bq, strText);
        GetLRB_Item(rectTemp, rectzcczsy, rectbqlj, rectsqlj, rectxm, lrb.dzcczsy_bq, strText);
        GetLRB_Item(rectTemp, rectyylr, rectbqlj, rectsqlj, rectxm, lrb.dyylr_bq, strText);
        GetLRB_Item(rectTemp, rectyywsr, rectbqlj, rectsqlj, rectxm, lrb.dyywsr_bq, strText);
        GetLRB_Item(rectTemp, rectyywzc, rectbqlj, rectsqlj, rectxm, lrb.dyywzc_bq, strText);
        GetLRB_Item(rectTemp, rectlrze, rectbqlj, rectsqlj, rectxm, lrb.dlrze_bq, strText);
        GetLRB_Item(rectTemp, rectsdsfy, rectbqlj, rectsqlj, rectxm, lrb.dsdsfy_bq, strText);
        GetLRB_Item(rectTemp, rectjlr, rectbqlj, rectsqlj, rectxm, lrb.djlr_bq, strText);

        GetLRB_Item(rectTemp, rectyysr, rectbqlj, rectsqlj, rectxm, lrb.dyysr_sq, strText, false);
        GetLRB_Item(rectTemp, rectyycb, rectbqlj, rectsqlj, rectxm, lrb.dyycb_sq, strText, false);
        GetLRB_Item(rectTemp, rectsjjfj, rectbqlj, rectsqlj, rectxm, lrb.dsjjfj_sq, strText, false);
        GetLRB_Item(rectTemp, rectcswhjss, rectbqlj, rectsqlj, rectxm, lrb.dcswhjss_sq, strText, false);
        GetLRB_Item(rectTemp, rectxsfy, rectbqlj, rectsqlj, rectxm, lrb.dxsfy_sq, strText, false);
        GetLRB_Item(rectTemp, rectglfy, rectbqlj, rectsqlj, rectxm, lrb.dglfy_sq, strText, false);
        GetLRB_Item(rectTemp, rectywzdf, rectbqlj, rectsqlj, rectxm, lrb.dywzdf_sq, strText, false);
        GetLRB_Item(rectTemp, rectyffy, rectbqlj, rectsqlj, rectxm, lrb.dyffy_sq, strText, false);
        GetLRB_Item(rectTemp, rectcwfy, rectbqlj, rectsqlj, rectxm, lrb.dcwfy_sq, strText, false);
        GetLRB_Item(rectTemp, rectlxfy, rectbqlj, rectsqlj, rectxm, lrb.dlxfy_sq, strText, false);
        GetLRB_Item(rectTemp, rectlxsr, rectbqlj, rectsqlj, rectxm, lrb.dlxsr_sq, strText, false);
        GetLRB_Item(rectTemp, recttzsy, rectbqlj, rectsqlj, rectxm, lrb.dtzsy_sq, strText, false);
        GetLRB_Item(rectTemp, rectqtsy, rectbqlj, rectsqlj, rectxm, lrb.dqtsy_sq, strText, false);
        GetLRB_Item(rectTemp, rectjcktqsy, rectbqlj, rectsqlj, rectxm, lrb.djcktqsy_sq, strText, false);
        GetLRB_Item(rectTemp, rectgyjzbdsy, rectbqlj, rectsqlj, rectxm, lrb.dgyjzbdsy_sq, strText, false);
        GetLRB_Item(rectTemp, rectxyjzss, rectbqlj, rectsqlj, rectxm, lrb.dxyjzss_sq, strText, false);
        GetLRB_Item(rectTemp, rectzcjzss, rectbqlj, rectsqlj, rectxm, lrb.dzcjzss_sq, strText, false);
        GetLRB_Item(rectTemp, rectzcczsy, rectbqlj, rectsqlj, rectxm, lrb.dzcczsy_sq, strText, false);
        GetLRB_Item(rectTemp, rectyylr, rectbqlj, rectsqlj, rectxm, lrb.dyylr_sq, strText, false);
        GetLRB_Item(rectTemp, rectyywsr, rectbqlj, rectsqlj, rectxm, lrb.dyywsr_sq, strText, false);
        GetLRB_Item(rectTemp, rectyywzc, rectbqlj, rectsqlj, rectxm, lrb.dyywzc_sq, strText, false);
        GetLRB_Item(rectTemp, rectlrze, rectbqlj, rectsqlj, rectxm, lrb.dlrze_sq, strText, false);
        GetLRB_Item(rectTemp, rectsdsfy, rectbqlj, rectsqlj, rectxm, lrb.dsdsfy_sq, strText, false);
        GetLRB_Item(rectTemp, rectjlr, rectbqlj, rectsqlj, rectxm, lrb.djlr_sq, strText, false);
    }

    for (int i=0; i<texts.count(); ++i)
    {
        delete texts.at(i);
    }

    return true;
}

void ParseCWTJPDF::GetLRB_Item(QRect &rectTemp, QRect &rectItem, QRect &rectbqlj, QRect &rectsqlj, QRect& rectxm, double &dvalue, QString &strText, bool bBQ/*=true*/)
{
    // 陶良升于2026-08-04，在比较条件的最后加上了-2
    if (bBQ)
    {
        if (rectbqlj.left() < rectsqlj.left()) // 本期在左侧
        {
            if (isInSameRow(rectTemp, rectItem))
            {
                if (rectTemp.right()<rectsqlj.left() && rectTemp.left()>rectxm.right() && (rectTemp.left()+rectTemp.right())/2>=(rectbqlj.left()+rectbqlj.right())/2-2)
                    dvalue = strText.toDouble();
            }
        }
        else // 本期在右侧
        {
            if (isInSameRow(rectTemp, rectItem))
            {
                if (rectTemp.left()>rectsqlj.right() && (rectTemp.left()+rectTemp.right())/2>=(rectbqlj.left()+rectbqlj.right())/2-2)
                    dvalue = strText.toDouble();
            }
        }
    }
    else // 要得到上年的金额
    {
        if (rectbqlj.left() < rectsqlj.left()) // 本期在左侧
        {
            if (isInSameRow(rectTemp, rectItem))
            {
                if (rectTemp.left()>rectbqlj.right() && (rectTemp.left()+rectTemp.right())/2>=(rectsqlj.left()+rectsqlj.right())/2-2)
                    dvalue = strText.toDouble();
            }
        }
        else // 本期在右侧
        {
            if (isInSameRow(rectTemp, rectItem))
            {
                if (rectTemp.right()<rectbqlj.left() && rectTemp.left()>rectxm.right() && (rectTemp.left()+rectTemp.right())/2>=(rectsqlj.left()+rectsqlj.right())/2-2)
                    dvalue = strText.toDouble();
            }
        }
    }
}

void ParseCWTJPDF::GetChineseStrHaveSpace(QString &strText, QStringList &lstText)
{
    QString strValue = strText;
    int nIndex = strValue.indexOf(QChar(0x00A0)); // 有些是用0x00A0间隔的，而有些根本就没间隔
    QString strChineseText;
    if (nIndex >= 0)
    {
        QString strLeft1;
        while (nIndex >= 0)
        {
            QString strLeft = strValue.left(nIndex);
            if (!strLeft.isEmpty())
            {
                strLeft1 = strLeft.left(1);
                if (!isDigitStr(strLeft1) && strLeft1!="-")
                    lstText.push_back(strLeft);
            }
            strValue = strValue.right(strValue.length()-nIndex-1);
            strChineseText += QChar(0x00A0);
            nIndex   = strValue.indexOf(QChar(0x00A0));
        }
        if (!strValue.isEmpty())
        {
            strLeft1 = strValue.left(1);
            if (!isDigitStr(strLeft1) && strLeft1!="-")
            {
                strValue = strChineseText + strValue;
                lstText.push_back(strValue);
            }
        }
    }
    else // 还要考虑没有间隔符，直接相连的情况
    {
        QString strLeft, strOne;
        for (int i=0; i<strValue.length(); ++i)
        {
            strOne = strValue.mid(i, 1);
            if (!isDigitStr(strOne) && strOne!="," && strOne!="，" && strOne!="." && strOne!="-")
                strLeft += strOne;
            else // 是数字的情况
            {
                if (!strLeft.isEmpty())
                {
                    lstText.push_back(strLeft);
                    strLeft.clear();
                }
            }
        }
        if (!strLeft.isEmpty())
        {
            lstText.push_back(strLeft);
            strLeft.clear();
        }
    }
}

void ParseCWTJPDF::GetChineseStr(QString &strText, QStringList& lstText)
{
    QString strValue = strText;
    int nIndex = strValue.indexOf(QChar(0x00A0)); // 有些是用0x00A0间隔的，而有些根本就没间隔
    if (nIndex >= 0)
    {
        QString strLeft1;
        while (nIndex >= 0)
        {
            QString strLeft = strValue.left(nIndex);
            if (!strLeft.isEmpty())
            {
                strLeft1 = strLeft.left(1);
                if (!isDigitStr(strLeft1) && strLeft1!="-")
                {
                    strLeft = strLeft.remove(QRegExp("\\s"));
                    strLeft = FullWidthToHalfWidth(strLeft);
                    lstText.push_back(strLeft);
                }
            }
            strValue = strValue.right(strValue.length()-nIndex-1);
            nIndex   = strValue.indexOf(QChar(0x00A0));
        }
        if (!strValue.isEmpty())
        {
            strLeft1 = strValue.left(1);
            if (!isDigitStr(strLeft1) && strLeft1!="-")
            {
                strValue = strValue.remove(QRegExp("\\s"));
                strValue = FullWidthToHalfWidth(strValue);
                lstText.push_back(strValue);
            }
        }
    }
    else // 还要考虑没有间隔符，直接相连的情况
    {
        QString strLeft, strOne;
        for (int i=0; i<strValue.length(); ++i)
        {
            strOne = strValue.mid(i, 1);
            if (!isDigitStr(strOne) && strOne!="," && strOne!="，" && strOne!="." && strOne!="-")
                strLeft += strOne;
            else // 是数字的情况
            {
                if (!strLeft.isEmpty())
                {
                    strLeft = strLeft.remove(QRegExp("\\s"));
                    strLeft = FullWidthToHalfWidth(strLeft);
                    lstText.push_back(strLeft);
                    strLeft.clear();
                }
            }
        }
        if (!strLeft.isEmpty())
        {
            strLeft = strLeft.remove(QRegExp("\\s"));
            strLeft = FullWidthToHalfWidth(strLeft);
            lstText.push_back(strLeft);
            strLeft.clear();
        }
    }
}

void ParseCWTJPDF::GetNumberStr(QString &strText, QStringList &lstText)
{
    QString strValue = strText;
    int nIndex = strValue.indexOf(QChar(0x00A0)); // 有些是用0x00A0间隔的，而有些根本就没间隔
    if (nIndex >= 0)
    {
        QString strLeft1;
        while (nIndex >= 0)
        {
            QString strLeft = strValue.left(nIndex);
            if (!strLeft.isEmpty())
            {
                strLeft1 = strLeft.left(1);
                if (isDigitStr(strLeft1) || strLeft1=="-")
                {
                    strLeft = strLeft.remove(QRegExp("\\s"));
                    strLeft = FullWidthToHalfWidth(strLeft);
                    lstText.push_back(strLeft);
                }
            }
            strValue = strValue.right(strValue.length()-nIndex-1);
            nIndex   = strValue.indexOf(QChar(0x00A0));
        }
        if (!strValue.isEmpty())
        {
            strLeft1 = strValue.left(1);
            if (isDigitStr(strLeft1) || strLeft1=="-")
            {
                strValue = strValue.remove(QRegExp("\\s"));
                strValue = FullWidthToHalfWidth(strValue);
                lstText.push_back(strValue);
            }
        }
    }
    else // 还要考虑没有间隔符，直接相连的情况
    {
        QString strLeft, strOne;
        for (int i=0; i<strValue.length(); ++i)
        {
            strOne = strValue.mid(i, 1);
            if (isDigitStr(strOne) || strOne=="," || strOne=="，" || strOne=="." || strOne=="-") // 是数字的情况
                strLeft += strOne;
            else // 不是数字
            {
                if (!strLeft.isEmpty())
                {
                    strLeft = strLeft.remove(QRegExp("\\s"));
                    strLeft = FullWidthToHalfWidth(strLeft);
                    lstText.push_back(strLeft);
                    strLeft.clear();
                }
            }
        }
        if (!strLeft.isEmpty())
        {
            strLeft = strLeft.remove(QRegExp("\\s"));
            strLeft = FullWidthToHalfWidth(strLeft);
            lstText.push_back(strLeft);
            strLeft.clear();
        }
    }
}

void ParseCWTJPDF::GetDateStr(QString &strText, QStringList &lstText)
{
    QString strValue = strText;
    QString strLeft, strOne;
    for (int i=0; i<strValue.length(); ++i)
    {
        strOne = strValue.mid(i, 1);
        if (isDigitStr(strOne) || strOne=="-" || strOne=="年" || strOne=="月" || strOne=="日") // 是数字或-的情况，陶良升于2026-03-23修改，兼容记账软件导出的pdf
            strLeft += strOne;
        else // 不是数字和-
        {
            if (!strLeft.isEmpty())
            {
                strLeft = strLeft.remove(QRegExp("\\s"));
                strLeft = FullWidthToHalfWidth(strLeft);
                if (strLeft.length() <= 10)
                {
                    lstText.push_back(strLeft);
                    strLeft.clear();
                }
            }
        }
    }
    if (!strLeft.isEmpty())
    {
        strLeft = strLeft.remove(QRegExp("\\s"));
        strLeft = FullWidthToHalfWidth(strLeft);
        if (strLeft.length() <= 10)
        {
            lstText.push_back(strLeft);
            strLeft.clear();
        }
    }
}

void ParseCWTJPDF::SetDate(QString strDate, QDate &date)
{
    int year  = 0;
    int month = 0;
    int day   = 0;
    int nIndex = strDate.indexOf("-");
    if (nIndex < 0)
        nIndex = strDate.indexOf("年"); // 陶良升于2026-03-23添加，兼容记账软件导出的pdf
    if (nIndex > 0)
    {
        year = strDate.left(nIndex).toInt();
        QString strRight = strDate.right(strDate.length()-nIndex-1);
        nIndex = strRight.indexOf("-");
        if (nIndex < 0)
            nIndex = strRight.indexOf("月"); // 陶良升于2026-03-23添加，兼容记账软件导出的pdf
        if (nIndex > 0)
        {
            month = strRight.left(nIndex).toInt();
            day   = strRight.right(strRight.length()-nIndex-1).toInt();
            if (day == 0)
                day = 1;
        }
        else
        {
            month = strRight.toInt();
            day   = 1;
        }
    }
    date.setDate(year, month, day);
}

#if 0
    for (size_t i=0; i<texts.count(); ++i)
    {
        QString strText = texts.at(i)->text();
        QRect rectTemp  = texts.at(i)->boundingBox().toRect();
        strText         = strText.remove(QRegExp("\\s")); // 去除所有空格

        if (strText.isEmpty())
            continue;

        if (rectTemp.top() < rectldzc.top()) // 不是具体的指标就跳过
            continue;

        if (rectTemp.left() < rectzc.left())
            rectzc.setLeft(rectTemp.left());
        if (rectTemp.left()<=rectzc.left() && rectTemp.right()>rectzc.right())
            rectzc.setRight(rectTemp.right()); // 确定资产的位置，这个不是关键

        // 万一期初和期末的两个数字也连接起来了，该怎么处理呢？
        if (rectTemp.left()<(rectqcleft.left()+rectqcleft.right())/2 && rectTemp.right()>rectqcleft.right() && rectTemp.left()<rectldfz.left())
        { // 要注意的是，内容有可能跟其右边的内容连接起来了，导致其right的值超标了
            rectqcleft.setRight(rectTemp.right());
            if (rectTemp.left() < rectqcleft.left())
                rectqcleft.setLeft(rectTemp.left());
        }
        if (rectTemp.left()<(rectqmleft.left()+rectqmleft.right())/2 && rectTemp.right()>rectqmleft.right() && rectTemp.left()<nPageWidth/2)
        {
            rectqmleft.setRight(rectTemp.right());
            if (rectTemp.left() < rectqmleft.left())
                rectqmleft.setLeft(rectTemp.left());
        }

        if (rectTemp.left()<(rectqcright.left()+rectqcright.right())/2 && rectTemp.right()>rectqcright.right() && rectTemp.left()>nPageWidth/2)
        {
            rectqcright.setRight(rectTemp.right());
            if (rectTemp.left() < rectqcright.left())
                rectqcright.setLeft(rectTemp.left());
        }
        if (rectTemp.left()<(rectqmright.left()+rectqmright.right())/2 && rectTemp.right()>rectqmright.right() && rectTemp.left()>nPageWidth/2)
        {
            rectqmright.setRight(rectTemp.right());
            if (rectTemp.left() < rectqmright.left())
                rectqmright.setLeft(rectTemp.left());
        }
    }
#endif
