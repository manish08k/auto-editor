#pragma once
#include <QObject>
#include <QImage>
#include <QUrl>
#include <QVariant>
#include <QVariantList>
#include <memory>
#include "Timeline.h"
#include "PlaybackEngine.h"
#include "ProjectManager.h"
#include "RuleEngine.h"

namespace hs { class RenderQueue; }

// QML-facing façade over the C++ engine. Exposes Q_INVOKABLE methods and
// signals so Main.qml / Timeline.qml / PreviewPanel.qml can drive the
// editor without any engine code living in QML/JS.
class AppController : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool isPlaying READ isPlaying NOTIFY playbackStateChanged)
    Q_PROPERTY(qint64 currentTimeMicros READ currentTimeMicros NOTIFY timeChanged)
    Q_PROPERTY(qint64 durationMicros READ durationMicros NOTIFY timelineChanged)
    // Flat list of {fileName, filePath} for the Media Bin's ListView.
    Q_PROPERTY(QVariantList mediaBinItems READ mediaBinItems NOTIFY timelineChanged)
    // Flat list of {name, startSec, durationSec} for rendering clip blocks
    // on the V1 timeline track. One entry per property rather than a real
    // QAbstractListModel — fine for a first pass, revisit if track counts
    // grow large enough that rebuilding the whole list per change matters.
    Q_PROPERTY(QVariantList videoClips READ videoClips NOTIFY timelineChanged)

public:
    explicit AppController(QObject* parent = nullptr);
    ~AppController() override;

    bool isPlaying() const;
    qint64 currentTimeMicros() const;
    qint64 durationMicros() const;
    QVariantList mediaBinItems() const;
    QVariantList videoClips() const;

public slots:
    // Media
    void importFiles(const QList<QUrl>& fileUrls);

    // Playback
    void play();
    void pause();
    void seek(qint64 timeMicros);
    void stepFrame(int delta);

    // Timeline editing
    void splitClipAtPlayhead(const QString& trackName);
    void undo();
    void redo();

    // Project
    bool saveProject(const QString& filePath);
    bool loadProject(const QString& filePath);

    // Automatic editing
    void applyAutomationRules(const QString& ruleScript, const QString& trackName);

    // Export
    void exportWithProfile(const QString& profileName, const QString& outputPath);

signals:
    void playbackStateChanged();
    void timeChanged();
    void timelineChanged();
    void frameReady(const QImage& image);
    void statusMessage(const QString& message);
    void errorOccurred(const QString& message);

private:
    void tick();

    std::unique_ptr<hs::Timeline> m_timeline;
    std::unique_ptr<hs::PlaybackEngine> m_playback;
    std::unique_ptr<hs::ProjectManager> m_projectManager;
    std::unique_ptr<hs::RenderQueue> m_renderQueue;
};
