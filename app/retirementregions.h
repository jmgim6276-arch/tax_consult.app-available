#pragma once

#include <QDialog>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScreen>
#include <QVBoxLayout>

// Issue70 R8: region names/layout transcribed from the supplied recording.
// This is a geography selector, not a table of pension calculation amounts.
namespace RetirementUi {
struct RegionRow { QString group; QStringList regions; };
inline QList<RegionRow> RegionRows()
{
    return {
        {QStringLiteral("华北"),{QStringLiteral("北京"),QStringLiteral("天津"),QStringLiteral("河北"),QStringLiteral("山西"),QStringLiteral("内蒙古")}},
        {QStringLiteral("东北"),{QStringLiteral("辽宁-沈阳"),QStringLiteral("辽宁-大连"),QStringLiteral("辽宁-其他")}},
        {QString(),{QStringLiteral("吉林-长春"),QStringLiteral("吉林(除长春外)"),QStringLiteral("黑龙江")}},
        {QStringLiteral("华东"),{QStringLiteral("上海"),QStringLiteral("江苏"),QStringLiteral("浙江"),QStringLiteral("安徽"),QStringLiteral("福建"),QStringLiteral("江西"),QStringLiteral("山东")}},
        {QStringLiteral("华南"),{QStringLiteral("广东(除深圳外)"),QStringLiteral("深圳"),QStringLiteral("广西"),QStringLiteral("海南")}},
        {QStringLiteral("华中"),{QStringLiteral("河南"),QStringLiteral("湖南")}},
        {QString(),{QStringLiteral("湖北-武汉和省直")}},
        {QString(),{QStringLiteral("湖北-黄石、十堰、襄阳、宜昌、荆门、随州、恩施")}},
        {QString(),{QStringLiteral("湖北-荆州、鄂州、孝感、黄冈、咸宁、仙桃、天门、潜江、神农架")}},
        {QStringLiteral("西南"),{QStringLiteral("重庆"),QStringLiteral("四川"),QStringLiteral("贵州"),QStringLiteral("云南"),QStringLiteral("西藏")}},
        {QStringLiteral("西北"),{QStringLiteral("陕西"),QStringLiteral("甘肃"),QStringLiteral("青海"),QStringLiteral("宁夏"),QStringLiteral("新疆")}}
    };
}

inline QStringList RegionIds()
{
    // Stable API identifiers in the same order as RegionRows (Issue72 contract).
    return {"beijing","tianjin","hebei","shanxi","inner-mongolia",
        "liaoning-shenyang","liaoning-dalian","liaoning-other","jilin-changchun","jilin-other","heilongjiang",
        "shanghai","jiangsu","zhejiang","anhui","fujian","jiangxi","shandong",
        "guangdong-other","shenzhen","guangxi","hainan","henan","hunan",
        "hubei-wuhan-provincial","hubei-group-two","hubei-group-three",
        "chongqing","sichuan","guizhou","yunnan","tibet","shaanxi","gansu","qinghai","ningxia","xinjiang"};
}

class RegionDialog : public QDialog {
public:
    RegionDialog(const QString& selected,QWidget* parent=nullptr):QDialog(parent,Qt::Popup),m_selected(selected)
    {
        setObjectName("retirementRegionDialog");
        setWindowTitle(QStringLiteral("选择退休地区"));
        setStyleSheet(QStringLiteral(
            "QDialog#retirementRegionDialog{background:#FFFFFF;border:1px solid #9ABFE5;}"
            "QLabel{color:#164B82;font-size:13px;font-weight:600;}"
            "QPushButton{background:#FFFFFF;color:#163A5F;border:1px solid #D4E2EF;border-radius:3px;min-height:0;padding:0 7px;font-size:12px;}"
            "QPushButton:hover{background:#EAF3FC;border-color:#1768B3;}"
            "QPushButton:checked{background:#1768B3;color:#FFFFFF;border-color:#1768B3;}"
            "QPushButton:focus{border:2px solid #1768B3;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(14,12,14,12);root->setSpacing(7);
        int index=0;
        for(const RegionRow& row:RegionRows()) {
            auto line=new QHBoxLayout;line->setSpacing(7);
            auto group=new QLabel(row.group,this);group->setFixedWidth(40);line->addWidget(group);
            for(const QString& name:row.regions) {
                auto button=new QPushButton(name,this);button->setObjectName("retirementRegion_"+QString::number(index++));
                button->setProperty("regionName",name);button->setCheckable(true);button->setChecked(selected==name);
                button->setMinimumHeight(25);button->setAccessibleName(name);line->addWidget(button);
                connect(button,&QPushButton::clicked,this,[this,name](){m_selected=name;accept();});
            }
            if(row.regions.size()!=1)line->addStretch();
            root->addLayout(line);
        }
        setFixedWidth(575);adjustSize();
    }
    QString Selection() const {return m_selected;}
    void PlaceBelow(QWidget* anchor)
    {
        QPoint point=anchor->mapToGlobal(QPoint(0,anchor->height()));
        QScreen* screen=QGuiApplication::primaryScreen();
        for(QScreen* candidate:QGuiApplication::screens())if(candidate->geometry().contains(point)){screen=candidate;break;}
        const QRect area=screen->availableGeometry();
        point.setX(qMax(area.left(),qMin(point.x(),area.right()-width()+1)));
        if(point.y()+height()>area.bottom()+1)point.setY(anchor->mapToGlobal(QPoint(0,0)).y()-height());
        point.setY(qMax(area.top(),point.y()));move(point);
    }
private:
    QString m_selected;
};
}
