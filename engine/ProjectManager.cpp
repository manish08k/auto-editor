#include "ProjectManager.h"
#include "Logger.h"
#include <nlohmann/json.hpp>
#include <sqlite3.h>
#include <fstream>

namespace hs {

using json = nlohmann::json;

ProjectManager::ProjectManager(std::string projectFilePath)
    : m_projectFilePath(std::move(projectFilePath)) {
    m_databasePath = m_projectFilePath + ".cache.sqlite";
}

bool ProjectManager::initDatabase() {
    sqlite3* db = nullptr;
    if (sqlite3_open(m_databasePath.c_str(), &db) != SQLITE_OK) {
        Log::error("Could not open project cache DB: {}", m_databasePath);
        return false;
    }

    const char* schema =
        "CREATE TABLE IF NOT EXISTS media_cache ("
        "  file_path TEXT PRIMARY KEY,"
        "  duration_micros INTEGER,"
        "  width INTEGER,"
        "  height INTEGER,"
        "  frame_rate REAL,"
        "  last_probed_at INTEGER"
        ");"
        "CREATE TABLE IF NOT EXISTS proxy_files ("
        "  source_path TEXT PRIMARY KEY,"
        "  proxy_path TEXT,"
        "  resolution TEXT"
        ");";

    char* errMsg = nullptr;
    if (sqlite3_exec(db, schema, nullptr, nullptr, &errMsg) != SQLITE_OK) {
        Log::error("Failed to init project schema: {}", errMsg);
        sqlite3_free(errMsg);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

Result<std::string> ProjectManager::save(const Timeline& timeline) {
    json root;
    root["version"] = 1;
    root["frameRate"] = timeline.frameRate();
    root["width"] = timeline.width();
    root["height"] = timeline.height();

    json tracksJson = json::array();
    for (const auto& track : timeline.tracks()) {
        json trackJson;
        trackJson["type"] = (track->type() == TrackType::Video) ? "video" : "audio";
        trackJson["name"] = track->name();
        trackJson["muted"] = track->muted;
        trackJson["locked"] = track->locked;

        json clipsJson = json::array();
        for (const auto& clip : track->clips()) {
            json clipJson;
            clipJson["id"] = clip->id();
            clipJson["sourcePath"] = clip->source()->filePath;
            clipJson["startMicros"] = clip->startMicros;
            clipJson["durationMicros"] = clip->durationMicros;
            clipJson["sourceInMicros"] = clip->sourceInMicros;
            clipJson["sourceOutMicros"] = clip->sourceOutMicros;
            clipJson["speed"] = clip->speed;
            clipJson["opacity"] = clip->opacity;
            clipJson["reversed"] = clip->reversed;
            clipsJson.push_back(clipJson);
        }
        trackJson["clips"] = clipsJson;
        tracksJson.push_back(trackJson);
    }
    root["tracks"] = tracksJson;

    std::ofstream out(m_projectFilePath);
    if (!out.is_open()) {
        return Result<std::string>::Err("Could not write project file: " + m_projectFilePath);
    }
    out << root.dump(2);
    Log::info("Saved project to {}", m_projectFilePath);
    return Result<std::string>::Ok(m_projectFilePath);
}

Result<std::unique_ptr<Timeline>> ProjectManager::load() {
    std::ifstream in(m_projectFilePath);
    if (!in.is_open()) {
        return Result<std::unique_ptr<Timeline>>::Err("Could not open project file: " + m_projectFilePath);
    }

    json root;
    try {
        in >> root;
    } catch (const std::exception& e) {
        return Result<std::unique_ptr<Timeline>>::Err(std::string("Invalid project JSON: ") + e.what());
    }

    auto timeline = std::make_unique<Timeline>(
        root.value("frameRate", 30.0), root.value("width", 1920), root.value("height", 1080));

    for (const auto& trackJson : root.value("tracks", json::array())) {
        TrackType type = (trackJson.value("type", "video") == "video") ? TrackType::Video : TrackType::Audio;
        Track& track = timeline->addTrack(type, trackJson.value("name", ""));
        track.muted = trackJson.value("muted", false);
        track.locked = trackJson.value("locked", false);

        for (const auto& clipJson : trackJson.value("clips", json::array())) {
            auto source = std::make_shared<MediaClip>();
            source->filePath = clipJson.value("sourcePath", "");
            auto clip = std::make_shared<Clip>(clipJson.value("id", ""), source);
            clip->startMicros = clipJson.value("startMicros", 0);
            clip->durationMicros = clipJson.value("durationMicros", 0);
            clip->sourceInMicros = clipJson.value("sourceInMicros", 0);
            clip->sourceOutMicros = clipJson.value("sourceOutMicros", 0);
            clip->speed = clipJson.value("speed", 1.0);
            clip->opacity = clipJson.value("opacity", 1.0);
            clip->reversed = clipJson.value("reversed", false);
            track.addClip(clip);
        }
    }

    Log::info("Loaded project from {}", m_projectFilePath);
    return Result<std::unique_ptr<Timeline>>::Ok(std::move(timeline));
}

} // namespace hs
