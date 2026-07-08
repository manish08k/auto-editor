add_library(hs_engine STATIC
    ProjectManager.h
    ProjectManager.cpp
    SettingsManager.h
    SettingsManager.cpp
)
target_include_directories(hs_engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_engine PUBLIC hs_utils hs_timeline hs_media
    nlohmann_json::nlohmann_json SQLite::SQLite3)
