#pragma once
#include <QMap>
#include <QTranslator>

class DesktopButtonTranslator : public QTranslator
{
public:
    bool isEmpty() const override {return false;}
    QString translate(const char* context,const char* source,const char*,int) const override
    {
        const QByteArray c(context);
        if(c!="QPlatformTheme" && c!="QDialogButtonBox" && c!="QMessageBox" && c!="QFileDialog")return {};
        static const QMap<QString,QString> labels={{"OK","确定"},{"Cancel","取消"},{"Yes","是"},{"No","否"},{"Close","关闭"},
            {"Show Details...","展开详情…"},{"Hide Details...","收起详情"},{"Show Details","展开详情…"},{"Hide Details","收起详情"},
            {"Save","保存"},{"Open","打开"},{"Apply","应用"},{"Reset","重置"},{"Help","帮助"},{"Discard","放弃"},
            {"Yes to All","全部是"},{"No to All","全部否"},{"Save All","全部保存"},{"Restore Defaults","恢复默认值"},
            {"Abort","中止"},{"Retry","重试"},{"Ignore","忽略"},{"File name:","文件名："},{"Files of type:","文件类型："},
            {"Look in:","查找范围："},{"Save in:","保存位置："},{"File type:","文件类型："},{"Choose","选择"},
            {"%1 already exists.\nDo you want to replace it?","%1 已存在。\n是否替换？"}};
        return labels.value(QString::fromUtf8(source).remove('&'));
    }
};
