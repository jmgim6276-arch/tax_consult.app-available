#pragma once

#include <QImageReader>
#include <QMovie>
#include <QSignalBlocker>

// Keep the decoder on the displayed frame. This also applies to a replacement
// from the content catalog, regardless of its embedded GIF loop extension.
class OnceGifMovie : public QMovie {
public:
    explicit OnceGifMovie(const QString& path, QObject* parent)
        : QMovie(path, "gif", parent)
    {
        QImageReader reader(path, "gif");
        m_imageSize = reader.size();
        m_frames = frameCount();
        if (m_frames <= 0 && m_imageSize.isValid()) {
            // Some readers cannot report a frame count. Count with a separate
            // decoder so probing never consumes the first frame on screen.
            m_frames = 0;
            while (reader.canRead() && !reader.read().isNull()) ++m_frames;
        }
        m_end = qMax(0, m_frames - 1);
        connect(this, &QMovie::frameChanged, this, [this](int frame) {
            if (frame < m_end) return;
            setPaused(true);
            if (frame > m_end) {
                // QMovie also accepts seeks through a base pointer. Qt 5 GIFs
                // allow a rewind to zero and sequential decoding without caching.
                const QSignalBlocker suppressIntermediateFrames(this);
                if (jumpToFrame(0)) {
                    while (currentFrameNumber() < m_end && jumpToNextFrame()) {}
                }
            }
        });
    }

    QSize imageSize() const { return m_imageSize; }
    int frames() const { return m_frames; }
    bool atEnd() const { return currentFrameNumber() >= m_end; }

    void playOrResume() {
        if (atEnd()) return;
        if (state() == Paused) setPaused(false);
        else if (state() == NotRunning) start();
    }

    void replay() {
        stop();
        start();
    }

    // The percentage ring fills over the first 30 frames, then empties.
    void replayTo(int frame) {
        m_end = qBound(0, frame, qMax(0, m_frames - 1));
        replay();
    }

private:
    QSize m_imageSize;
    int m_frames = 0;
    int m_end = 0;
};
