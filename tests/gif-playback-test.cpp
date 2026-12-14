#include "contentcatalog.h"
#include "dialogs/originalhelp.h"
#include "dialogs/sourceinfodialog.h"
#include "financialmetriccard.h"
#include <QPushButton>
#include <QSet>
#include "taxburdenpanel.h"
#include <QPointer>
#include <QScrollArea>
#include <QSignalSpy>
#include <QSlider>
#include <QStyleOptionSlider>
#include <QWindow>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QtTest>

namespace {
void verifyHold(QMovie* movie, int end)
{
    QVERIFY(movie && movie->isValid());
    QVERIFY(end >= 0);
    // Decode long tutorials one frame at a time. Leave the actual transition
    // to the final frame and the following dwell interval to Qt's timer.
    movie->setSpeed(10000);
    while (movie->currentFrameNumber() + 1 < end) {
        QCOMPARE(movie->state(), QMovie::Running);
        QVERIFY(movie->jumpToNextFrame());
    }
    QTRY_COMPARE(movie->currentFrameNumber(), end);
    QCOMPARE(movie->state(), QMovie::Paused);
    const auto image = movie->currentImage();
    QVERIFY(!image.isNull());
    QSignalSpy changed(movie, SIGNAL(frameChanged(int)));
    QTest::qWait(35);
    QCOMPARE(changed.count(), 0);
    QCOMPARE(movie->currentImage(), image);
}

void clickAtCentre(QWidget* window, QPushButton* button)
{
    QVERIFY(button && button->isVisible() && button->isEnabled());
    if (auto scroll = window->findChild<QScrollArea*>()) scroll->ensureWidgetVisible(button);
    QApplication::processEvents();
    const QPoint point = button->mapTo(window, button->rect().center());
    QCOMPARE(window->childAt(point), static_cast<QWidget*>(button));
    QTest::mouseClick(button, Qt::LeftButton, Qt::NoModifier, button->rect().center());
}
}

class GifPlaybackTest : public QObject {
    Q_OBJECT
    static void verifyHoverNotes(QDialog* dialog, const QJsonObject& item)
    {
        const auto spots = item["spots"].toArray();
        for (int index = 0; index < spots.size(); ++index) {
            const auto spot = spots.at(index).toObject();
            if (!spot["document"].toString().isEmpty()) continue;
            auto button = dialog->findChild<QPushButton*>("originalSpot_" + QString::number(index));
            QVERIFY(button);
            const bool note = spot["label"].toString() != "?";
            QCOMPARE(button->property("remarkIcon").toBool(), note);
            if (!note) continue;
            QVERIFY(button->isVisible() && !button->icon().isNull());
            QVERIFY(button->text().isEmpty() && !button->toolTip().isEmpty());
            QCOMPARE(button->accessibleName(), spot["tip"].toString());
            QCOMPARE(button->focusPolicy(), Qt::NoFocus);
            QSignalSpy pressed(button, SIGNAL(pressed()));
            QSignalSpy clicked(button, SIGNAL(clicked()));
            QTest::mouseClick(button, Qt::LeftButton);
            QCOMPARE(pressed.count(), 0);
            QCOMPARE(clicked.count(), 0);
        }
    }
private slots:
    void stillDiagramNotes()
    {
        QFile file(ExternalHelpAssets::path(":/original-help/catalog.json"));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QWidget host;
        host.show();
        OriginalHelp::Install(&host, [] { return true; }, [](const QString&, QWidget*) {});
        int checked = 0;
        for (const auto& row : QJsonDocument::fromJson(file.readAll()).array()) {
            const auto item = row.toObject();
            const auto id = item["id"].toString();
            if (id != "kgbh" && id != "bsrgz") continue;
            OriginalHelp::Open(id, &host);
            auto dialog = host.findChild<QDialog*>("originalHelp_" + id);
            QVERIFY(dialog);
            QApplication::processEvents();
            verifyHoverNotes(dialog, item);
            dialog->close();
            ++checked;
        }
        QCOMPARE(checked, 2);
    }
    void catalog_data()
    {
        QFile file(ExternalHelpAssets::path(":/original-help/catalog.json"));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QTest::addColumn<QJsonObject>("item");
        int count = 0;
        const QSet<QString> nativeControls = {"cwtj","lrje","bfbgreen","bfbyellow",
            "bfbblue","report","dccwtj","dcswtj","return"};
        for (const auto& row : QJsonDocument::fromJson(file.readAll()).array()) {
            const auto item = row.toObject();
            if (item["omitted"].toBool() || item["resource"].toString().endsWith(".png")) continue;
            if (nativeControls.contains(item["id"].toString())) {
                QVERIFY(!OriginalHelp::Available(item["id"].toString()));
                continue;
            }
            QTest::newRow(qPrintable(item["id"].toString())) << item;
            ++count;
        }
        QCOMPARE(count, 119);
    }

    void catalog()
    {
        QFETCH(QJsonObject, item);
        QWidget host;
        host.show();
        QString received;
        OriginalHelp::Install(&host, [] { return true; },
            [&](const QString& id, QWidget*) { received = id; });
        const QString id = item["id"].toString();
        const auto open = [&]() {
            OriginalHelp::Open(id, &host);
            return host.findChild<QDialog*>("originalHelp_" + id);
        };
        auto dialog = open();
        QVERIFY(dialog);
        QPointer<QMovie> movie = dialog->findChild<QMovie*>("originalHelpMovie");
        QVERIFY(movie && movie->isValid());
        QCOMPARE(movie->currentFrameNumber(), 0);
        QFile original(movie->fileName());
        QVERIFY(original.open(QIODevice::ReadOnly));
        QCryptographicHash hash(QCryptographicHash::Sha256);
        QVERIFY(hash.addData(&original));
        QCOMPARE(QString::fromLatin1(hash.result().toHex()), item["sha256"].toString());
        QCOMPARE(movie->frameCount(), item["frames"].toInt());
        const int end = movie->frameCount() - 1;
        verifyHold(movie, end);
        verifyHoverNotes(dialog, item);
        int visible = 0;
        for (auto button : dialog->findChildren<QPushButton*>()) {
            if (!button->objectName().startsWith("originalSpot_")) continue;
            QVERIFY(button->isVisible());
            ++visible;
            const QString document = button->property("documentId").toString();
            if (document.isEmpty()) continue;
            received.clear();
            clickAtCentre(dialog, button);
            QCOMPARE(received, document);
        }
        QCOMPARE(visible, item["spots"].toArray().size());
        if (auto slider = dialog->findChild<QSlider*>("originalHelpSeek")) {
            auto pause = dialog->findChild<QPushButton*>("originalHelpPause");
            QVERIFY(pause && !pause->isEnabled());
            const int middle = end / 2;
            // Drag the visible handle via the dialog window so Qt handles the seek.
            QStyleOptionSlider opt;
            opt.initFrom(slider);
            opt.orientation = slider->orientation();
            opt.minimum = slider->minimum();
            opt.maximum = slider->maximum();
            opt.sliderPosition = slider->sliderPosition();
            const QRect handle = slider->style()->subControlRect(
                QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, slider);
            const QPoint from = slider->mapTo(dialog, handle.center());
            const QPoint to = slider->mapTo(dialog, slider->rect().center());
            QCOMPARE(dialog->childAt(from), static_cast<QWidget*>(slider));
            QTest::mousePress(dialog->windowHandle(), Qt::LeftButton, Qt::NoModifier, from);
            QVERIFY(slider->isSliderDown());
            QTest::mouseMove(dialog->windowHandle(), to);
            QTest::mouseRelease(dialog->windowHandle(), Qt::LeftButton, Qt::NoModifier, to);
            QVERIFY(!slider->isSliderDown());
            QCOMPARE(movie->currentFrameNumber(), slider->value());
            QVERIFY(qAbs(movie->currentFrameNumber() - middle) <= 4);
            QCOMPARE(movie->state(), QMovie::Paused);
            clickAtCentre(dialog, pause);
            QCOMPARE(movie->state(), QMovie::Running);
            slider->setValue(end);
            QVERIFY(QMetaObject::invokeMethod(slider, "sliderReleased", Qt::DirectConnection));
            verifyHold(movie, end);
        }
        auto replay = dialog->findChild<QPushButton*>("originalHelpReplay");
        QCOMPARE(replay != nullptr, item.contains("replay"));
        if (replay) {
            for (int i = 0; i < 2; ++i) {
                clickAtCentre(dialog, replay);
                QCOMPARE(movie->currentFrameNumber(), 0);
                QVERIFY(!replay->isVisible());
                for (auto spot : dialog->findChildren<QPushButton*>())
                    if (spot->objectName().startsWith("originalSpot_")) QVERIFY(!spot->isVisible());
                verifyHold(movie, end);
            }
        }
        dialog->close();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        QVERIFY(movie.isNull());
        dialog = open();
        QVERIFY(dialog);
        movie = dialog->findChild<QMovie*>();
        QVERIFY(movie);
        QCOMPARE(movie->currentFrameNumber(), 0);
    }

    void specialisedDialogs()
    {
        QWidget host;
        host.show();
        for (const QString id : {"qgthcbdlg","qgqfhzrjsdlg","qgzvslwbcdlg","qgzzcdlg","djzlcdlg"}) {
            SourceInfoDialog dialog(id, &host);
            dialog.show();
            auto movie = dialog.findChild<QMovie*>();
            QVERIFY(movie);
            QCOMPARE(movie->currentFrameNumber(), 0);
            verifyHold(movie, movie->frameCount() - 1);
            if (auto replay = dialog.findChild<QPushButton*>("sourceInfoReplay")) {
                clickAtCentre(&dialog, replay);
                QCOMPARE(movie->currentFrameNumber(), 0);
                QVERIFY(!replay->isVisible());
            }
        }
        for (bool abnormal : {false, true}) {
            TaxBurdenUi::HelpDialog dialog(abnormal, &host);
            auto movie = dialog.findChild<QMovie*>();
            QVERIFY(movie);
            QCOMPARE(movie->currentFrameNumber(), 0);
            verifyHold(movie, movie->frameCount() - 1);
        }
    }

    void cappedSeekRestoresTarget()
    {
        const QString path = ExternalHelpAssets::path(":/original-help/zflc.gif");
        for (int goal : {0, 1, 15, 30}) {
            OnceGifMovie movie(path, nullptr);
            QMovie* decoder = &movie;
            movie.replayTo(goal);
            verifyHold(decoder, goal);
            const QImage desired = movie.currentImage();
            for (int attempt = 0; attempt < 2; ++attempt) {
                // Exercise the inherited API through the same QMovie handle used by widgets.
                decoder->jumpToNextFrame();
                QCOMPARE(movie.currentFrameNumber(), goal);
                QCOMPARE(movie.currentImage(), desired);
                QVERIFY(movie.atEnd());
                movie.playOrResume();
                QCOMPARE(movie.state(), QMovie::Paused);
                QTest::qWait(20);
                QCOMPARE(movie.currentImage(), desired);
            }
            movie.replay();
            QCOMPARE(movie.currentFrameNumber(), 0);
            verifyHold(decoder, goal);
        }
        OnceGifMovie cached(path, nullptr);
        cached.setCacheMode(QMovie::CacheAll);
        cached.replayTo(15);
        verifyHold(&cached, 15);
        const QImage desired = cached.currentImage();
        static_cast<QMovie*>(&cached)->jumpToFrame(45);
        QCOMPARE(cached.currentImage(), desired);
        QCOMPARE(cached.currentFrameNumber(), 15);
        cached.playOrResume();
        QCOMPARE(cached.state(), QMovie::Paused);
    }

    void financialCards()
    {
        QWidget host;
        host.show();
        for (int index = 0; index < 8; ++index) {
            FinancialMetricCard card(index, "metric", &host);
            auto movie = card.findChild<QMovie*>();
            QVERIFY(!movie);
            auto* motion = card.findChild<QVariantAnimation*>("reportMotionTimeline");
            QVERIFY(motion);
            card.resize(270,190);
            card.show();
            for (double value : {0., 0.5, 1., 0.25, -0.5, 1.2}) {
                card.SetValue(value, index >= 5, QStringLiteral("万元"));
                // Complete the real counter and artwork timelines. Read rendered ring
                // pixels on its midline, outside the live percentage and caption.
                for (auto* clock : card.findChildren<QVariantAnimation*>())
                    clock->setCurrentTime(clock->duration());
                QCOMPARE(card.property("displayValue").toDouble(), index >= 5 ? value*100 : value);
                QCOMPARE(motion->loopCount(), 1);
                if (index >= 5) {
                    const QImage image=card.grab().toImage();
                    const qreal scale=card.devicePixelRatioF();
                    const qreal radius=(qMin(card.width(),card.height())-6)*73./164;
                    int colored=0;
                    for (int degree=0;degree<360;++degree) {
                        const qreal angle=qDegreesToRadians(degree+0.5);
                        const int x=qRound((card.width()/2.+radius*qSin(angle))*scale);
                        const int y=qRound((card.height()/2.-radius*qCos(angle))*scale);
                        const QColor sample=image.pixelColor(x,y);
                        if (sample.saturation()>100) ++colored;
                    }
                    QVERIFY(qAbs(colored-qRound(360*qBound(0.,value,1.)))<=3);
                }
            }
            card.Clear();
            QCOMPARE(card.findChild<QLabel*>("financialOverviewValue")->text(),QStringLiteral("—"));
            QVERIFY(!card.property("targetValue").isValid());
        }
    }

    void contentReplacement()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        QFile gif(ExternalHelpAssets::path(":/original-help/gzff.gif"));
        QVERIFY(gif.open(QIODevice::ReadOnly));
        const QByteArray bytes = gif.readAll();
        const QString hash = QString::fromLatin1(QCryptographicHash::hash(bytes, QCryptographicHash::Sha256).toHex());
        QVERIFY(QFile::copy(gif.fileName(), directory.filePath(hash)));
        auto& catalog = ContentCatalog::Current();
        catalog.directory = directory.path();
        catalog.entries.insert("animation-vat-burden", QJsonObject{
            {"state", "published"}, {"bytes", bytes.size()}, {"sha256", hash}});
        TaxBurdenUi::HelpDialog dialog(false, nullptr);
        auto movie = dialog.findChild<QMovie*>();
        QVERIFY(movie);
        QCOMPARE(movie->fileName(), directory.filePath(hash));
        QCOMPARE(movie->loopCount(), -1);
        verifyHold(movie, movie->frameCount() - 1);
    }

    void cleanup() { ContentCatalog::Reset(); }
};

QTEST_MAIN(GifPlaybackTest)
#include "gif-playback-test.moc"
