// Original qjjfdlg.cpp report methods; source SHA256 recorded in assets/intermediary/provenance.json.
// Included inside request-local IntermediaryCalculation; formulas and Chinese text unchanged.
void ReportOld(vector<QString> &vecContent, bool& bshowgz, bool& bshownzj)
{
    QString strTemp, strValue;
    double dTemp    = 0.0;
    int nTemp       = 0;
    int nTemp2      = 0;
    double doldgzgs = 0.0;

    vecContent.push_back("<title#0552df>个人原先情况分析：");
    if (m_nsbgjjmode == 0) // 在其他单位上班的情况
    {
        vecContent.push_back("<pbegin>该个人原先在其他单位");
        vecContent.push_back("<strong#ff0000>上班");
        vecContent.push_back("<p>，领取月工资");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dygzqt);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，年终奖");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dnzjqt);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        vecContent.push_back("<pbegin>该个人每个月个人承担的社保是");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dsb);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，个人承担的公积金是");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dgjj);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，个人每个月的专项附加扣除是");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dzxfjkc);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        vecContent.push_back("<pbegin>");
        vecContent.push_back("<pbegin>先来计算，该个人在原来单位上班，一年要交的个税：");
        if (m_bgz_oldhbjs && m_dnzjqt>0.0)
        {
            vecContent.push_back("<pbegin>该个人取得的年终奖应该并入到工资");
            vecContent.push_back("<p>合并计税");
            vecContent.push_back("<p>。");
        }

        vecContent.push_back("<pbegin>工资部分的个税计算分两步，第一步是计算出“");
        vecContent.push_back("<p>应纳税所得额");
        vecContent.push_back("<p>”，具体计算方式见下图：");
        vecContent.push_back("<img>:/report/rep/gzss_step1.png");
        bshowgz = true;

        vecContent.push_back("<pbegin>应纳税所得额=");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dygzqt);
        strTemp += "×12";
        if (m_bgz_oldhbjs && m_dnzjqt>0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dnzjqt);
        }
        strTemp += "-(5000×12";
        if (m_dsb > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dsb);
            strTemp += "×12";
        }
        if (m_dgjj > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dgjj);
            strTemp += "×12";
        }
        if (m_dzxfjkc > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dzxfjkc);
            strTemp += "×12";
        }
        strTemp += ")=";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        dTemp = m_dygzqt*12-60000-(m_dsb+m_dgjj+m_dzxfjkc)*12+(m_bgz_oldhbjs?m_dnzjqt:0.0);
        strTemp += GetCutZeroDouble(dTemp);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        vecContent.push_back("<pbegin>工资部分的个税计算的第二步，计算方法如下：");
        vecContent.push_back("<img>:/report/rep/gzss_step2.png");

        if (dTemp <= 0.0)
        {
            vecContent.push_back("<pbegin>由于当前计算出的应纳税所得额，");
            vecContent.push_back("<p>小于等于0");
            vecContent.push_back("<p>，所以工资部分的个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<pbegin>当前应纳税所得额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，所处的税率档位为：");
            GetGZSL_KCS(dTemp, nTemp, nTemp2);
            strTemp.sprintf("<p>%d\%", nTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp.sprintf("<p>%d", nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。");
            vecContent.push_back("<pbegin>那么，工资个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dTemp);
            strValue.sprintf("×%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            doldgzgs = dTemp*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(doldgzgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (m_bgz_oldhbjs) // 原来是合并计税的
        {
            if (m_dnzjqt > 0.0)
            {
                vecContent.push_back("<pbegin>另外年终奖已经并入到工资中一起算税，所以其原来单位最终整体要缴的个税为：");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<pbegin>原来单位没有发放年终奖，所以其原来单位最终整体要缴的个税为：");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
        else // 年终奖单独计税
        {
            vecContent.push_back("<pbegin>");
            vecContent.push_back("<pbegin>年终奖的个税计算方式如下：");
            vecContent.push_back("<img>:/report/rep/nzjss.png");
            bshownzj = true;
            vecContent.push_back("<pbegin>参照上图的税率档位，年终奖个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dnzjqt);
            strTemp += "×";
            GetNZJSL_KCS(m_dnzjqt, nTemp, nTemp2);
            strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dnzjqt*nTemp/100-nTemp2);
            strTemp += "元。";
            vecContent.push_back(strTemp);

            vecContent.push_back("<pbegin>所以其原来单位最终整体要缴的个税为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(doldgzgs);
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dnzjqt*nTemp/100-nTemp2);
            strTemp += "=";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(doldgzgs+m_dnzjqt*nTemp/100-nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
    else if (m_nsbgjjmode == 1) // 自己交灵活就业社保的模式
    {
        vecContent.push_back("<pbegin>该个人原先没有上班，以灵活就业的方式缴纳社保、公积金，灵活就业模式下，需");
        vecContent.push_back("<strong#ff0000>个人承担");
        vecContent.push_back("<p>社保、公积金的");
        vecContent.push_back("<p>全部费用");
        vecContent.push_back("<p>。");
        vecContent.push_back("<pbegin>该个人每个月的社保费用是");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dsb);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，公积金是");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dgjj);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，每个月的专项附加扣除是");
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dzxfjkc);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        vecContent.push_back("<pbegin>该个人原来没有上班领取工资，所以其原来要缴的个税为：");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>元。");
    }
    else if (m_nsbgjjmode == 2)
    {
        vecContent.push_back("<pbegin>该个人原来没有上班领取工资，不交社保和公积金，");
        if (m_dzxfjkc > 0.0)
        {
            vecContent.push_back("<p>每月专项附加扣除为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dzxfjkc);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，");
        }
        vecContent.push_back("<p>其原来要缴的个税为：");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>元。");
    }
}

// 个人原来上班的，工资步骤图肯定显示过，年终奖就不一定了；其他模式下，这两个图都没显示过
void ReportGZ(vector<QString> &vecContent, bool &bshowgz, bool& bshownzj)
{
    QString strTemp, strValue;
    double dTemp     = 0.0;
    int nTemp        = 0;
    int nTemp2       = 0;
    double dnewgzgs  = 0.0;
    double dnewnzjgs = 0.0;

    // 接下来分析入职成为员工发工资的模式：
    vecContent.push_back("<pbegin>");
    vecContent.push_back("<title#ff0000>入职为员工发工资的模式分析：");
    vecContent.push_back("<pbegin>");
    vecContent.push_back("<p>模式解释");
    vecContent.push_back("<p>：即该居间人到发放居间费的单位，入职成为员工，在该单位领取工资和年终奖，将居间费转化成个人的工资收入。");

    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0)) // 该个人原来交的是灵活就业，并且原来确实是交了社保公积金的
    {
        vecContent.push_back("<pbegin>");
        vecContent.push_back("<pbegin>该个人以前是以灵活就业的方式缴纳的社保和公积金，现在入职到该单位上班后，社保公积金需转变为");
        vecContent.push_back("<p>职工社保");
        vecContent.push_back("<p>，职工社保和公积金，是由单位和个人共同来承担的，这里选择的方式是：");
        if (m_bewsbgjj)
        {
            vecContent.push_back("<strong#ff0000>由单位额外承担社保公积金单位方面的费用");
            vecContent.push_back("<p>，即单位除了要支付居间费");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元以外，还需要另外再支付单位方面承担的社保公积金。");
            vecContent.push_back("<pbegin>");
            if (m_dsb > 0.0)
            {
                vecContent.push_back("<p>该个人之前每月缴纳的社保费用是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dsb);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，社保费用单位承担的大致是个人的");
                vecContent.push_back("<p>2.5");
                vecContent.push_back("<p>倍左右，所以单位每个月还要额外承担的社保费用是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += "÷3.5×2.5=";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dsb/3.5*2.5);
                vecContent.push_back(strTemp);
                strTemp = "<p>元";
                if (m_dgjj > 0.0)
                    strTemp += "，";
                else
                    strTemp += "。";
                vecContent.push_back(strTemp);
            }
            if (m_dgjj > 0.0)
            {
                strTemp = "<p>该个人之前每月缴纳的公积金费用是";
                vecContent.push_back(strTemp);
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgjj);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，公积金费用单位和个人各承担");
                vecContent.push_back("<p>一半");
                vecContent.push_back("<p>，所以单位每个月还要额外承担的公积金费用是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += "÷2=";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dgjj/2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            vecContent.push_back("<pbegin>最终单位实际支出的费用是：");
            strTemp = "<strong#060b22>居间费";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += "+(单位每月社保";
            strTemp += GetCutZeroDouble(m_dsb/3.5*2.5);
            strTemp += "+单位每月公积金";
            strTemp += GetCutZeroDouble(m_dgjj/2);
            strTemp += ")×";
            strValue.sprintf("%d个月=", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<p>";
            strTemp += GetCutZeroDouble((m_dgjj/2+m_dsb/3.5*2.5)*m_nmonth+m_djjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<strong#ff0000>个人承担社保公积金单位方面的费用");
            vecContent.push_back("<p>，即个人收到的居间费");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，其中要扣除一部分，用于支付单位方面承担的社保公积金。");
            vecContent.push_back("<pbegin>");
            if (m_dsb > 0.0)
            {
                vecContent.push_back("<p>该个人之前每月缴纳的社保费用是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dsb);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，社保费用单位承担的大致是个人的");
                vecContent.push_back("<p>2.5");
                vecContent.push_back("<p>倍左右，所以单位每个月承担的社保费用是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += "÷3.5×2.5=";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dsb/3.5*2.5);
                vecContent.push_back(strTemp);
                strTemp = "<p>元";
                if (m_dgjj > 0.0)
                    strTemp += "，";
                else
                    strTemp += "。";
                vecContent.push_back(strTemp);
            }
            if (m_dgjj > 0.0)
            {
                strTemp = "<p>该个人之前每月缴纳的公积金费用是";
                vecContent.push_back(strTemp);
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgjj);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，公积金费用单位和个人各承担");
                vecContent.push_back("<p>一半");
                vecContent.push_back("<p>，所以单位每个月承担的公积金费用是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += "÷2=";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dgjj/2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            vecContent.push_back("<pbegin>居间费中总共要扣除掉的单位方面的社保公积金费用是：");
            strTemp = "<strong#060b22>(单位每月社保";
            strTemp += GetCutZeroDouble(m_dsb/3.5*2.5);
            strTemp += "+单位每月公积金";
            strTemp += GetCutZeroDouble(m_dgjj/2);
            strTemp += ")×";
            strValue.sprintf("%d个月=", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<p>";
            strTemp += GetCutZeroDouble((m_dgjj/2+m_dsb/3.5*2.5)*m_nmonth);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，最终用于发放居间人个人的工资年终奖的费用为：");
            strTemp = "<strong#060b22>居间费";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += "-单位方面的社保公积金";
            strTemp += GetCutZeroDouble((m_dgjj/2+m_dsb/3.5*2.5)*m_nmonth);
            strTemp += "=";
            vecContent.push_back(strTemp);
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf-(m_dgjj/2+m_dsb/3.5*2.5)*m_nmonth);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }

    vecContent.push_back("<pbegin>经测算，");
    vecContent.push_back("<strong#060b22>在该单位的工资发放方式为");
    vecContent.push_back("<p>：");
    vecContent.push_back("<p>发工资");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_dgz_ygz*12);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元，发放年终奖");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_dgz_nzj);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");
    if (m_dnzjqt>0.0 && m_nsbgjjmode==0 && m_dgz_nzj>0.0)
    {
        vecContent.push_back("<p>注意，此时原来单位发的年终奖，最终个税汇算清缴时，应该并入到工资中");
        vecContent.push_back("<p>合并计税");
        vecContent.push_back("<p>。汇算清缴时，请在个人所得税App中，注意选择正确的年终奖单独计税，如下图所示：");
        vecContent.push_back("<img>:/report/rep/gshsqj_dnzj.png");
    }

    double dnewgzynssde = 0.0;
    if (m_nsbgjjmode == 0) // 原来有单位上班的，那么工资个税图之前肯定显示过，要看的是年终奖的图有没有显示过
    {
        if ((m_dgz_nzj>0.0 && m_dnzjqt>0.0) || (m_dgz_nzj==0.0 && m_dnzjqt>0.0 && m_bgz_hbjs))
            vecContent.push_back("<pbegin>现在两家单位的工资，以及原来单位的年终奖应该合并计税，计算两家单位的工资部分的应纳税所得额为：");
        else
            vecContent.push_back("<pbegin>现在两家单位的工资应该合并计税，计算两家单位的工资部分的应纳税所得额为：");

        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dygzqt);
        strTemp += "×12+";
        strTemp += GetCutZeroDouble(m_djjf-m_dgz_nzj);
        if ((m_dgz_nzj>0.0 && m_dnzjqt>0.0) || (m_dgz_nzj==0.0 && m_dnzjqt>0.0 && m_bgz_hbjs))
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dnzjqt);
        }
        strTemp += "-(5000×12";
        if (m_dsb > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dsb);
            strTemp += "×12";
        }
        if (m_dgjj > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dgjj);
            strTemp += "×12";
        }
        if (m_dzxfjkc > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dzxfjkc);
            strTemp += "×12";
        }
        strTemp += ")=";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        dnewgzynssde = m_dygzqt*12+m_djjf-m_dgz_nzj-(5000+m_dsb+m_dgjj+m_dzxfjkc)*12;
        if ((m_dgz_nzj>0.0 && m_dnzjqt>0.0) || (m_dgz_nzj==0.0 && m_dnzjqt>0.0 && m_bgz_hbjs))
            dnewgzynssde += m_dnzjqt;
        strTemp += GetCutZeroDouble(dnewgzynssde);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        if (dnewgzynssde <= 0.0)
        {
            vecContent.push_back("<pbegin>应纳税所得额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dnewgzynssde);
            vecContent.push_back(strTemp);

            vecContent.push_back("<p>，");
            vecContent.push_back("<p>小于等于0");
            vecContent.push_back("<p>，那么工资个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<pbegin>按照工资7级税率表，见下图：");
            vecContent.push_back("<img>:/report/rep/gz7jsl.png"); // 原来上班的，工资图肯定显示过了
            vecContent.push_back("<pbegin>应纳税所得额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dnewgzynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，所处的税率档位为：");
            GetGZSL_KCS(dnewgzynssde, nTemp, nTemp2);
            strTemp.sprintf("<p>%d\%", nTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp.sprintf("<p>%d", nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。");

            vecContent.push_back("<pbegin>那么，工资个税=");
            strTemp.sprintf("<p>");
            strTemp += GetCutZeroDouble(dnewgzynssde);
            strTemp += "×";
            strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dnewgzgs = dnewgzynssde*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dnewgzgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        double dnewnzjynssde = 0.0;
        if (m_dgz_nzj>0.0 && !m_bgz_hbjs) // 现在要发年终奖，并且是单独计税
        {
            dnewnzjynssde = m_dgz_nzj;
            vecContent.push_back("<pbegin>现在公司发的年终奖");
        }
        else if (m_dgz_nzj==0.0 && m_dnzjqt>0.0 && !m_bgz_hbjs) // 原来的年终奖应该单独计税
        {
            dnewnzjynssde = m_dnzjqt;
            vecContent.push_back("<pbegin>原来单位发的年终奖");
        }
        if (dnewnzjynssde > 0.0)
        {
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dnewnzjynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元应该");
            vecContent.push_back("<strong#ff0000>单独计税");
            vecContent.push_back("<p>，按照年终奖7级税率表，");
            if (!bshownzj)
            {
                vecContent.push_back("<p>见下图：");
                vecContent.push_back("<img>:/report/rep/nzjss.png");
                vecContent.push_back("<pbegin>");
                bshownzj = true;
            }
            else
            {
                vecContent.push_back("<p>见下图：");
                vecContent.push_back("<img>:/report/rep/nzj7jsl.png");
                vecContent.push_back("<pbegin>");
            }
            strTemp.sprintf("<p>");
            strTemp += GetCutZeroDouble(dnewnzjynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>所处的税率档位为：");
            GetNZJSL_KCS(dnewnzjynssde, nTemp, nTemp2);
            strTemp.sprintf("<p>%d\%", nTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp.sprintf("<p>%d", nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。");

            vecContent.push_back("<pbegin>那么，年终奖个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dnewnzjynssde);
            strTemp += "×";
            strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dnewnzjgs = dnewnzjynssde*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dnewnzjgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (dnewnzjgs > 0.0) // 年终奖单独计税
        {
            vecContent.push_back("<pbegin>所以，现在两家公司领取工资后，整体要缴的个税为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dnewgzgs);
            strTemp += "+";
            strTemp += GetCutZeroDouble(dnewnzjgs);
            strTemp += "=";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dnewgzgs + dnewnzjgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<pbegin>由于没有单独计税的年终奖，所以现在两家公司领取工资后，整体要缴的个税就是：");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dnewgzgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (m_dgz_gs == m_dgz_oldgs)
        {
            vecContent.push_back("<pbegin>居间费通过工资发放后，个人现在要缴纳的个税");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_gs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，与之前单独在其他单位上班缴纳的个税");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_oldgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，没有产生变化，相当于居间费无需缴纳任何税费，居间费最终到手");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else if (m_dgz_gs > m_dgz_oldgs)
        {
            vecContent.push_back("<pbegin>居间费通过工资发放后，个人现在要缴纳的个税");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_gs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，相比较之前单独在其他单位上班缴纳的个税");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_oldgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，上涨了");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_gs-m_dgz_oldgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，相当于付出了");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dgz_gs-m_dgz_oldgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元就可以拿到居间费，居间费最终到手");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-(m_dgz_gs-m_dgz_oldgs));
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else if (m_dgz_gs < m_dgz_oldgs)
        {
            vecContent.push_back("<pbegin>居间费通过工资发放后，个人现在要缴纳的个税");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_gs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，相比较之前单独在其他单位上班缴纳的个税");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_oldgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，下降了");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_oldgs-m_dgz_gs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，相当于少交了");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dgz_oldgs-m_dgz_gs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元的税，居间费最终到手");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-(m_dgz_oldgs-m_dgz_gs));
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
    else if (m_nsbgjjmode==1 || m_nsbgjjmode==2) // 原来是灵活就业社保的模式、以及原来不上班不交社保公积金的模式
    {
        vecContent.push_back("<pbegin>");
        vecContent.push_back("<pbegin>接下来计算，该个人在现在单位上班，一年要交的个税：");
        if (m_bgz_hbjs && m_dgz_nzj>0.0)
        {
            vecContent.push_back("<pbegin>该个人取得的年终奖应该并入到工资");
            vecContent.push_back("<p>合并计税");
            vecContent.push_back("<p>。");
        }

        vecContent.push_back("<pbegin>工资部分的个税计算分两步，第一步是计算出“");
        vecContent.push_back("<p>应纳税所得额");
        vecContent.push_back("<p>”，具体计算方式见下图：");
        vecContent.push_back("<img>:/report/rep/gzss_step1.png"); // 工资图之前肯定没显示过，这里显示
        bshowgz = true;

        vecContent.push_back("<pbegin>应纳税所得额=");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dgz_ygz*12);
        if (m_bgz_hbjs && m_dgz_nzj>0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dgz_nzj);
        }
        strTemp += "-(5000×12";
        if (m_nsbgjjmode == 1)
        {
            if (m_dsb > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += "÷3.5";
                if (m_nmonth == 12)
                    strTemp += "×12";
                else
                {
                    strTemp += "×";
                    strValue.sprintf("%d", m_nmonth);
                    strTemp += strValue;
                    strTemp += "+";
                    strTemp += GetCutZeroDouble(m_dsb);
                    strTemp += "×";
                    strValue.sprintf("%d", 12-m_nmonth);
                    strTemp += strValue;
                }
            }
            if (m_dgjj > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += "÷2";
                if (m_nmonth == 12)
                    strTemp += "×12";
                else
                {
                    strTemp += "×";
                    strValue.sprintf("%d", m_nmonth);
                    strTemp += strValue;
                    strTemp += "+";
                    strTemp += GetCutZeroDouble(m_dgjj);
                    strTemp += "×";
                    strValue.sprintf("%d", 12-m_nmonth);
                    strTemp += strValue;
                }
            }
        }
        if (m_dzxfjkc > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dzxfjkc);
            strTemp += "×12";
        }
        strTemp += ")=";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        dTemp = m_dgz_ygz*12-60000-m_dzxfjkc*12;
        if (m_dgz_nzj>0.0 && m_bgz_hbjs)
            dTemp += m_dgz_nzj;
        if (m_nsbgjjmode == 1)
            dTemp -= ((m_dsb+m_dgjj)*(12-m_nmonth)+(m_dsb/3.5+m_dgjj/2)*m_nmonth); // 上班期间扣个人的部分，交灵活就业扣全部的
        strTemp += GetCutZeroDouble(dTemp);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
        if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
            vecContent.push_back("<p>注意，在单位上班时，社保公积金只有个人承担的部分可以扣除；但是个人交灵活就业社保和公积金时，个人每月缴纳的社保公积金可以全额税前扣除。");

        vecContent.push_back("<pbegin>工资部分的个税计算的第二步，计算方法如下：");
        vecContent.push_back("<img>:/report/rep/gzss_step2.png");

        if (dTemp <= 0.0)
        {
            vecContent.push_back("<pbegin>由于当前计算出的应纳税所得额，");
            vecContent.push_back("<p>小于等于0");
            vecContent.push_back("<p>，所以工资部分的个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<pbegin>当前应纳税所得额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，所处的税率档位为：");
            GetGZSL_KCS(dTemp, nTemp, nTemp2);
            strTemp.sprintf("<p>%d\%", nTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp.sprintf("<p>%d", nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。");
            vecContent.push_back("<pbegin>那么，工资个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dTemp);
            strValue.sprintf("×%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dnewgzgs = dTemp*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dnewgzgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (m_dgz_nzj>0.0 && !m_bgz_hbjs)
        {
            vecContent.push_back("<pbegin>");
            vecContent.push_back("<pbegin>年终奖的个税计算方式如下：");
            vecContent.push_back("<img>:/report/rep/nzjss.png"); // 年终奖图之前肯定也没显示过，这里显示了，就标记
            bshownzj = true;
            vecContent.push_back("<pbegin>参照上图的税率档位，年终奖个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dgz_nzj);
            strTemp += "×";
            GetNZJSL_KCS(m_dgz_nzj, nTemp, nTemp2);
            strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dnewnzjgs = m_dgz_nzj*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dnewnzjgs);
            strTemp += "元。";
            vecContent.push_back(strTemp);
        }

        vecContent.push_back("<pbegin>居间费通过工资发放后，个人现在要缴纳的个税为");
        if (dnewnzjgs > 0.0)
        {
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dnewgzgs);
            strTemp += " + ";
            strTemp += GetCutZeroDouble(dnewnzjgs);
            strTemp += " = ";
            vecContent.push_back(strTemp);
        }
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dgz_gs);
        vecContent.push_back(strTemp);
        if (m_nsbgjjmode == 1)
        {
            vecContent.push_back("<p>元，另外取得工资的这");
            strTemp = "<p>";
            strValue.sprintf("%d", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个月期间，需要支付的社保公积金费用是：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dsb);
            if (m_bewsbgjj) // 单位额外承担
                strTemp += "÷3.5";
            strTemp += "×";
            strValue.sprintf("%d + ", m_nmonth);
            strTemp += strValue;
            strTemp += GetCutZeroDouble(m_dgjj);
            if (m_bewsbgjj) // 单位额外承担
                strTemp += "÷2";
            strTemp += "×";
            strValue.sprintf("%d = ", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_bewsbgjj?(m_dsb/3.5*m_nmonth+m_dgjj/2*m_nmonth):(m_dsb*m_nmonth+m_dgjj*m_nmonth));
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，总支出是");
            if (m_dgz_gs+(m_bewsbgjj?(m_dsb/3.5*m_nmonth+m_dgjj/2*m_nmonth):(m_dsb*m_nmonth+m_dgjj*m_nmonth)) == 0)
                vecContent.push_back("<strong#ff0000>0");
            else
            {
                strTemp.sprintf("<p>");
                strTemp += GetCutZeroDouble(m_dgz_gs);
                strTemp += " + ";
                strTemp += GetCutZeroDouble(m_bewsbgjj?(m_dsb/3.5*m_nmonth+m_dgjj/2*m_nmonth):(m_dsb*m_nmonth+m_dgjj*m_nmonth));
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dgz_gs+(m_bewsbgjj?(m_dsb/3.5*m_nmonth+m_dgjj/2*m_nmonth):(m_dsb*m_nmonth+m_dgjj*m_nmonth)));
                vecContent.push_back(strTemp);
            }
            vecContent.push_back("<p>元(注意，个人之前是灵活就业的话，通过不同模式拿居间费，会考虑将拿居间费期间的，个人需承担的社保公积金也扣除掉，再来计算最终的居间费到手金额，"
                                 "后续的5种模式也会采用同样的标准，从而方便进行横向对比)，居间费最终到手");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dgz_gs+(m_bewsbgjj?(m_dsb/3.5*m_nmonth+m_dgjj/2*m_nmonth):(m_dsb*m_nmonth+m_dgjj*m_nmonth)));
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-m_dgz_gs-(m_bewsbgjj?(m_dsb/3.5*m_nmonth+m_dgjj/2*m_nmonth):(m_dsb*m_nmonth+m_dgjj*m_nmonth)));
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<p>元，居间费最终到手");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dgz_gs);
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-m_dgz_gs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
}

void ReportLWBC(vector<QString> &vecContent, bool &bshowgz, bool &bshownzj)
{
    QString strTemp, strValue;
    vecContent.push_back("<pbegin>");
    vecContent.push_back("<title#ff0000>居间费通过代开劳务报酬发票进行发放的模式分析：");
    vecContent.push_back("<pbegin>劳务报酬涉及到需要缴纳的税种见下图，包括：增值税、附加税和劳务报酬个税，并且劳务报酬的应纳税所得额，第二年会和个人的工资收入一起合并汇算清缴计算最终的个税。");
    vecContent.push_back("<img>:report/rep/lwbc_3dsz.png");

    vecContent.push_back("<pbegin>首先计算增值税，增值税的计算方式见下图：");
    vecContent.push_back("<img>:report/rep/lwbc_zzs.png");
    int nSeasonCount = 4;
    if (m_nmonth <= 3)
        nSeasonCount = 1;
    else if (m_nmonth <= 6)
        nSeasonCount = 2;
    else if (m_nmonth <= 9)
        nSeasonCount = 3;
    else
        nSeasonCount = 4;

    if (m_nzfms == 0)
        nSeasonCount = 1; // 一次性支付，就在一个季度内支付

    if ((m_nzfms==0 && m_djjf<=500) || (m_nzfms==1&&m_djjf/nSeasonCount<=500)) // 一次性支付
    {
        if (m_nzfms == 0)
        {
            vecContent.push_back("<pbegin>由于居间费");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，该值≤500元，所以要缴纳的增值税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
        else
        {
            vecContent.push_back("<pbegin>由于居间费选择的是");
            vecContent.push_back("<p>按季度分批发放");
            vecContent.push_back("<p>的模式，发放周期持续了");
            strTemp.sprintf("<p>");
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度，所以每个季度发放的居间费是");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += " ÷ ";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            strTemp += " = ";
            strTemp += GetCutZeroDouble(m_djjf/nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，该值≤500元，所以要缴纳的增值税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
    }
    else
    {
        vecContent.push_back("<pbegin>计算需要缴纳的增值税为：");
        strTemp.push_back("<p>");
        strTemp += GetCutZeroDouble(m_djjf);
        strTemp += " ÷ (1+1\%) × 1\% = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dlwbc_zzs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    vecContent.push_back("<pbegin>");
    vecContent.push_back("<pbegin>附加税的缴纳方式如下图所示：");
    vecContent.push_back("<img>:/report/rep/lwbc_fjs.png");
    if (m_dlwbc_zzs == 0)
    {
        vecContent.push_back("<pbegin>由于其缴纳的增值税为");
        vecContent.push_back("<p>0");
        vecContent.push_back("<p>，所以对应的附加税也为");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>。");
    }
    else
    {
        int nsl = 0;
        if (m_djjf-m_dlwbc_zzs > 100000.0f)
        {
            switch (m_nfjsmode)
            {
            case 0:
                vecContent.push_back("<pbegin>由于居间费减去增值税已超10万，并且所处地区为");
                vecContent.push_back("<p>市区");
                vecContent.push_back("<p>，所以附加税税率为");
                vecContent.push_back("<p>12%");
                nsl = 12;
                break;
            case 1:
                vecContent.push_back("<pbegin>由于居间费减去增值税已超10万，并且所处地区为");
                vecContent.push_back("<p>县城、镇");
                vecContent.push_back("<p>，所以附加税税率为");
                vecContent.push_back("<p>10%");
                nsl = 10;
                break;
            case 2:
                vecContent.push_back("<pbegin>由于居间费减去增值税已超10万，并且所处地区为");
                vecContent.push_back("<p>其他地区");
                vecContent.push_back("<p>，所以附加税税率为");
                vecContent.push_back("<p>6%");
                nsl = 6;
                break;
            }
        }
        else
        {
            switch (m_nfjsmode)
            {
            case 0:
                vecContent.push_back("<pbegin>由于居间费减去增值税未超10万，并且所处地区为");
                vecContent.push_back("<p>市区");
                vecContent.push_back("<p>，所以附加税税率为");
                vecContent.push_back("<p>7%");
                nsl = 7;
                break;
            case 1:
                vecContent.push_back("<pbegin>由于居间费减去增值税未超10万，并且所处地区为");
                vecContent.push_back("<p>县城、镇");
                vecContent.push_back("<p>，所以附加税税率为");
                vecContent.push_back("<p>5%");
                nsl = 5;
                break;
            case 2:
                vecContent.push_back("<pbegin>由于居间费减去增值税未超10万，并且所处地区为");
                vecContent.push_back("<p>其他地区");
                vecContent.push_back("<p>，所以附加税税率为");
                vecContent.push_back("<p>1%");
                nsl = 1;
                break;
            }
        }
        vecContent.push_back("<p>，计算要缴的附加税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dlwbc_zzs);
        strTemp += " × ";
        strValue.sprintf("%d\% ÷ 2 = ", nsl);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dlwbc_fjs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    vecContent.push_back("<pbegin>");
    vecContent.push_back("<pbegin>劳务报酬个税采取的是按次预缴，年度汇算清缴的方式，其中按次预缴时，个税计算方式如下图：");
    vecContent.push_back("<img>:/report/rep/lwbc_gs.png");
    double ddcbhsje = 0.0;
    if (m_nzfms == 1)
    {
        vecContent.push_back("<pbegin>由于劳务报酬采取的是");
        vecContent.push_back("<p>按季度分批发放");
        vecContent.push_back("<p>的模式，总共在");
        strTemp = "<p>";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>个季度内发放，每次发放的金额是");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf);
        strTemp += " ÷ ";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_djjf/nSeasonCount);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，扣除掉每次发放时的增值税");
        if (m_dlwbc_zzs == 0)
        {
            vecContent.push_back("<p>0");
            vecContent.push_back("<p>元，其值还是");
            strTemp = "<p>";
            ddcbhsje = m_djjf/nSeasonCount;
            strTemp += GetCutZeroDouble(ddcbhsje);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dlwbc_zzs);
            strTemp += " ÷ ";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dlwbc_zzs/nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，其值为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf/nSeasonCount);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dlwbc_zzs/nSeasonCount);
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            ddcbhsje = m_djjf/nSeasonCount - m_dlwbc_zzs/nSeasonCount;
            strTemp += GetCutZeroDouble(ddcbhsje);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
    else
    {
        vecContent.push_back("<pbegin>劳务报酬");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>扣除掉增值税");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dlwbc_zzs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元后，其值为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf);
        strTemp += " - ";
        strTemp += GetCutZeroDouble(m_dlwbc_zzs);
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        ddcbhsje = m_djjf - m_dlwbc_zzs;
        strTemp += GetCutZeroDouble(ddcbhsje);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    double ddcynssde = 0.0;
    if (ddcbhsje <= 4000.0)
    {
        vecContent.push_back("<pbegin>该值");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcbhsje);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，小于等于4000元，所以“费用”为800元；劳务报酬的应纳税所得额为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcbhsje);
        strTemp += " - 800 - 附加税";
        if (nSeasonCount == 1)
            strTemp += GetCutZeroDouble(m_dlwbc_fjs);
        else
        {
            strTemp += GetCutZeroDouble(m_dlwbc_fjs);
            strTemp += "÷";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
        }
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        ddcynssde = ddcbhsje-800-m_dlwbc_fjs/nSeasonCount;
        strTemp += GetCutZeroDouble(ddcynssde);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }
    else
    {
        vecContent.push_back("<pbegin>该值");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcbhsje);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，大于4000元，所以“费用”为该值的20%，即");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcbhsje);
        strTemp += " × 20% = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(ddcbhsje*0.2);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元；劳务报酬的应纳税所得额为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcbhsje);
        strTemp += " - ";
        strTemp += GetCutZeroDouble(ddcbhsje*0.2);
        strTemp += " - 附加税";
        if (nSeasonCount == 1)
            strTemp += GetCutZeroDouble(m_dlwbc_fjs);
        else
        {
            strTemp += GetCutZeroDouble(m_dlwbc_fjs);
            strTemp += "÷";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
        }
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        ddcynssde = ddcbhsje*0.8-m_dlwbc_fjs/nSeasonCount;
        strTemp += GetCutZeroDouble(ddcynssde);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    int nTemp  = 0;
    int nTemp2 = 0;
    double ddcyjgs = 0.0;
    if (ddcynssde <= 0.0)
    {
        vecContent.push_back("<pbegin>该应纳税所得额");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcynssde);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>，");
        vecContent.push_back("<p>小于等于0");
        vecContent.push_back("<p>，所以预缴的个税为");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>。");
        ddcyjgs = 0.0;
    }
    else
    {
        vecContent.push_back("<pbegin>该应纳税所得额");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcynssde);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>，所处的税率档位为");
        GetLWBCSL_KCS(ddcynssde, nTemp, nTemp2);
        strTemp = "<p>";
        strValue.sprintf("%d\%", nTemp);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>，扣除数为");
        strTemp = "<p>";
        strValue.sprintf("%d", nTemp2);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>，所以其预缴的个税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcynssde);
        strTemp += " × ";
        strValue.sprintf("%d\% - %d = ", nTemp, nTemp2);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        ddcyjgs = ddcynssde*nTemp/100-nTemp2;
        strTemp += GetCutZeroDouble(ddcyjgs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    if (m_nzfms==1 && nSeasonCount>1)
    {
        vecContent.push_back("<pbegin>由于劳务报酬是分");
        strTemp = "<p>";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>个季度分批支付，所以");
        strTemp = "<p>";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>个季度一起预缴的个税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(ddcyjgs);
        strTemp += " × ";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(ddcyjgs * nSeasonCount);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
        if (ddcynssde > 0.0)
        {
            vecContent.push_back("<pbegin>");
            strTemp = "<p>";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度的劳务报酬应纳税所得额为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(ddcynssde);
            strValue.sprintf(" × %d = ", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(ddcynssde*nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<pbegin>季度应纳税所得额小于等于0，所以最终的劳务报酬总的应纳税所得额也为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
    }

    // 上面是预缴的讲完了
    double dallgzynssde = 0.0;
    double dallgzgs     = 0.0;
    double dallnzjgs    = 0.0;
    if (m_dlwbc_yjgs > 0.0)
    {
        vecContent.push_back("<pbegin>");
        vecContent.push_back("<pbegin>接下来再来计算，劳务报酬在第二年汇算清缴时，应该缴纳的个税。"
                             "注意，劳务报酬按次预缴时，税率较高，一般第二年汇算清缴会退个税，所以最终实际缴纳的个税，应该以汇算清缴时为准。");
        if (m_nsbgjjmode == 0) // 该个人之前有上班
        {
            if (m_blwbc_hbjs && m_dnzjqt>0.0) // 之前的年终奖应该合并计税
            {
                vecContent.push_back("<pbegin>该个人在其他单位上班的工资、年终奖，以及当前的劳务报酬应纳税所得额，应该一起合并计税，计算合并后的全年应纳税所得额为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dygzqt);
                strTemp += " × 12 + ";
                strTemp += GetCutZeroDouble(m_dnzjqt);
                strTemp += " + ";
            }
            else
            {
                vecContent.push_back("<pbegin>该个人在其他单位上班的工资，和当前的劳务报酬应纳税所得额，应该一起合并计税，计算合并后的全年应纳税所得额为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dygzqt);
                strTemp += " × 12 + ";
            }
            strTemp += GetCutZeroDouble(m_dlwbc_ynssde);
            strTemp += " - ";
            strTemp += "(5000 × 12";
            if (m_dsb > 0.0)
            {
                strTemp += " + ";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += " × 12";
            }
            if (m_dgjj > 0.0)
            {
                strTemp += " + ";
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += " × 12";
            }
            if (m_dzxfjkc > 0.0)
            {
                strTemp += " + ";
                strTemp += GetCutZeroDouble(m_dzxfjkc);
                strTemp += " × 12";
            }
            strTemp += ") = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dallgzynssde = m_dygzqt*12+m_dlwbc_ynssde-(5000+m_dsb+m_dgjj+m_dzxfjkc)*12;
            if (m_blwbc_hbjs && m_dnzjqt>0.0)
                dallgzynssde += m_dnzjqt;
            strTemp += GetCutZeroDouble(dallgzynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else // 没有上班，或者根本就不交社保公积金之类的
        {
            vecContent.push_back("<pbegin>该个人没有在其他单位上班，所以直接拿当前的劳务报酬应纳税所得额，进行合并汇算，计算合并后的全年应纳税所得额为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dlwbc_ynssde);
            strTemp += " - ";
            strTemp += "(5000 × 12";
            if (m_nsbgjjmode == 1)
            {
                if (m_dsb > 0.0)
                {
                    strTemp += " + ";
                    strTemp += GetCutZeroDouble(m_dsb);
                    strTemp += " × 12";
                }
                if (m_dgjj > 0.0)
                {
                    strTemp += " + ";
                    strTemp += GetCutZeroDouble(m_dgjj);
                    strTemp += " × 12";
                }
            }
            if (m_dzxfjkc > 0.0)
            {
                strTemp += " + ";
                strTemp += GetCutZeroDouble(m_dzxfjkc);
                strTemp += " × 12";
            }
            strTemp += ") = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dallgzynssde = m_dlwbc_ynssde-(5000+m_dzxfjkc)*12;
            if (m_nsbgjjmode == 1)
                dallgzynssde -= (m_dsb+m_dgjj)*12;
            strTemp += GetCutZeroDouble(dallgzynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (dallgzynssde <= 0.0)
        {
            vecContent.push_back("<pbegin>应纳税所得额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dallgzynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，");
            vecContent.push_back("<p>小于等于0");
            vecContent.push_back("<p>，所以汇算清缴时，工资个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>元。");
            dallgzgs = 0.0;
        }
        else
        {
            vecContent.push_back("<pbegin>按照工资7级税率表，见下图：");
            vecContent.push_back("<img>:/report/rep/gz7jsl.png");
            GetGZSL_KCS(dallgzynssde, nTemp, nTemp2);
            vecContent.push_back("<pbegin>应纳税所得所得额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dallgzynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，所处的税率档位为：");
            strTemp = "<p>";
            strValue.sprintf("%d\%", nTemp);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp = "<p>";
            strValue.sprintf("%d", nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。");
            vecContent.push_back("<pbegin>计算汇算清缴合并后的工资个税为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dallgzynssde);
            strTemp += " × ";
            strValue.sprintf("%d\% - %d = ", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dallgzgs = dallgzynssde*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dallgzynssde*nTemp/100-nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (m_nsbgjjmode==0 && !m_blwbc_hbjs && m_dnzjqt>0)
        {
            vecContent.push_back("<pbegin>原来单位发的年终奖");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dnzjqt);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元应该");
            vecContent.push_back("<strong#ff0000>单独计税");
            vecContent.push_back("<p>，按照年终奖7级税率表，");
            if (!bshownzj)
            {
                vecContent.push_back("<p>见下图：");
                vecContent.push_back("<img>:/report/rep/nzjss.png");
                vecContent.push_back("<pbegin>");
                bshownzj = true;
            }
            else
            {
                vecContent.push_back("<p>见下图：");
                vecContent.push_back("<img>:/report/rep/nzj7jsl.png");
                vecContent.push_back("<pbegin>");
            }
            strTemp.sprintf("<p>");
            strTemp += GetCutZeroDouble(m_dnzjqt);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>所处的税率档位为：");
            GetNZJSL_KCS(m_dnzjqt, nTemp, nTemp2);
            strTemp.sprintf("<p>%d\%", nTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp.sprintf("<p>%d", nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。");

            vecContent.push_back("<pbegin>那么，年终奖个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dnzjqt);
            strTemp += "×";
            strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dallnzjgs = m_dnzjqt*nTemp/100-nTemp2;
            strTemp += GetCutZeroDouble(dallnzjgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }

        if (m_nsbgjjmode==0 && m_dnzjqt>0.0 && !m_blwbc_hbjs)
        {
            vecContent.push_back("<pbegin>所以汇算清缴时，总共要缴的个税为：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dallgzgs);
            strTemp += " + ";
            strTemp += GetCutZeroDouble(dallnzjgs);
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dallgzgs + dallnzjgs);
            vecContent.push_back(strTemp);
        }
        else
        {
            vecContent.push_back("<pbegin>该个人不存在单独计税的年终奖收入，所以最终汇算清缴时，要缴的个税就是");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dallgzgs);
            vecContent.push_back(strTemp);
        }
        vecContent.push_back("<p>元。");

        vecContent.push_back("<p>加上增值税");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dlwbc_zzs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元和附加税");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dlwbc_fjs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，现在整体缴税");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dallgzgs+dallnzjgs);
        strTemp += " + ";
        strTemp += GetCutZeroDouble(m_dlwbc_zzs);
        strTemp += " + ";
        strTemp += GetCutZeroDouble(m_dlwbc_fjs);
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(dallgzgs+dallnzjgs+m_dlwbc_zzs+m_dlwbc_fjs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        double djsbh = 0.0;
        if (m_nsbgjjmode==0 && m_dgz_oldgs>0.0)
        {
            if (m_dgz_oldgs == dallgzgs+dallnzjgs+m_dlwbc_zzs+m_dlwbc_fjs) // 个税没有变化
                vecContent.push_back("<p>现在缴税与该个人之前在其他单位上班缴的个税，没有变化。");
            else if (dallgzgs+dallnzjgs+m_dlwbc_zzs+m_dlwbc_fjs > m_dgz_oldgs)
            {
                vecContent.push_back("<p>现在缴税与该个人之前在其他单位上班缴的个税");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，上涨了");
                strTemp = "<p>";
                djsbh = dallgzgs+dallnzjgs+m_dlwbc_zzs+m_dlwbc_fjs-m_dgz_oldgs;
                strTemp += GetCutZeroDouble(djsbh);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<p>现在缴税与该个人之前在其他单位上班缴的个税");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，下降了");
                strTemp = "<p>";
                djsbh = -(m_dgz_oldgs-dallgzgs-dallnzjgs-m_dlwbc_zzs-m_dlwbc_fjs);
                strTemp += GetCutZeroDouble(m_dgz_oldgs-dallgzgs-dallnzjgs-m_dlwbc_zzs-m_dlwbc_fjs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }

        if (m_nsbgjjmode == 1)
        {
            if (m_dsb>0.0 || m_dgjj>0.0)
            {
                vecContent.push_back("<p>另外取得居间费的这");
                strTemp = "<p>";
                strValue.sprintf("%d", m_nmonth);
                strTemp += strValue;
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>个月期间，需要支付的社保公积金费用是：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += "×";
                strValue.sprintf("%d + ", m_nmonth);
                strTemp += strValue;
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += "×";
                strValue.sprintf("%d = ", m_nmonth);
                strTemp += strValue;
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dsb*m_nmonth+m_dgjj*m_nmonth);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，总支出是");
                strTemp.sprintf("<p>总个税");
                strTemp += GetCutZeroDouble(dallgzgs+dallnzjgs);
                strTemp += " + 社保公积金费用";
                strTemp += GetCutZeroDouble(m_dsb*m_nmonth+m_dgjj*m_nmonth);
                strTemp += " + 增值税";
                strTemp += GetCutZeroDouble(m_dlwbc_zzs);
                strTemp += " + 附加税";
                strTemp += GetCutZeroDouble(m_dlwbc_fjs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(dallgzgs+dallnzjgs+m_dsb*m_nmonth+m_dgjj*m_nmonth+m_dlwbc_zzs+m_dlwbc_fjs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，居间费最终到手");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(dallgzgs+dallnzjgs+m_dsb*m_nmonth+m_dgjj*m_nmonth+m_dlwbc_zzs+m_dlwbc_fjs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-(dallgzgs+dallnzjgs+m_dsb*m_nmonth+m_dgjj*m_nmonth+m_dlwbc_zzs+m_dlwbc_fjs));
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<p>居间费最终到手");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(dallgzgs+dallnzjgs+m_dlwbc_zzs+m_dlwbc_fjs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-(dallgzgs+dallnzjgs+m_dlwbc_zzs+m_dlwbc_fjs));
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
        else
        {
            vecContent.push_back("<p>最终居间费到手：");
            if (djsbh > 0.0)
            {
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(djsbh);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-djsbh);
                vecContent.push_back(strTemp);
            }
            else if (djsbh < 0.0)
            {
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += " + ";
                strTemp += GetCutZeroDouble(-djsbh);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-djsbh);
                vecContent.push_back(strTemp);
            }
            else
            {
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(m_dlwbc_gs+m_dlwbc_zzs+m_dlwbc_fjs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-m_dlwbc_gs-m_dlwbc_zzs-m_dlwbc_fjs);
                vecContent.push_back(strTemp);
            }
            vecContent.push_back("<p>元。");
        }
    }
    else // 劳务报酬应纳税所得额为0，劳务报酬的个税为0
    {
        if (m_nsbgjjmode != 1) // 在其他单位上班，社保公积金是其他单位承担了
        {
            vecContent.push_back("<pbegin>劳务报酬应纳税所得额为");
            vecContent.push_back("<p>0");
            vecContent.push_back("<p>，所以最终汇算清缴时，劳务报酬收入部分对应的个税也为");
            vecContent.push_back("<strong#ff0000>0");
            if (m_dlwbc_zzs == 0)
            {
                vecContent.push_back("<p>，又因为劳务报酬相应的增值税和附加税也都为");
                vecContent.push_back("<p>0");
                vecContent.push_back("<p>，所以此种模式下，无需承担任何税费，居间费最终到手");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<p>。劳务报酬缴的增值税和附加税为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dlwbc_zzs);
                strTemp += " + ";
                strTemp += GetCutZeroDouble(m_dlwbc_fjs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dlwbc_zzs+m_dlwbc_fjs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，相当于付出了");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dlwbc_zzs+m_dlwbc_fjs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元就可以拿到居间费，居间费最终到手");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(m_dlwbc_zzs+m_dlwbc_fjs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-m_dlwbc_zzs-m_dlwbc_fjs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
        else // 以前是灵活就业的模式
        {
            if (m_dlwbc_zzs == 0)
            {
                vecContent.push_back("<p>劳务报酬相应的增值税和附加税也都为");
                vecContent.push_back("<p>0");
                vecContent.push_back("<p>。取得居间费的这");
            }
            else
                vecContent.push_back("<p>取得居间费的这");

            strTemp = "<p>";
            strValue.sprintf("%d", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个月期间，需要支付的社保公积金费用是：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dsb);
            strTemp += "×";
            strValue.sprintf("%d + ", m_nmonth);
            strTemp += strValue;
            strTemp += GetCutZeroDouble(m_dgjj);
            strTemp += "×";
            strValue.sprintf("%d = ", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dsb*m_nmonth+m_dgjj*m_nmonth);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，居间费最终到手");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            if (m_dlwbc_zzs > 0.0)
            {
                strTemp += " - ";
                strTemp += GetCutZeroDouble(m_dlwbc_zzs);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(m_dlwbc_fjs);
            }
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dsb*m_nmonth+m_dgjj*m_nmonth);
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-(m_dlwbc_zzs+m_dlwbc_fjs+m_dsb*m_nmonth+m_dgjj*m_nmonth));
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
}

void ReportHDGTH(vector<QString> &vecContent)
{
    vecContent.push_back("<pbegin>");
    vecContent.push_back("<title#ff0000>注册核定个体户接收居间费的模式分析：");
    vecContent.push_back("<pbegin>这里的核定个体户是以市面上最为常见的“定期定额”户为例，核定个体户要缴纳的主要税种是：增值税、附加税、经营所得个税，见下图：");
    vecContent.push_back("<img>:/report/rep/gth3dsz.png");

    int nSeasonCount = 4;
    if (m_nmonth <= 3)
        nSeasonCount = 1;
    else if (m_nmonth <= 6)
        nSeasonCount = 2;
    else if (m_nmonth <= 9)
        nSeasonCount = 3;
    else
        nSeasonCount = 4;
    if (m_nzfms == 0)
        nSeasonCount = 1;

    QString strTemp, strValue;
    vecContent.push_back("<pbegin>个体户的增值税不含税部分，可以享受季度销售额在30万以内，开普票增值税免征的优惠政策；当季度销售额超30万时，普票部分全额可减按1%进行征收，具体见下图：");
    vecContent.push_back("<img>:/report/rep/xgm_zzsyh.png");
    if (m_nzfms == 0) // 一次性支付
    {
        if (m_djjf/1.01 <= 300000)
        {
            vecContent.push_back("<pbegin>由于当前居间费的不含税部分");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += "÷1.01=";
            strTemp += GetCutZeroDouble(m_djjf/1.01);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，在≤30万区间，所以此时开具普票，增值税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
        else
        {
            vecContent.push_back("<pbegin>当前的居间费不含税部分");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += "÷1.01=";
            strTemp += GetCutZeroDouble(m_djjf/1.01);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，已经超过了30万，所以此时开具普票，需全额按1%缴纳增值税：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += " ÷ (1+1%) × 1% = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf/1.01 * 0.01);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
    else // 分批支付
    {
        vecContent.push_back("<pbegin>居间费是在");
        strTemp = "<p>";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>个季度内分批发放，");
        if (nSeasonCount > 1)
        {
            vecContent.push_back("<p>可以控制前");
            strTemp = "<p>";
            strValue.sprintf("%d", nSeasonCount-1);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度发放额度在30万以内，有剩余的在最后");
            vecContent.push_back("<p>1");
            vecContent.push_back("<p>个季度再集中发放，");
        }

        strTemp = "<p>";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>个季度总计有");
        strTemp = "<p>30万×";
        strValue.sprintf("%d", nSeasonCount);
        strTemp += strValue;
        strTemp += "=";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strValue.sprintf("%d万", 30*nSeasonCount);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>的增值税免税额度，");

        if (m_djjf/1.01 > 300000*nSeasonCount) // 要交增值税了
        {
            vecContent.push_back("<p>由于发放的居间费不含税部分");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += "÷1.01=";
            strTemp += GetCutZeroDouble(m_djjf/1.01);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>已经超过了免税额度");
            strTemp = "<p>";
            strValue.sprintf("%d万", 30*nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            if (nSeasonCount > 1)
            {
                vecContent.push_back("<p>，所以最后一个季度的居间费需全额缴纳增值税：");
                /*strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += "-";
                strValue.sprintf("30万×%d", nSeasonCount-1);
                strTemp += strValue;
                strTemp += "=";
                strTemp += GetCutZeroDouble(m_djjf-(nSeasonCount-1)*300000);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，需全额缴纳增值税：");*/
                strTemp = "<p>(";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += "÷1.01-";
                strValue.sprintf("30万×%d) × 1% = ", nSeasonCount-1);
                strTemp += strValue;
                /*strTemp += GetCutZeroDouble(m_djjf-(nSeasonCount-1)*300000);
                strTemp += " ÷ (1+1%) × 1% = ";*/
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((m_djjf/1.01-(nSeasonCount-1)*300000)/*/1.01*/ * 0.01);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<p>，所以需全额缴纳增值税：");
                strTemp = "<p>(";
                strTemp += GetCutZeroDouble(m_djjf);
                strTemp += "÷1.01-";
                strValue.sprintf("30万×%d) × 1% = ", nSeasonCount-1);
                strTemp += strValue;
                /*strTemp += GetCutZeroDouble(m_djjf-(nSeasonCount-1)*300000);
                strTemp += " ÷ (1+1%) × 1% = ";*/
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((m_djjf/1.01-(nSeasonCount-1)*300000)/*/1.01*/ * 0.01);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
                /*strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_djjf-(nSeasonCount-1)*300000);
                strTemp += " ÷ (1+1%) × 1% = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((m_djjf-(nSeasonCount-1)*300000)/1.01 * 0.01);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");*/
            }
        }
        else // 增值税可以不用交
        {
            vecContent.push_back("<p>由于当前的居间费不含税部分");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += "÷1.01=";
            strTemp += GetCutZeroDouble(m_djjf/1.01);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，≤");
            strTemp = "<p>";
            strValue.sprintf("%d万", 30*nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>的增值税免税额度，所以此时开具普票，增值税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
    }

    vecContent.push_back("<pbegin>个体户的附加税计算方式与劳务报酬类似，");
    if (m_dxgm_zzs == 0)
    {
        vecContent.push_back("<p>由于其缴纳的增值税为");
        vecContent.push_back("<p>0");
        vecContent.push_back("<p>，所以对应的附加税也为");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>。");
    }
    else
    {
        int nsl = 0;
        switch (m_nfjsmode)
        {
        case 0:
            vecContent.push_back("<p>由于所处地区为");
            vecContent.push_back("<p>市区");
            vecContent.push_back("<p>，附加税税率为");
            vecContent.push_back("<p>12%");
            nsl = 12;
            break;
        case 1:
            vecContent.push_back("<pbegin>由于所处地区为");
            vecContent.push_back("<p>县城、镇");
            vecContent.push_back("<p>，附加税税率为");
            vecContent.push_back("<p>10%");
            nsl = 10;
            break;
        case 2:
            vecContent.push_back("<pbegin>由于所处地区为");
            vecContent.push_back("<p>其他地区");
            vecContent.push_back("<p>，附加税税率为");
            vecContent.push_back("<p>6%");
            nsl = 6;
            break;
        }
        vecContent.push_back("<p>，计算要缴的附加税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dxgm_zzs);
        strTemp += " × ";
        strValue.sprintf("%d\% ÷ 2 = ", nsl);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dxgm_fjs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    double dbhsjjf = 0.0;
    vecContent.push_back("<pbegin>");
    vecContent.push_back("<pbegin>定期定额核定个体户的经营所得个税，计算方式见下图：");
    vecContent.push_back("<img>:/report/rep/hdgth_gs.png");
    vecContent.push_back("<pbegin>居间费对应的不含税金额为");
    strTemp = "<p>居间费";
    strTemp += GetCutZeroDouble(m_djjf);
    strTemp += " - 增值税";
    strTemp += GetCutZeroDouble(m_dxgm_zzs);
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    dbhsjjf = m_djjf - m_dxgm_zzs;
    strTemp += GetCutZeroDouble(dbhsjjf);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    if (m_dhdgth_gs == 0.0) // 经营所得个税为0的情况
    {
        if (m_nzfms == 0)
        {
            vecContent.push_back("<pbegin>由于居间费不含税金额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dbhsjjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，未超过季度个税免税额度");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dmsed);
            strTemp += " × 3 = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dmsed*3);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，所以经营所得个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
        else
        {
            vecContent.push_back("<pbegin>由于居间费在");
            strTemp = "<p>";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度内分批发放，");
            strTemp = "<p>";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度的总免税额度为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dmsed);
            strTemp += "×3 × ";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dmsed*3*nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，居间费不含税金额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dbhsjjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，未超免税额度");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dmsed*3*nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，所以最终的经营所得个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
    }
    else // 要缴纳经营所得个税，经营所得个税不为0
    {
        if (m_nzfms == 0) // 一次性支付的
        {
            vecContent.push_back("<pbegin>居间费不含税金额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dbhsjjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元是一次性发放的，超过了季度个税免税额度");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dmsed);
            strTemp += " × 3 = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dmsed*3);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，所以经营所得个税为：");
            strTemp = "<p>(";
            strTemp += GetCutZeroDouble(dbhsjjf);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dmsed*3);
            strTemp += ") × ";
            strTemp += GetCutZeroDouble(m_dhdsl);
            strTemp += "% = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3)*m_dhdsl/100);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，");
            if (dbhsjjf-m_dmsed*3 <= 2000000)
            {
                vecContent.push_back("<p>减半之后是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3)*m_dhdsl/100);
                strTemp += " ÷ 2 = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3)*m_dhdsl/100/2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<p>由于居间费不含税金额-免税额度为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dbhsjjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(m_dmsed*3);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(dbhsjjf-m_dmsed*3);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，该值已经超了200万，只有200万以内的部分可以减半征收，所以减半之后是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3)*m_dhdsl/100);
                strTemp += " - (2000000×";
                strTemp += GetCutZeroDouble(m_dhdsl);
                strTemp += "%÷2) = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3)*m_dhdsl/100 - 2000000*m_dhdsl/100/2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
        else // 按季度分批支付的
        {
            vecContent.push_back("<pbegin>居间费是在");
            strTemp = "<p>";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度分批发放的，");
            strTemp = "<p>";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个季度的总免税额度为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dmsed);
            strTemp += "×3 × ";
            strValue.sprintf("%d", nSeasonCount);
            strTemp += strValue;
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dmsed*3*nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，居间费不含税金额");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dbhsjjf);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元超过了总免税额度");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dmsed*3*nSeasonCount);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，所以经营所得个税为：");
            strTemp = "<p>(";
            strTemp += GetCutZeroDouble(dbhsjjf);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dmsed*3*nSeasonCount);
            strTemp += ") × ";
            strTemp += GetCutZeroDouble(m_dhdsl);
            strTemp += "% = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3*nSeasonCount)*m_dhdsl/100);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，");
            if (dbhsjjf-m_dmsed*3*nSeasonCount <= 2000000)
            {
                vecContent.push_back("<p>减半之后是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3*nSeasonCount)*m_dhdsl/100);
                strTemp += " ÷ 2 = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3*nSeasonCount)*m_dhdsl/100/2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<p>由于居间费不含税金额-总免税额度为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dbhsjjf);
                strTemp += " - ";
                strTemp += GetCutZeroDouble(m_dmsed*3*nSeasonCount);
                strTemp += " = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(dbhsjjf-m_dmsed*3);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，该值已经超了200万，只有200万以内的部分可以减半征收，所以减半之后是");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3*nSeasonCount)*m_dhdsl/100);
                strTemp += " - (2000000×";
                strTemp += GetCutZeroDouble(m_dhdsl);
                strTemp += "%÷2) = ";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble((dbhsjjf-m_dmsed*3*nSeasonCount)*m_dhdsl/100 - 2000000*m_dhdsl/100/2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
    }

    vecContent.push_back("<pbegin>最后该核定个体户整体缴税为：");
    strTemp = "<p>增值税";
    strTemp += GetCutZeroDouble(m_dxgm_zzs);
    strTemp += " + 附加税";
    strTemp += GetCutZeroDouble(m_dxgm_fjs);
    strTemp += " + 经营所得个税";
    strTemp += GetCutZeroDouble(m_dhdgth_gs);
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    strTemp += GetCutZeroDouble(m_dxgm_zzs+m_dxgm_fjs+m_dhdgth_gs);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        vecContent.push_back("<p>发放居间费期间，个人缴纳的灵活就业社保和公积金为");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble((m_dsb+m_dgjj)*m_nmonth);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    double dds = m_djjf-(m_dxgm_zzs+m_dxgm_fjs+m_dhdgth_gs);
    vecContent.push_back("<p>所以最终居间费到手：");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_djjf);
    strTemp += " - ";
    strTemp += GetCutZeroDouble(m_dxgm_zzs+m_dxgm_fjs+m_dhdgth_gs);
    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        strTemp += " - ";
        strTemp += GetCutZeroDouble((m_dsb+m_dgjj)*m_nmonth);
        dds -= (m_dsb+m_dgjj)*m_nmonth;
    }
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    strTemp += GetCutZeroDouble(dds);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");
}

void ReportCZGTH(vector<QString> &vecContent)
{
    QString strTemp, strValue;
    double dlr = 0.0;
    int nTemp  = 0;
    int nTemp2 = 0;

    vecContent.push_back("<pbegin>");
    vecContent.push_back("<title#ff0000>注册查账个体户接收居间费的模式分析：");
    vecContent.push_back("<pbegin>查账个体户的增值税和附加税的计算方式与核定个体户相同，所以其增值税为：");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_dxgm_zzs);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元，附加税为：");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_dxgm_fjs);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");
    vecContent.push_back("<pbegin>查账个体户的经营所得个税的计算分两步，第一步是先计算出“利润”，见下图：");
    vecContent.push_back("<img>:/report/rep/czgth_gs_step1.png");
    vecContent.push_back("<pbegin>首先计算其“利润”");
    if (m_nsbgjjmode == 0)
        vecContent.push_back("<p>，由于该个人已经在其他单位上班了，其扣除项在其他单位上班已经扣除过，所以就不能在个体户交经营所得个税重复扣除");
    vecContent.push_back("<p>。利润 = ");
    strTemp = "<p>居间费";
    strTemp += GetCutZeroDouble(m_djjf);
    strTemp += " - 增值税";
    strTemp += GetCutZeroDouble(m_dxgm_zzs);
    strTemp += " - 附加税";
    strTemp += GetCutZeroDouble(m_dxgm_fjs);
    strTemp += " - 成本费用";
    strTemp += GetCutZeroDouble(m_dczgth_cb);
    if (m_nsbgjjmode != 0)
    {
        strTemp += " - 扣除项(5000×12";
        if (m_nsbgjjmode == 1)
        {
            if (m_dsb > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += "×12";
            }
            if (m_dgjj > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += "×12";
            }
        }
        if (m_dzxfjkc > 0.0)
        {
            strTemp += "+";
            strTemp += GetCutZeroDouble(m_dzxfjkc);
            strTemp += "×12";
        }
        strTemp += ") = ";
    }
    else
        strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    dlr = m_djjf-m_dxgm_zzs-m_dxgm_fjs-m_dczgth_cb;
    if (m_nsbgjjmode != 0)
    {
        dlr -= (5000+m_dzxfjkc)*12;
        if (m_nsbgjjmode == 1)
            dlr -= (m_dsb+m_dgjj)*12;
    }
    strTemp += GetCutZeroDouble(dlr);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");
    vecContent.push_back("<pbegin>查账个体户经营所得个税计算的第二步，见下图：");
    vecContent.push_back("<img>:/report/rep/czgth_gs_step2.png");
    if (dlr <= 0)
    {
        vecContent.push_back("<pbegin>由于利润");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dlr);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，小于等于0，所以最后个税为");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>。");
    }
    else
    {
        vecContent.push_back("<pbegin>利润");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dlr);
        vecContent.push_back(strTemp);
        GetGTHSL_KCS(dlr, nTemp, nTemp2);
        vecContent.push_back("<p>元，所处的税率档位为：");
        strTemp = "<p>";
        strValue.sprintf("%d\%", nTemp);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>，扣除数为：");
        strTemp = "<p>";
        strValue.sprintf("%d", nTemp2);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>。计算个税=");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dlr);
        strValue.sprintf(" × %d\% - %d = ", nTemp, nTemp2);
        strTemp += strValue;
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(dlr*nTemp/100-nTemp2);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        if (dlr <= 2000000)
        {
            vecContent.push_back("<p>减半征收之后是：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr*nTemp/100-nTemp2);
            strTemp += " ÷ 2 = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble((dlr*nTemp/100-nTemp2)/2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<p>由于利润");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>已超200万，只有200万以内的部分可以减半征收，所以减半之后是：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr*nTemp/100-nTemp2);
            strTemp += " - (2000000×35%-65500)÷2 = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dlr*nTemp/100-nTemp2 - (2000000*0.35-65500)/2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }

    vecContent.push_back("<pbegin>最后该查账个体户整体缴税为：");
    strTemp = "<p>增值税";
    strTemp += GetCutZeroDouble(m_dxgm_zzs);
    strTemp += " + 附加税";
    strTemp += GetCutZeroDouble(m_dxgm_fjs);
    strTemp += " + 经营所得个税";
    strTemp += GetCutZeroDouble(m_dczgth_gs);
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    strTemp += GetCutZeroDouble(m_dxgm_zzs+m_dxgm_fjs+m_dczgth_gs);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        vecContent.push_back("<p>发放居间费期间，个人缴纳的灵活就业社保和公积金为");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble((m_dsb+m_dgjj)*m_nmonth);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    double dds = m_djjf-(m_dxgm_zzs+m_dxgm_fjs+m_dczgth_gs)-m_dczgth_cb;
    vecContent.push_back("<p>所以最终居间费到手：");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_djjf);
    strTemp += " - ";
    strTemp += GetCutZeroDouble(m_dxgm_zzs+m_dxgm_fjs+m_dczgth_gs);
    strTemp += " - 成本费用";
    strTemp += GetCutZeroDouble(m_dczgth_cb);
    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        strTemp += " - ";
        strTemp += GetCutZeroDouble((m_dsb+m_dgjj)*m_nmonth);
        dds -= (m_dsb+m_dgjj)*m_nmonth;
    }
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    strTemp += GetCutZeroDouble(dds);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");
}

void ReportGDHH(vector<QString> &vecContent)
{
    QString strTemp, strValue;
    double dlr = 0.0;
    int nTemp  = 0;
    int nTemp2 = 0;

    vecContent.push_back("<pbegin>");
    vecContent.push_back("<title#ff0000>注册个人独资/合伙企业接收居间费的模式分析：");
    vecContent.push_back("<pbegin>个人独资/合伙企业的整体缴税与查账个体户类似，唯一的区别在于，个人独资/合伙企业");
    vecContent.push_back("<strong#ff0000>不能");
    vecContent.push_back("<p>享受利润200万以内，个税减半征收的优惠。");

    if (m_dczgth_cb == m_dgdhh_cb) // 两者的成本一样，收入一样，那么未减半的个税就是个独合伙的个税
    {
        vecContent.push_back("<pbegin>查账个体户未减半的个税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dgdhh_gs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，所以个人独资/合伙企业最终要缴纳的个税就是");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dgdhh_gs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }
    else
    {
        vecContent.push_back("<pbegin>先计算个人独资/合伙企业的“利润”");
        if (m_nsbgjjmode == 0)
            vecContent.push_back("<p>，由于该个人已经在其他单位上班了，其扣除项在其他单位上班已经扣除过，所以就不能在个人独资/合伙企业交经营所得个税重复扣除");
        vecContent.push_back("<p>。利润 = ");
        strTemp = "<p>居间费";
        strTemp += GetCutZeroDouble(m_djjf);
        strTemp += " - 增值税";
        strTemp += GetCutZeroDouble(m_dxgm_zzs);
        strTemp += " - 附加税";
        strTemp += GetCutZeroDouble(m_dxgm_fjs);
        strTemp += " - 成本费用";
        strTemp += GetCutZeroDouble(m_dgdhh_cb);
        if (m_nsbgjjmode != 0)
        {
            strTemp += " - 扣除项(5000×12";
            if (m_nsbgjjmode == 1)
            {
                if (m_dsb > 0.0)
                {
                    strTemp += "+";
                    strTemp += GetCutZeroDouble(m_dsb);
                    strTemp += "×12";
                }
                if (m_dgjj > 0.0)
                {
                    strTemp += "+";
                    strTemp += GetCutZeroDouble(m_dgjj);
                    strTemp += "×12";
                }
            }
            if (m_dzxfjkc > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dzxfjkc);
                strTemp += "×12";
            }
            strTemp += ") = ";
        }
        else
            strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        dlr = m_djjf-m_dxgm_zzs-m_dxgm_fjs-m_dgdhh_cb;
        if (m_nsbgjjmode != 0)
        {
            dlr -= (5000+m_dzxfjkc)*12;
            if (m_nsbgjjmode == 1)
                dlr -= (m_dsb+m_dgjj)*12;
        }
        strTemp += GetCutZeroDouble(dlr);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        if (dlr <= 0)
        {
            vecContent.push_back("<pbegin>由于利润");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，小于等于0，所以最后个税为");
            vecContent.push_back("<strong#ff0000>0");
            vecContent.push_back("<p>。");
        }
        else
        {
            vecContent.push_back("<pbegin>按照查账个体户的5级税率表，见下图：");
            vecContent.push_back("<img>:/report/rep/gth5jsl.png");
            vecContent.push_back("<pbegin>利润");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            vecContent.push_back(strTemp);
            GetGTHSL_KCS(dlr, nTemp, nTemp2);
            vecContent.push_back("<p>元，所处的税率档位为：");
            strTemp = "<p>";
            strValue.sprintf("%d\%", nTemp);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>，扣除数为：");
            strTemp = "<p>";
            strValue.sprintf("%d", nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>。计算个税=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dlr);
            strValue.sprintf(" × %d\% - %d = ", nTemp, nTemp2);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dlr*nTemp/100-nTemp2);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }

    vecContent.push_back("<pbegin>最后个人独资/合伙企业整体缴税为：");
    strTemp = "<p>增值税";
    strTemp += GetCutZeroDouble(m_dxgm_zzs);
    strTemp += " + 附加税";
    strTemp += GetCutZeroDouble(m_dxgm_fjs);
    strTemp += " + 经营所得个税";
    strTemp += GetCutZeroDouble(m_dgdhh_gs);
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    strTemp += GetCutZeroDouble(m_dxgm_zzs+m_dxgm_fjs+m_dgdhh_gs);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        vecContent.push_back("<p>发放居间费期间，个人缴纳的灵活就业社保和公积金为");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble((m_dsb+m_dgjj)*m_nmonth);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    double dds = m_djjf-(m_dxgm_zzs+m_dxgm_fjs+m_dgdhh_gs)-m_dgdhh_cb;
    vecContent.push_back("<p>所以最终居间费到手：");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_djjf);
    strTemp += " - ";
    strTemp += GetCutZeroDouble(m_dxgm_zzs+m_dxgm_fjs+m_dgdhh_gs);
    strTemp += " - 成本费用";
    strTemp += GetCutZeroDouble(m_dgdhh_cb);
    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        strTemp += " - ";
        strTemp += GetCutZeroDouble((m_dsb+m_dgjj)*m_nmonth);
        dds -= (m_dsb+m_dgjj)*m_nmonth;
    }
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    strTemp += GetCutZeroDouble(dds);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");
}

void ReportYXGS(vector<QString> &vecContent)
{
    QString strTemp, strValue;
    int nTemp  = 0;
    int nTemp2 = 0;
    double dnewgzgs  = 0.0;
    double dnewnzjgs = 0.0;
    double dTemp     = 0.0;
    double dnewgzynssde  = 0.0;
    double dnewnzjynssde = 0.0;

    vecContent.push_back("<pbegin>");
    vecContent.push_back("<title#ff0000>注册有限公司接收居间费的模式分析：");

    if (m_djjf <= 5000000) // 可以用小规模
    {
        vecContent.push_back("<pbegin>居间费");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，未超500万，可以注册");
        vecContent.push_back("<p>小规模公司");
        vecContent.push_back("<p>，小规模公司的增值税和个体户一样，都能享受季度30万内开具普票免征的优惠。"
                             "该公司的增值税为");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dxgm_zzs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，附加税为");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dxgm_fjs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，具体请参考“核定个体户”部分，关于增值税和附加税的计算描述。");
    }
    else
    {
        vecContent.push_back("<pbegin>居间费");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，已经超了500万，年收入超500万应该注册");
        vecContent.push_back("<p>一般纳税人");
        vecContent.push_back("<p>公司，一般纳税人公司对应的服务性收入，开具的增值税发票税率为6%，且");
        vecContent.push_back("<strong#ff0000>无法");
        vecContent.push_back("<p>享受季度30万内免征的优惠，所以此时应全额按");
        vecContent.push_back("<p>6%");
        vecContent.push_back("<p>缴纳增值税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf);
        strTemp += " ÷ (1+6%) × 6%  = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_djjf/1.06*0.06);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。另外，一般纳税人公司的附加税不能享受减半征收的优惠，所以其需要缴纳的附加税为：");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_djjf/1.06*0.06);
        strTemp += " × ";
        switch (m_nfjsmode)
        {
        case 0:
            strTemp += "12% = ";
            break;
        case 1:
            strTemp += "10% = ";
            break;
        case 2:
            strTemp += "6% = ";
            break;
        }
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        strTemp += GetCutZeroDouble(m_dyxgs_fjs);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    if (m_dyxgs_lbgz > 0.0)
    {
        vecContent.push_back("<pbegin>在当前公司给老板发固定的年薪");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(m_dyxgs_lbgz);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，该年薪应该拆分成发工资");
    }
    else
        vecContent.push_back("<pbegin>经测算，在当前公司应该给老板发工资");
    strTemp = "<p>";
    strTemp += GetCutZeroDouble(m_dyxgs_ygz*12);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元，发年终奖");
    strTemp = "<p>";
    strTemp +=  GetCutZeroDouble(m_dyxgs_nzj);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    if (m_dyxgs_ygz==0.0 && m_dyxgs_nzj==0.0) // 在当前单位没有给老板发工资
    {
        if (m_nsbgjjmode == 0)
            vecContent.push_back("<pbegin>由于在当前公司没有给老板发工资、年终奖，所以对老板个人在其他单位上班的工资个税不会产生影响。");
    }
    else
    {
        if (m_dnzjqt>0.0 && m_nsbgjjmode==0 && m_dyxgs_nzj>0.0)
        {
            vecContent.push_back("<p>注意，此时原来单位发的年终奖，最终个税汇算清缴时，应该并入到工资中");
            vecContent.push_back("<p>合并计税。");
        }

        if (m_nsbgjjmode == 0) // 原来有单位上班的，那么工资个税图之前肯定显示过，要看的是年终奖的图有没有显示过
        {
            if ((m_dyxgs_nzj>0.0 && m_dnzjqt>0.0) || (m_dyxgs_nzj==0.0 && m_dnzjqt>0.0 && m_byxgs_hbjs))
                vecContent.push_back("<pbegin>现在两家单位的工资，以及原来单位的年终奖应该合并计税，计算两家单位的工资部分的应纳税所得额为：");
            else
                vecContent.push_back("<pbegin>现在两家单位的工资应该合并计税，计算两家单位的工资部分的应纳税所得额为：");

            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dygzqt);
            strTemp += "×12+";
            strTemp += GetCutZeroDouble(m_dyxgs_ygz*12);
            if ((m_dyxgs_nzj>0.0 && m_dnzjqt>0.0) || (m_dyxgs_nzj==0.0 && m_dnzjqt>0.0 && m_byxgs_hbjs))
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dnzjqt);
            }
            strTemp += "-(5000×12";
            if (m_dsb > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dsb);
                strTemp += "×12";
            }
            if (m_dgjj > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dgjj);
                strTemp += "×12";
            }
            if (m_dzxfjkc > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dzxfjkc);
                strTemp += "×12";
            }
            strTemp += ")=";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dnewgzynssde = m_dygzqt*12+m_dyxgs_ygz*12-(5000+m_dsb+m_dgjj+m_dzxfjkc)*12;
            if ((m_dyxgs_nzj>0.0 && m_dnzjqt>0.0) || (m_dyxgs_nzj==0.0 && m_dnzjqt>0.0 && m_byxgs_hbjs))
                dnewgzynssde += m_dnzjqt;
            strTemp += GetCutZeroDouble(dnewgzynssde);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");

            if (dnewgzynssde <= 0.0)
            {
                vecContent.push_back("<pbegin>应纳税所得额");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dnewgzynssde);
                vecContent.push_back(strTemp);

                vecContent.push_back("<p>，");
                vecContent.push_back("<p>小于等于0");
                vecContent.push_back("<p>，那么工资个税为");
                vecContent.push_back("<strong#ff0000>0");
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<pbegin>按照工资7级税率表，见下图：");
                vecContent.push_back("<img>:/report/rep/gz7jsl.png"); // 原来上班的，工资图肯定显示过了
                vecContent.push_back("<pbegin>应纳税所得额");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dnewgzynssde);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>，所处的税率档位为：");
                GetGZSL_KCS(dnewgzynssde, nTemp, nTemp2);
                strTemp.sprintf("<p>%d\%", nTemp);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>，扣除数为：");
                strTemp.sprintf("<p>%d", nTemp2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>。");

                vecContent.push_back("<pbegin>那么，工资个税=");
                strTemp.sprintf("<p>");
                strTemp += GetCutZeroDouble(dnewgzynssde);
                strTemp += "×";
                strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
                strTemp += strValue;
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                dnewgzgs = dnewgzynssde*nTemp/100-nTemp2;
                strTemp += GetCutZeroDouble(dnewgzgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }

            if (m_dyxgs_nzj>0.0 && !m_byxgs_hbjs) // 现在要发年终奖，并且是单独计税
            {
                dnewnzjynssde = m_dyxgs_nzj;
                vecContent.push_back("<pbegin>现在公司发的年终奖");
            }
            else if (m_dyxgs_nzj==0.0 && m_dnzjqt>0.0 && !m_byxgs_hbjs) // 原来的年终奖应该单独计税
            {
                dnewnzjynssde = m_dnzjqt;
                vecContent.push_back("<pbegin>原来单位发的年终奖");
            }
            if (dnewnzjynssde > 0.0)
            {
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dnewnzjynssde);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元应该");
                vecContent.push_back("<strong#ff0000>单独计税");
                vecContent.push_back("<p>，按照年终奖7级税率表，");
                vecContent.push_back("<p>见下图：");
                vecContent.push_back("<img>:/report/rep/nzj7jsl.png");
                vecContent.push_back("<pbegin>");
                strTemp.sprintf("<p>");
                strTemp += GetCutZeroDouble(dnewnzjynssde);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>所处的税率档位为：");
                GetNZJSL_KCS(dnewnzjynssde, nTemp, nTemp2);
                strTemp.sprintf("<p>%d\%", nTemp);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>，扣除数为：");
                strTemp.sprintf("<p>%d", nTemp2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>。");

                vecContent.push_back("<pbegin>那么，年终奖个税=");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dnewnzjynssde);
                strTemp += "×";
                strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
                strTemp += strValue;
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                dnewnzjgs = dnewnzjynssde*nTemp/100-nTemp2;
                strTemp += GetCutZeroDouble(dnewnzjgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }

            if (dnewnzjgs > 0.0) // 年终奖单独计税
            {
                vecContent.push_back("<pbegin>所以，现在两家公司领取工资后，整体要缴的个税为：");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dnewgzgs);
                strTemp += "+";
                strTemp += GetCutZeroDouble(dnewnzjgs);
                strTemp += "=";
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(dnewgzgs + dnewnzjgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<pbegin>由于没有单独计税的年终奖，所以现在两家公司领取工资后，整体要缴的个税就是：");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(dnewgzgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
        else if (m_nsbgjjmode==1 || m_nsbgjjmode==2) // 原来是灵活就业社保的模式、以及原来不上班不交社保公积金的模式
        {
            vecContent.push_back("<pbegin>");
            vecContent.push_back("<pbegin>接下来计算，以老板的身份在公司领取工资，一年要交的个税：");
            if (m_byxgs_hbjs && m_dyxgs_nzj>0.0)
            {
                vecContent.push_back("<pbegin>在该单位取得的年终奖应该并入到工资");
                vecContent.push_back("<p>合并计税");
                vecContent.push_back("<p>。");
            }

            vecContent.push_back("<pbegin>先计算工资部分的应纳税所得额=");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dyxgs_ygz*12);
            if (m_byxgs_hbjs && m_dyxgs_nzj>0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dyxgs_nzj);
            }
            strTemp += "-(5000×12";
            if (m_nsbgjjmode == 1)
            {
                if (m_dsb > 0.0)
                {
                    strTemp += "+";
                    strTemp += GetCutZeroDouble(m_dsb);
                    strTemp += "÷3.5";
                    if (m_nmonth == 12)
                        strTemp += "×12";
                    else
                    {
                        strTemp += "×";
                        strValue.sprintf("%d", m_nmonth);
                        strTemp += strValue;
                        strTemp += "+";
                        strTemp += GetCutZeroDouble(m_dsb);
                        strTemp += "×";
                        strValue.sprintf("%d", 12-m_nmonth);
                        strTemp += strValue;
                    }
                }
                if (m_dgjj > 0.0)
                {
                    strTemp += "+";
                    strTemp += GetCutZeroDouble(m_dgjj);
                    strTemp += "÷2";
                    if (m_nmonth == 12)
                        strTemp += "×12";
                    else
                    {
                        strTemp += "×";
                        strValue.sprintf("%d", m_nmonth);
                        strTemp += strValue;
                        strTemp += "+";
                        strTemp += GetCutZeroDouble(m_dgjj);
                        strTemp += "×";
                        strValue.sprintf("%d", 12-m_nmonth);
                        strTemp += strValue;
                    }
                }
            }
            if (m_dzxfjkc > 0.0)
            {
                strTemp += "+";
                strTemp += GetCutZeroDouble(m_dzxfjkc);
                strTemp += "×12";
            }
            strTemp += ")=";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            dTemp = m_dyxgs_ygz*12-60000-m_dzxfjkc*12;
            if (m_dyxgs_nzj>0.0 && m_byxgs_hbjs)
                dTemp += m_dyxgs_nzj;
            if (m_nsbgjjmode == 1)
                dTemp -= ((m_dsb+m_dgjj)*(12-m_nmonth)+(m_dsb/3.5+m_dgjj/2)*m_nmonth); // 上班期间扣个人的部分，交灵活就业扣全部的
            strTemp += GetCutZeroDouble(dTemp);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
            if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
                vecContent.push_back("<p>注意，在单位上班时，社保公积金只有个人承担的部分可以扣除；但是个人交灵活就业社保和公积金时，个人每月缴纳的社保公积金可以全额税前扣除。");

            vecContent.push_back("<pbegin>参照工资的7级税率表，见下图：");
            vecContent.push_back("<img>:/report/rep/gz7jsl.png");

            if (dTemp <= 0.0)
            {
                vecContent.push_back("<pbegin>由于当前计算出的应纳税所得额，");
                vecContent.push_back("<p>小于等于0");
                vecContent.push_back("<p>，所以工资部分的个税为");
                vecContent.push_back("<strong#ff0000>0");
                vecContent.push_back("<p>元。");
            }
            else
            {
                vecContent.push_back("<pbegin>当前应纳税所得额");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dTemp);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，所处的税率档位为：");
                GetGZSL_KCS(dTemp, nTemp, nTemp2);
                strTemp.sprintf("<p>%d\%", nTemp);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>，扣除数为：");
                strTemp.sprintf("<p>%d", nTemp2);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>。");
                vecContent.push_back("<pbegin>那么，工资个税=");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dTemp);
                strValue.sprintf("×%d\%-%d=", nTemp, nTemp2);
                strTemp += strValue;
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                dnewgzgs = dTemp*nTemp/100-nTemp2;
                strTemp += GetCutZeroDouble(dnewgzgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }

            if (m_dyxgs_nzj>0.0 && !m_byxgs_hbjs)
            {
                vecContent.push_back("<pbegin>");
                vecContent.push_back("<pbegin>年终奖的税率表如下：");
                vecContent.push_back("<img>:/report/rep/nzj7jsl.png"); // 年终奖图之前肯定也没显示过，这里显示了，就标记
                vecContent.push_back("<pbegin>参照上图的税率档位，年终奖个税=");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dyxgs_nzj);
                strTemp += "×";
                GetNZJSL_KCS(m_dyxgs_nzj, nTemp, nTemp2);
                strValue.sprintf("%d\%-%d=", nTemp, nTemp2);
                strTemp += strValue;
                vecContent.push_back(strTemp);
                strTemp = "<strong#ff0000>";
                dnewnzjgs = m_dyxgs_nzj*nTemp/100-nTemp2;
                strTemp += GetCutZeroDouble(dnewnzjgs);
                strTemp += "元。";
                vecContent.push_back(strTemp);
            }

            vecContent.push_back("<pbegin>老板在有限公司领取工资后，现在要缴纳的个税为");
            if (dnewnzjgs > 0.0)
            {
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dnewgzgs);
                strTemp += " + ";
                strTemp += GetCutZeroDouble(dnewnzjgs);
                strTemp += " = ";
                vecContent.push_back(strTemp);
            }
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dnewgzgs+dnewnzjgs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }

    double ddwsbgjj = 0.0;
    if (m_nsbgjjmode==1 && (m_dsb>0.0||m_dgjj>0.0))
    {
        vecContent.push_back("<pbegin>老板在当前公司领取工资，在当前公司发放社保公积金，社保公积金其中单位承担的部分，"
                             "也可以作为费用税前扣除，计算单位承担的部分为： ");
        strTemp = "<p>(";
        strTemp += GetCutZeroDouble(m_dsb);
        strTemp += "÷3.5×2.5 + ";
        strTemp += GetCutZeroDouble(m_dgjj);
        strTemp += "÷2) × ";
        strValue.sprintf("%d", m_nmonth);
        strTemp += strValue;
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        ddwsbgjj = m_dsb/3.5*2.5*m_nmonth+m_dgjj/2*m_nmonth;
        strTemp += GetCutZeroDouble(ddwsbgjj);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }

    vecContent.push_back("<pbegin>");
    vecContent.push_back("<pbegin>企业除了交增值税和附加税以外，大的税种主要还有");
    vecContent.push_back("<p>“企业所得税”");
    vecContent.push_back("<p>和");
    vecContent.push_back("<p>“分红个税”");
    vecContent.push_back("<p>，这两类税的计算步骤有三步，第一步见下图：");
    vecContent.push_back("<img>:/report/rep/qyjs_step1.png");
    vecContent.push_back("<pbegin>接下来计算，该公司的利润情况，利润=");
    strTemp = "<p>总收入";
    strTemp += GetCutZeroDouble(m_djjf);
    strTemp += " - 增值税";
    strTemp += GetCutZeroDouble(m_dyxgs_zzs);
    strTemp += " - 附加税";
    strTemp += GetCutZeroDouble(m_dyxgs_fjs);
    strTemp += " - 老板工资";
    strTemp += GetCutZeroDouble(m_dyxgs_ygz*12);
    strTemp += " - 老板年终奖";
    strTemp += GetCutZeroDouble(m_dyxgs_nzj);
    strTemp += " - 成本费用";
    strTemp += GetCutZeroDouble(m_dyxgs_cb);
    if (m_nsbgjjmode==1 && (m_dsb>0.0 || m_dgjj>0.0)) // 以前灵活就业，现在转到本单位上班
    {
        strTemp += " - 单位给老板的承担的社保公积金";
        strTemp += GetCutZeroDouble(m_dsb/3.5*2.5*m_nmonth+m_dgjj/2*m_nmonth);
    }
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    double dlr = m_djjf-m_dyxgs_zzs-m_dyxgs_fjs-m_dyxgs_ygz*12-m_dyxgs_nzj-m_dyxgs_cb;
    if (m_nsbgjjmode==1 && (m_dsb>0.0 || m_dgjj>0.0))
        dlr -= (m_dsb/3.5*2.5*m_nmonth+m_dgjj/2*m_nmonth);
    strTemp += GetCutZeroDouble(dlr);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    vecContent.push_back("<pbegin>企业缴税计算的第二步，见下图：");
    vecContent.push_back("<img>:/report/rep/qyjs_step2.png");
    if (dlr <= 0.0)
    {
        vecContent.push_back("<pbegin>由于利润");
        vecContent.push_back("<p>≤0");
        vecContent.push_back("<p>，即企业处于");
        vecContent.push_back("<p>亏损");
        vecContent.push_back("<p>的状态，所以相应的企业所得税为");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>。");
    }
    else if (dlr <= 3000000)
    {
        vecContent.push_back("<pbegin>利润未超300万，属于");
        vecContent.push_back("<p>小型微利企业");
        vecContent.push_back("<p>，简称小微企业，企业所得税按");
        vecContent.push_back("<p>5%");
        vecContent.push_back("<p>进行征收，");
    }
    else
    {
        vecContent.push_back("<pbegin>利润超过了300万，");
        vecContent.push_back("<strong#ff0000>不属于");
        vecContent.push_back("<p>小型微利企业，而应该按照一般企业的");
        vecContent.push_back("<p>25%");
        vecContent.push_back("<p>税率缴纳企业所得税，");
    }

    double dsds = 0.0;
    double dfh  = 0.0;
    if (dlr > 0.0)
    {
        vecContent.push_back("<p>企业所得税=");
        strTemp = "<p>";
        strTemp += GetCutZeroDouble(dlr);
        strTemp += " × ";
        strTemp += (dlr<=3000000)?"5%":"25%";
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        dsds = dlr*((dlr<=3000000)?0.05:0.25);
        strTemp += GetCutZeroDouble(dlr*((dlr<=3000000)?0.05:0.25));
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");

        vecContent.push_back("<pbegin>企业缴税计算的第三步，见下图：");
        vecContent.push_back("<img>:/report/rep/qyjs_step3.png");
        vecContent.push_back("<pbegin>扣除掉企业所得税之后的净利润为：");
        strTemp = "<p>利润";
        strTemp += GetCutZeroDouble(dlr);
        strTemp += " - 企业所得税";
        strTemp += GetCutZeroDouble(dsds);
        strTemp += " = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        double djlr = dlr - dsds;
        strTemp += GetCutZeroDouble(djlr);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元，老板提取净利润，需通过");
        vecContent.push_back("<strong#ff0000>分红");
        vecContent.push_back("<p>的方式，需按");
        vecContent.push_back("<p>20%");
        vecContent.push_back("<p>缴纳分红个税，即分红个税=");
        strTemp = "<p>净利润";
        strTemp += GetCutZeroDouble(djlr);
        strTemp += " × 20% = ";
        vecContent.push_back(strTemp);
        strTemp = "<strong#ff0000>";
        dfh = djlr * 0.2;
        strTemp += GetCutZeroDouble(djlr*0.2);
        vecContent.push_back(strTemp);
        vecContent.push_back("<p>元。");
    }
    else
    {
        vecContent.push_back("<pbegin>企业缴税计算的第三步，见下图：");
        vecContent.push_back("<img>:/report/rep/qyjs_step3.png");
        vecContent.push_back("<pbegin>由于企业处于");
        vecContent.push_back("<p>亏损");
        vecContent.push_back("<p>状态，利润≤0，企业所得税为");
        vecContent.push_back("<p>0");
        vecContent.push_back("<p>，所以相应的净利润也");
        vecContent.push_back("<p>≤0");
        vecContent.push_back("<p>，最后的分红个税也为");
        vecContent.push_back("<strong#ff0000>0");
        vecContent.push_back("<p>。");
    }

    double dalljs = 0.0;
    vecContent.push_back("<pbegin>公司整体缴税为：");
    strTemp = "<p>增值税";
    strTemp += GetCutZeroDouble(m_dyxgs_zzs);
    strTemp += " + 附加税";
    strTemp += GetCutZeroDouble(m_dyxgs_fjs);
    strTemp += " + 老板工资年终奖个税";
    strTemp += GetCutZeroDouble(dnewgzgs+dnewnzjgs);
    strTemp += " + 所得税";
    strTemp += GetCutZeroDouble(dsds);
    strTemp += " + 分红个税";
    strTemp += GetCutZeroDouble(dfh);
    strTemp += " = ";
    vecContent.push_back(strTemp);
    strTemp = "<strong#ff0000>";
    dalljs = m_dyxgs_zzs+m_dyxgs_fjs+dnewgzgs+dnewnzjgs+dsds+dfh;
    strTemp += GetCutZeroDouble(dalljs);
    vecContent.push_back(strTemp);
    vecContent.push_back("<p>元。");

    if (m_nsbgjjmode == 0) // 原来有在其他单位上班，并且交了个税的
    {
        if (m_dyxgs_ygz>0.0 || m_dyxgs_nzj>0.0) // 当前公司不发工资
        {
            if (dalljs == m_dgz_oldgs)
            {
                vecContent.push_back("<p>与之前单独在其他单位上班缴纳的个税");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                if (m_dyxgs_cb == 0.0)
                    vecContent.push_back("<p>元，没有产生变化，相当于居间费无需缴纳任何税费，居间费最终到手");
                else
                    vecContent.push_back("<p>元，没有产生变化，相当于居间费无需缴纳任何税费，扣除掉成本费用，居间费最终到手");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-m_dyxgs_cb);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else if (dalljs > m_dgz_oldgs)
            {
                vecContent.push_back("<p>相比较之前单独在其他单位上班缴纳的个税");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，上涨了");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(dalljs-m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，相当于付出了");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(dalljs-m_dgz_oldgs);
                vecContent.push_back(strTemp);
                if (m_dyxgs_cb == 0.0)
                    vecContent.push_back("<p>元就可以拿到居间费，居间费最终到手");
                else
                    vecContent.push_back("<p>元就可以拿到居间费，扣除掉成本费用，居间费最终到手");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-(dalljs-m_dgz_oldgs)-m_dyxgs_cb);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
            else if (dalljs < m_dgz_oldgs)
            {
                vecContent.push_back("<p>相比较之前单独在其他单位上班缴纳的个税");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，下降了");
                strTemp = "<p>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs-dalljs);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元，相当于少交了");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_dgz_oldgs-dalljs);
                vecContent.push_back(strTemp);
                if (m_dyxgs_cb == 0.0)
                    vecContent.push_back("<p>元的税，居间费最终到手");
                else
                    vecContent.push_back("<p>元的税，扣除掉成本费用，居间费最终到手");
                strTemp = "<strong#ff0000>";
                strTemp += GetCutZeroDouble(m_djjf-(m_dgz_oldgs-dalljs)-m_dyxgs_cb);
                vecContent.push_back(strTemp);
                vecContent.push_back("<p>元。");
            }
        }
        else
        {
            vecContent.push_back("<p>由于当前公司没有发工资和年终奖，所以对原来公司的个税没有产生影响，当前公司整体缴税为");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(dalljs);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，相当于付出了");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(dalljs);
            vecContent.push_back(strTemp);
            if (m_dyxgs_cb == 0.0)
                vecContent.push_back("<p>元就可以拿到居间费，居间费最终到手");
            else
                vecContent.push_back("<p>元就可以拿到居间费，扣除掉成本费用，居间费最终到手");
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-dalljs-m_dyxgs_cb);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
    else
    {
        if (m_nsbgjjmode == 1)
        {
            vecContent.push_back("<p>另外成立公司的这");
            strTemp = "<p>";
            strValue.sprintf("%d", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>个月期间，老板个人发工资需要扣除的社保公积金，以及单位方面承担的社保公积金，其总费用是：");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_dsb);
            strTemp += "×";
            strValue.sprintf("%d + ", m_nmonth);
            strTemp += strValue;
            strTemp += GetCutZeroDouble(m_dgjj);
            strTemp += "×";
            strValue.sprintf("%d = ", m_nmonth);
            strTemp += strValue;
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_dsb*m_nmonth+m_dgjj*m_nmonth);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元，居间费最终到手");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(dalljs);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(m_dsb*m_nmonth+m_dgjj*m_nmonth);
            strTemp += " - 成本费用";
            strTemp += GetCutZeroDouble(m_dyxgs_cb);
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-dalljs-m_dsb*m_nmonth-m_dgjj*m_nmonth-m_dyxgs_cb);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
        else
        {
            vecContent.push_back("<p>居间费最终到手");
            strTemp = "<p>";
            strTemp += GetCutZeroDouble(m_djjf);
            strTemp += " - ";
            strTemp += GetCutZeroDouble(dalljs);
            strTemp += " - 成本费用";
            strTemp += GetCutZeroDouble(m_dyxgs_cb);
            strTemp += " = ";
            vecContent.push_back(strTemp);
            strTemp = "<strong#ff0000>";
            strTemp += GetCutZeroDouble(m_djjf-dalljs-m_dyxgs_cb);
            vecContent.push_back(strTemp);
            vecContent.push_back("<p>元。");
        }
    }
}
