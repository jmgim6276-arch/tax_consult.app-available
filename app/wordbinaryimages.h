#ifndef WORDBINARYIMAGES_H
#define WORDBINARYIMAGES_H
#include <QDataStream>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QVector>

// Private handoff in one managed export directory. Image numbers index validated
// offsets; the presentation cannot supply host paths or claim arbitrary lengths.
class WordBinaryImages {
    QFile source;
    struct Part {
        qint64 offset;
        quint32 bytes;
    };
    QVector<Part> parts;

public:
    bool open(const QString& path, QJsonObject& response)
    {
        source.setFileName(path);
        if (!source.open(QIODevice::ReadOnly) || source.size() > 128LL * 1024 * 1024
            || source.read(8) != QByteArray("SCMWP14\0", 8))
            return false;
        QDataStream stream(&source);
        stream.setByteOrder(QDataStream::LittleEndian);
        quint32 jsonSize = 0, count = 0;
        stream >> jsonSize >> count;
        if (!jsonSize || jsonSize > 64 * 1024 * 1024 || count > 200 || jsonSize > source.bytesAvailable())
            return false;
        QJsonParseError parsed;
        auto json = QJsonDocument::fromJson(source.read(jsonSize), &parsed);
        if (parsed.error != QJsonParseError::NoError || !json.isObject())
            return false;
        for (quint32 i = 0; i < count; ++i) {
            quint32 len = 0;
            stream >> len;
            if (!len || len > 18 * 1024 * 1024 || len > source.bytesAvailable())
                return false;
            parts.append({ source.pos(), len });
            if (!source.seek(source.pos() + len))
                return false;
        }
        if (stream.status() != QDataStream::Ok || !source.atEnd())
            return false;
        response = json.object();
        return true;
    }
    QByteArray png(int i)
    {
        if (i < 0 || i >= parts.size())
            return {};
        const auto p = parts.at(i);
        if (!source.seek(p.offset))
            return {};
        auto data = source.read(p.bytes);
        return data.size() == int(p.bytes) ? data : QByteArray();
    }
    int count() const { return parts.size(); }
};
#endif
