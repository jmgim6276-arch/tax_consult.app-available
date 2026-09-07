#include "stepindicator.h"

#include <QPainter>
#include <QPaintEvent>

StepIndicator::StepIndicator(QWidget* parent)
    : QWidget(parent),
      m_stage(0)
{
    setMinimumHeight(78);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setAccessibleName(QStringLiteral("报告生成步骤"));
    setAccessibleDescription(QStringLiteral("当前进度：0/3"));
}

void StepIndicator::SetStage(int stage)
{
    const int boundedStage = qBound(0, stage, 3);
    if (m_stage == boundedStage)
        return;

    m_stage = boundedStage;
    setAccessibleDescription(QStringLiteral("当前进度：%1/3").arg(m_stage));
    update();
}

int StepIndicator::Stage() const
{
    return m_stage;
}

void StepIndicator::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)

    static const QString labels[] = {
        QStringLiteral("上传文件"),
        QStringLiteral("数据校验"),
        QStringLiteral("生成报告")
    };

    const QColor accent("#1F6FEB");
    const QColor text("#3E4854");
    const QColor muted("#9AA3AE");
    const QColor line("#D9DEE5");
    const int circleRadius = 15;
    const int centerY = 23;
    const int leftInset = 44;
    const int rightInset = 44;
    const qreal interval = (width() - leftInset - rightInset) / 2.0;

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    for (int index=0; index<2; ++index)
    {
        const QPointF start(leftInset + interval * index + circleRadius + 8, centerY);
        const QPointF end(leftInset + interval * (index + 1) - circleRadius - 8, centerY);
        painter.setPen(QPen(index < m_stage ? accent : line, 2));
        painter.drawLine(start, end);
    }

    QFont numberFont = font();
    numberFont.setBold(true);
    numberFont.setPixelSize(14);
    QFont labelFont = font();
    labelFont.setPixelSize(14);
    labelFont.setBold(true);

    for (int index=0; index<3; ++index)
    {
        const QPointF center(leftInset + interval * index, centerY);
        const bool completed = index < m_stage;
        const bool active = index == qMin(m_stage, 2);

        painter.setPen(QPen(completed || active ? accent : muted, 2));
        painter.setBrush(completed ? accent : QColor("#FFFFFF"));
        painter.drawEllipse(center, circleRadius, circleRadius);

        painter.setFont(numberFont);
        painter.setPen(completed ? QColor("#FFFFFF") : (active ? accent : text));
        painter.drawText(QRectF(center.x() - circleRadius,
                                center.y() - circleRadius,
                                circleRadius * 2,
                                circleRadius * 2),
                         Qt::AlignCenter,
                         QString::number(index + 1));

        painter.setFont(labelFont);
        painter.setPen(completed || active ? accent : text);
        painter.drawText(QRectF(center.x() - interval / 2.0,
                                center.y() + 24,
                                interval,
                                26),
                         Qt::AlignHCenter | Qt::AlignTop,
                         labels[index]);
    }
}
