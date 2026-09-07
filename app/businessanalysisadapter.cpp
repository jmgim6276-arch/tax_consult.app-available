#include "businessanalysisadapter.h"

#include <QFile>
#include <QFileInfo>

#ifdef CAISHUI_BUSINESS_ENGINE
#include "legacybusinessanalysisadapter.h"
#endif

namespace
{
class UnavailableBusinessAnalysisAdapter : public BusinessAnalysisAdapter
{
public:
    AnalysisValidationResult Validate(const QString& moduleId,
                                       const QStringList& filePaths,
                                       const AnalysisParameters& parameters) override
    {
        if (!parameters.IsComplete())
            return AnalysisValidationResult(false, QStringLiteral("请先完整选择分析参数"));

        if (filePaths.isEmpty())
            return AnalysisValidationResult(false, QStringLiteral("没有收到待分析文件"));

        for (const QString& filePath : filePaths)
        {
            const QFileInfo fileInfo(filePath);
            if (!fileInfo.exists() || !fileInfo.isFile())
            {
                return AnalysisValidationResult(
                    false,
                    QStringLiteral("找不到文件：%1").arg(QFileInfo(filePath).fileName()));
            }

            QFile file(filePath);
            if (!file.open(QIODevice::ReadOnly))
            {
                return AnalysisValidationResult(
                    false,
                    QStringLiteral("无法读取文件：%1").arg(fileInfo.fileName()));
            }
        }

        return AnalysisValidationResult(false, UnavailableMessage(moduleId));
    }

    AnalysisGenerationResult Generate(const QString& moduleId,
                                       const QStringList&,
                                       const AnalysisParameters&) override
    {
        return AnalysisGenerationResult(false, QString(), UnavailableMessage(moduleId));
    }

private:
    QString UnavailableMessage(const QString& moduleId) const
    {
        if (moduleId == QStringLiteral("financial-statements"))
        {
            return QStringLiteral(
                "文件可读取，但当前构建未启用真实财务报表引擎；请使用业务版并配置 LibXL 授权与业务参数");
        }
        if (moduleId == QStringLiteral("purchase-sales-invoices"))
        {
            return QStringLiteral(
                "文件可读取，但真实进销项发票引擎尚未就绪：当前源码缺少发票导入控制器");
        }
        return QStringLiteral("该分析模块尚未安装业务实现");
    }
};
}

BusinessAnalysisAdapter* CreateBusinessAnalysisAdapter()
{
#ifdef CAISHUI_BUSINESS_ENGINE
    return new LegacyBusinessAnalysisAdapter();
#else
    return new UnavailableBusinessAnalysisAdapter();
#endif
}
