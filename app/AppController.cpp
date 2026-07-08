#include "AppController.h"
#include "RenderQueue.h"
#include "ExportProfile.h"
#include "RuleParser.h"
#include "SceneDetector.h"
#include "SilenceDetector.h"
#include "BeatDetector.h"
#include "MediaImporter.h"
#include "Logger.h"

#include <QTimer>
#include <QDir>
#include <QFileInfo>
#include <QVariantMap>
#include <QSet>

using namespace hs;

AppController::AppController(QObject* parent) : QObject(parent) {
    Log::init();
    m_timeline = std::make_unique<Timeline>();
    m_timeline->addTrack(TrackType::Video, "V1");
    m_timeline->addTrack(TrackType::Audio, "A1");

    m_playback = std::make_unique<PlaybackEngine>(*m_timeline);
    m_playback->onFrameReady = [this](const DecodedFrame& frame) {
        QImage image(frame.rgb24.data(), frame.width, frame.height, frame.width * 3,
                     QImage::Format_RGB888);
        emit frameReady(image.copy()); // copy: rgb24 buffer is transient
        emit timeChanged();
    };

    m_renderQueue = std::make_unique<RenderQueue>();

    auto* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &AppController::tick);
    timer->start(1000 / 60); // 60Hz UI-side playback tick
}

AppController::~AppController() = default;

void AppController::tick() {
    m_playback->tick(1.0 / 60.0);
}

bool AppController::isPlaying() const {
    return m_playback->state() == PlaybackState::Playing;
}

qint64 AppController::currentTimeMicros() const {
    return m_playback->currentTimeMicros();
}

qint64 AppController::durationMicros() const {
    return m_timeline->durationMicros();
}

QVariantList AppController::mediaBinItems() const {
    QVariantList items;
    // Dedup by source file path across all tracks — the bin lists distinct
    // imported media, not one entry per timeline placement.
    QSet<QString> seenPaths;
    for (const auto& track : m_timeline->tracks()) {
        for (const auto& clip : track->clips()) {
            QString path = QString::fromStdString(clip->source()->filePath);
            if (seenPaths.contains(path)) continue;
            seenPaths.insert(path);

            QVariantMap item;
            item["filePath"] = path;
            item["fileName"] = QFileInfo(path).fileName();
            items.push_back(item);
        }
    }
    return items;
}

QVariantList AppController::videoClips() const {
    QVariantList clips;
    for (const auto& track : m_timeline->tracks()) {
        if (track->type() != TrackType::Video) continue;
        for (const auto& clip : track->clips()) {
            QVariantMap item;
            item["name"] = QFileInfo(QString::fromStdString(clip->source()->filePath)).fileName();
            item["startSec"] = clip->startMicros / 1'000'000.0;
            item["durationSec"] = clip->durationMicros / 1'000'000.0;
            clips.push_back(item);
        }
    }
    return clips;
}

void AppController::importFiles(const QList<QUrl>& fileUrls) {
    std::vector<std::string> paths;
    for (const auto& url : fileUrls) paths.push_back(url.toLocalFile().toStdString());

    auto results = MediaImporter::importFiles(paths);
    Track* videoTrack = m_timeline->tracks().empty() ? nullptr : m_timeline->tracks().front().get();
    if (!videoTrack) return;

    int64_t nextStart = m_timeline->durationMicros();
    for (auto& result : results) {
        if (result.isErr()) { emit errorOccurred(QString::fromStdString(result.error())); continue; }

        auto source = std::make_shared<MediaClip>(result.value());
        auto clip = std::make_shared<Clip>(source->filePath, source);
        clip->startMicros = nextStart;
        clip->durationMicros = source->durationMicros > 0 ? source->durationMicros : 5'000'000;
        clip->sourceOutMicros = clip->durationMicros;
        videoTrack->addClip(clip);
        nextStart += clip->durationMicros;
    }
    emit timelineChanged();
}

void AppController::play() { m_playback->play(); emit playbackStateChanged(); }
void AppController::pause() { m_playback->pause(); emit playbackStateChanged(); }
void AppController::seek(qint64 timeMicros) { m_playback->seek(timeMicros); }
void AppController::stepFrame(int delta) { m_playback->stepFrame(delta); }

void AppController::splitClipAtPlayhead(const QString& trackName) {
    for (const auto& track : m_timeline->tracks()) {
        if (QString::fromStdString(track->name()) == trackName) {
            track->splitClipAt(m_playback->currentTimeMicros());
            emit timelineChanged();
            return;
        }
    }
}

void AppController::undo() { /* wire to a shared hs::CommandStack once editing commands emit through it */ }
void AppController::redo() { /* see undo() */ }

bool AppController::saveProject(const QString& filePath) {
    ProjectManager manager(filePath.toStdString());
    auto result = manager.save(*m_timeline);
    if (result.isErr()) { emit errorOccurred(QString::fromStdString(result.error())); return false; }
    emit statusMessage("Project saved.");
    return true;
}

bool AppController::loadProject(const QString& filePath) {
    ProjectManager manager(filePath.toStdString());
    auto result = manager.load();
    if (result.isErr()) { emit errorOccurred(QString::fromStdString(result.error())); return false; }
    m_timeline = std::move(result.value());
    m_playback = std::make_unique<PlaybackEngine>(*m_timeline);
    emit timelineChanged();
    return true;
}

void AppController::applyAutomationRules(const QString& ruleScript, const QString& trackName) {
    auto parsed = RuleParser::parse(ruleScript.toStdString());
    if (parsed.isErr()) { emit errorOccurred(QString::fromStdString(parsed.error())); return; }

    for (const auto& track : m_timeline->tracks()) {
        if (QString::fromStdString(track->name()) != trackName) continue;
        if (track->clips().empty()) continue;

        AnalysisContext analysis;
        const std::string& path = track->clips().front()->source()->filePath;
        analysis.sceneChanges = SceneDetector().detect(path);
        analysis.silentRegions = SilenceDetector().detect(path);
        analysis.beatsMicros = BeatDetector().detectBeatsMicros(path);

        RuleEngine engine(parsed.value());
        int edits = engine.apply(*track, analysis);
        emit statusMessage(QString("Applied %1 automatic edits.").arg(edits));
        emit timelineChanged();
    }
}

void AppController::exportWithProfile(const QString& profileName, const QString& outputPath) {
    std::string profile = profileName.toStdString();
    std::string path = outputPath.toStdString();

    RenderSettings settings;
    if (profile == "YouTube 1080p") settings = ExportProfile::youtube1080p(path);
    else if (profile == "YouTube 4K") settings = ExportProfile::youtube4k(path);
    else if (profile == "Instagram Reel") settings = ExportProfile::instagramReel(path);
    else if (profile == "TikTok") settings = ExportProfile::tiktok(path);
    else if (profile == "LinkedIn") settings = ExportProfile::linkedIn(path);
    else { emit errorOccurred("Unknown export profile: " + profileName); return; }

    RenderJob job;
    job.timeline = m_timeline.get();
    job.settings = settings;
    m_renderQueue->enqueue(std::move(job));
    emit statusMessage("Export queued: " + outputPath);
}
EOFcat > app/AppController.cpp << 'EOF'
#include "AppController.h"
#include "RenderQueue.h"
#include "ExportProfile.h"
#include "RuleParser.h"
#include "SceneDetector.h"
#include "SilenceDetector.h"
#include "BeatDetector.h"
#include "MediaImporter.h"
#include "Logger.h"

#include <QTimer>
#include <QDir>
#include <QFileInfo>
#include <QVariantMap>
#include <QSet>

using namespace hs;

AppController::AppController(QObject* parent) : QObject(parent) {
    Log::init();
    m_timeline = std::make_unique<Timeline>();
    m_timeline->addTrack(TrackType::Video, "V1");
    m_timeline->addTrack(TrackType::Audio, "A1");

    m_playback = std::make_unique<PlaybackEngine>(*m_timeline);
    m_playback->onFrameReady = [this](const DecodedFrame& frame) {
        QImage image(frame.rgb24.data(), frame.width, frame.height, frame.width * 3,
                     QImage::Format_RGB888);
        emit frameReady(image.copy()); // copy: rgb24 buffer is transient
        emit timeChanged();
    };

    m_renderQueue = std::make_unique<RenderQueue>();

    auto* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &AppController::tick);
    timer->start(1000 / 60); // 60Hz UI-side playback tick
}

AppController::~AppController() = default;

void AppController::tick() {
    m_playback->tick(1.0 / 60.0);
}

bool AppController::isPlaying() const {
    return m_playback->state() == PlaybackState::Playing;
}

qint64 AppController::currentTimeMicros() const {
    return m_playback->currentTimeMicros();
}

qint64 AppController::durationMicros() const {
    return m_timeline->durationMicros();
}

QVariantList AppController::mediaBinItems() const {
    QVariantList items;
    // Dedup by source file path across all tracks — the bin lists distinct
    // imported media, not one entry per timeline placement.
    QSet<QString> seenPaths;
    for (const auto& track : m_timeline->tracks()) {
        for (const auto& clip : track->clips()) {
            QString path = QString::fromStdString(clip->source()->filePath);
            if (seenPaths.contains(path)) continue;
            seenPaths.insert(path);

            QVariantMap item;
            item["filePath"] = path;
            item["fileName"] = QFileInfo(path).fileName();
            items.push_back(item);
        }
    }
    return items;
}

QVariantList AppController::videoClips() const {
    QVariantList clips;
    for (const auto& track : m_timeline->tracks()) {
        if (track->type() != TrackType::Video) continue;
        for (const auto& clip : track->clips()) {
            QVariantMap item;
            item["name"] = QFileInfo(QString::fromStdString(clip->source()->filePath)).fileName();
            item["startSec"] = clip->startMicros / 1'000'000.0;
            item["durationSec"] = clip->durationMicros / 1'000'000.0;
            clips.push_back(item);
        }
    }
    return clips;
}

void AppController::importFiles(const QList<QUrl>& fileUrls) {
    std::vector<std::string> paths;
    for (const auto& url : fileUrls) paths.push_back(url.toLocalFile().toStdString());

    auto results = MediaImporter::importFiles(paths);
    Track* videoTrack = m_timeline->tracks().empty() ? nullptr : m_timeline->tracks().front().get();
    if (!videoTrack) return;

    int64_t nextStart = m_timeline->durationMicros();
    for (auto& result : results) {
        if (result.isErr()) { emit errorOccurred(QString::fromStdString(result.error())); continue; }

        auto source = std::make_shared<MediaClip>(result.value());
        auto clip = std::make_shared<Clip>(source->filePath, source);
        clip->startMicros = nextStart;
        clip->durationMicros = source->durationMicros > 0 ? source->durationMicros : 5'000'000;
        clip->sourceOutMicros = clip->durationMicros;
        videoTrack->addClip(clip);
        nextStart += clip->durationMicros;
    }
    emit timelineChanged();
}

void AppController::play() { m_playback->play(); emit playbackStateChanged(); }
void AppController::pause() { m_playback->pause(); emit playbackStateChanged(); }
void AppController::seek(qint64 timeMicros) { m_playback->seek(timeMicros); }
void AppController::stepFrame(int delta) { m_playback->stepFrame(delta); }

void AppController::splitClipAtPlayhead(const QString& trackName) {
    for (const auto& track : m_timeline->tracks()) {
        if (QString::fromStdString(track->name()) == trackName) {
            track->splitClipAt(m_playback->currentTimeMicros());
            emit timelineChanged();
            return;
        }
    }
}

void AppController::undo() { /* wire to a shared hs::CommandStack once editing commands emit through it */ }
void AppController::redo() { /* see undo() */ }

bool AppController::saveProject(const QString& filePath) {
    ProjectManager manager(filePath.toStdString());
    auto result = manager.save(*m_timeline);
    if (result.isErr()) { emit errorOccurred(QString::fromStdString(result.error())); return false; }
    emit statusMessage("Project saved.");
    return true;
}

bool AppController::loadProject(const QString& filePath) {
    ProjectManager manager(filePath.toStdString());
    auto result = manager.load();
    if (result.isErr()) { emit errorOccurred(QString::fromStdString(result.error())); return false; }
    m_timeline = std::move(result.value());
    m_playback = std::make_unique<PlaybackEngine>(*m_timeline);
    emit timelineChanged();
    return true;
}

void AppController::applyAutomationRules(const QString& ruleScript, const QString& trackName) {
    auto parsed = RuleParser::parse(ruleScript.toStdString());
    if (parsed.isErr()) { emit errorOccurred(QString::fromStdString(parsed.error())); return; }

    for (const auto& track : m_timeline->tracks()) {
        if (QString::fromStdString(track->name()) != trackName) continue;
        if (track->clips().empty()) continue;

        AnalysisContext analysis;
        const std::string& path = track->clips().front()->source()->filePath;
        analysis.sceneChanges = SceneDetector().detect(path);
        analysis.silentRegions = SilenceDetector().detect(path);
        analysis.beatsMicros = BeatDetector().detectBeatsMicros(path);

        RuleEngine engine(parsed.value());
        int edits = engine.apply(*track, analysis);
        emit statusMessage(QString("Applied %1 automatic edits.").arg(edits));
        emit timelineChanged();
    }
}

void AppController::exportWithProfile(const QString& profileName, const QString& outputPath) {
    std::string profile = profileName.toStdString();
    std::string path = outputPath.toStdString();

    RenderSettings settings;
    if (profile == "YouTube 1080p") settings = ExportProfile::youtube1080p(path);
    else if (profile == "YouTube 4K") settings = ExportProfile::youtube4k(path);
    else if (profile == "Instagram Reel") settings = ExportProfile::instagramReel(path);
    else if (profile == "TikTok") settings = ExportProfile::tiktok(path);
    else if (profile == "LinkedIn") settings = ExportProfile::linkedIn(path);
    else { emit errorOccurred("Unknown export profile: " + profileName); return; }

    RenderJob job;
    job.timeline = m_timeline.get();
    job.settings = settings;
    m_renderQueue->enqueue(std::move(job));
    emit statusMessage("Export queued: " + outputPath);
}
