#ifndef REPORTWORDARCHIVE_H
#define REPORTWORDARCHIVE_H

#include <QBuffer>
#include <QCryptographicHash>
#include <QDataStream>
#include <QFile>
#include <QVector>
#include <QtGui/private/qzipreader_p.h>
#include <zlib.h>

// A DOCX has few, fixed ASCII part names and a 128 MiB product limit. Keep
// only the directory in memory. The built-in Qt 5.9 ZIP writer reads each
// entire QIODevice into a QByteArray, including the largest XML part.
class ReportWordArchive {
public:
    explicit ReportWordArchive(QIODevice& device) : output(device) {}

    bool add(const QString& name, const QByteArray& data) {
        QBuffer buffer;
        buffer.setData(data);
        return buffer.open(QIODevice::ReadOnly) && add(name, buffer);
    }

    bool add(const QString& name, QIODevice& input) {
        const qint64 length = input.size();
        if (length < 0 || !input.seek(0)) return false;
        if (length > limit-totalSize) { exceedsLimit=true; return false; }
        Entry entry;
        entry.name = name.toLatin1();
        entry.offset = quint32(output.pos());
        entry.length = quint32(length);
        // PNG data has already been compressed.
        entry.method = name.endsWith(".png") ? 0 : 8;
        const QByteArray initial = localHeader(entry);
        if (!put(initial)) return false;
        entry.dataOffset = quint32(output.pos());
        z_stream stream = {};
        if (entry.method && deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED,
                                         -MAX_WBITS, 8, Z_DEFAULT_STRATEGY) != Z_OK) return false;
        const bool ok = writeData(input, entry, stream);
        if (entry.method) deflateEnd(&stream);
        const qint64 end = output.pos();
        if (end > limit) { exceedsLimit=true; return false; }
        if (!ok) return false;
        entry.packed = quint32(end - entry.dataOffset);
        if (!output.seek(entry.offset) || !put(localHeader(entry)) || !output.seek(end)) return false;
        entries.append(entry);
        totalSize += length;
        return true;
    }

    bool finish() {
        const quint32 start = quint32(output.pos());
        QByteArray directory;
        QDataStream out(&directory, QIODevice::WriteOnly);
        out.setByteOrder(QDataStream::LittleEndian);
        for (const Entry& e : entries) {
            out << quint32(0x02014b50) << quint16(20) << quint16(20);
            fields(out, e);
            out << quint16(0) << quint16(0) << quint16(0) << quint32(0) << e.offset;
            out.writeRawData(e.name.constData(), e.name.size());
        }
        const quint32 size = quint32(directory.size());
        out << quint32(0x06054b50) << quint16(0) << quint16(0)
            << quint16(entries.size()) << quint16(entries.size()) << size << start << quint16(0);
        if (output.pos() + directory.size() > limit) { exceedsLimit=true; return false; }
        if (!put(directory)) return false;
        finishedDirectory=directory;
        return true;
    }

    // Reopen through an independent central-directory reader. Also verify the
    // actual compressed bytes against the checksum recorded while writing.
    bool verify(QIODevice& file, QByteArray* sha256=nullptr) const {
        if (!file.seek(0)) return false;
        QZipReader reader(&file);
        const auto directory = reader.fileInfoList();
        if (reader.status() != QZipReader::NoError || directory.size() != entries.size()) return false;
        QByteArray buffer(65536, '\0');
        QCryptographicHash digest(QCryptographicHash::Sha256);
        for (int i = 0; i < entries.size(); ++i) {
            const Entry& e = entries[i];
            const auto& actual = directory[i];
            if (actual.filePath != QString::fromLatin1(e.name) || actual.size != e.length ||
                actual.crc != e.crc || !file.seek(e.dataOffset)) return false;
            if (sha256) digest.addData(localHeader(e));
            uLong crc = crc32(0, Z_NULL, 0);
            quint32 remaining = e.packed;
            while (remaining) {
                const qint64 n = file.read(buffer.data(), qMin<quint32>(remaining, buffer.size()));
                if (n <= 0) return false;
                crc = crc32(crc, reinterpret_cast<const Bytef*>(buffer.constData()), uInt(n));
                if (sha256) digest.addData(buffer.constData(),int(n));
                remaining -= quint32(n);
            }
            if (crc != e.packedCrc) return false;
        }
        // Expected header and directory bytes come from this writer. Payload
        // bytes are the same blocks whose checksums were just verified.
        if (sha256) { digest.addData(finishedDirectory); *sha256=digest.result(); }
        return true;
    }

    bool limited() const { return exceedsLimit; }
private:
    bool exceedsLimit=false;
    struct Entry {
        QByteArray name;
        quint16 method = 0;
        quint32 offset = 0, dataOffset = 0, length = 0, packed = 0, crc = 0, packedCrc = 0;
    };
    static const qint64 limit = 128LL * 1024 * 1024;
    QIODevice& output;
    qint64 totalSize = 0;
    QVector<Entry> entries;
    QByteArray finishedDirectory;

    static void fields(QDataStream& out, const Entry& e) {
        out << quint16(0) << e.method << quint16(0) << quint16(33) // DOS date 1980-01-01
            << e.crc << e.packed << e.length << quint16(e.name.size()) << quint16(0);
    }
    static QByteArray localHeader(const Entry& e) {
        QByteArray header;
        QDataStream out(&header, QIODevice::WriteOnly);
        out.setByteOrder(QDataStream::LittleEndian);
        out << quint32(0x04034b50) << quint16(20);
        fields(out, e);
        header.append(e.name);
        return header;
    }
    bool put(const QByteArray& bytes) { return output.write(bytes) == bytes.size(); }

    bool writeData(QIODevice& input, Entry& e, z_stream& stream) {
        QByteArray in(65536, '\0'), compressed(65536, '\0');
        quint32 consumed = 0;
        do {
            const qint64 n = input.read(in.data(), in.size());
            if (n < 0 || (n == 0 && consumed < e.length)) return false;
            consumed += quint32(n);
            if (consumed > e.length) return false;
            stream.next_in = reinterpret_cast<Bytef*>(in.data());
            stream.avail_in = uInt(n);
            e.crc = crc32(e.crc, stream.next_in, uInt(n));
            if (!e.method) {
                if (output.write(in.constData(), n) != n) return false;
                e.packedCrc = e.crc;
                continue;
            }
            const bool finish = consumed == e.length;
            do {
                stream.next_out = reinterpret_cast<Bytef*>(compressed.data());
                stream.avail_out = uInt(compressed.size());
                const int status = deflate(&stream, finish ? Z_FINISH : Z_NO_FLUSH);
                if (status != Z_OK && status != Z_STREAM_END && status != Z_BUF_ERROR) return false;
                const uInt produced = compressed.size() - stream.avail_out;
                if (output.write(compressed.constData(), produced) != produced) return false;
                e.packedCrc = crc32(e.packedCrc, reinterpret_cast<const Bytef*>(compressed.constData()), produced);
                if (status == Z_STREAM_END) return finish;
                if (finish && !produced && !stream.avail_in) return false;
            } while (stream.avail_in || finish);
        } while (consumed < e.length);
        return !e.method;
    }
};
#endif
