#pragma once
#include "Timeline.h"
#include "Result.h"
#include <string>
#include <memory>

namespace hs {

// Serializes/deserializes a Timeline (tracks, clips, keyframes) to a
// .highhproj JSON file, and manages a SQLite-backed media cache/asset
// database for the project (spec: "Project Manager", Storage = SQLite,
// Serialization = nlohmann/json).
class ProjectManager {
public:
    explicit ProjectManager(std::string projectFilePath);

    Result<std::string> save(const Timeline& timeline);
    Result<std::unique_ptr<Timeline>> load();

    bool initDatabase(); // creates/opens the SQLite asset cache alongside the project

private:
    std::string m_projectFilePath;
    std::string m_databasePath;
};

} // namespace hs
