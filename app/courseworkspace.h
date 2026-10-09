#ifndef COURSEWORKSPACE_H
#define COURSEWORKSPACE_H

#include <QUrl>
#include <QWidget>

class QLabel;

class CourseWorkspace : public QWidget
{
    Q_OBJECT

public:
    explicit CourseWorkspace(QWidget* parent = nullptr, const QString& catalogPath = QString());
    void ShowOpenError();

signals:
    void OpenRequested(const QUrl& url);

private:
    QLabel* m_openStatus = nullptr;
};

#endif // COURSEWORKSPACE_H
