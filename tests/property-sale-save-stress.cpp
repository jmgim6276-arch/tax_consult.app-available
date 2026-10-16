#include <QCoreApplication>
#include <QTemporaryDir>
#include <QSaveFile>
#include <QFile>
#include <QFileInfo>
#include <QDebug>
#include <cstdio>
int main(int argc,char** argv) {
    QCoreApplication app(argc,argv);QTemporaryDir dir;dir.setAutoRemove(false);
    QByteArray bytes("<html><body>");bytes+=QByteArray(8000,'X');bytes+="</body></html>";
    for(int i=0;i<600;++i) {
        const QString path=dir.filePath(argc>1?QString("complete-%1.html").arg(i):QString("complete.html"));
        QSaveFile file(path);
        if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit()) {
            fprintf(stderr,"SAVE-PROBE fail i=%d error=%s path=%s permissions=%x\n",i,file.errorString().toUtf8().constData(),path.toUtf8().constData(),int(QFileInfo(path).permissions()));return 1;
        }
        QFile saved(path);if(!saved.open(QIODevice::ReadOnly)||saved.readAll()!=bytes)return 2;
    }
    fprintf(stderr,"SAVE-PROBE 600 writes+full reads passed %s\n",dir.path().toUtf8().constData());
}
