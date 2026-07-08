add_library(hs_automation STATIC
    RuleTypes.h
    RuleParser.cpp
    RuleParser.h
    RuleEngine.cpp
    RuleEngine.h
    SceneDetector.cpp
    SceneDetector.h
    SilenceDetector.cpp
    SilenceDetector.h
    BeatDetector.cpp
    BeatDetector.h
)
target_include_directories(hs_automation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_automation PUBLIC hs_utils hs_timeline hs_media
    ${OpenCV_LIBS} PkgConfig::FFMPEG)
target_include_directories(hs_automation PUBLIC ${OpenCV_INCLUDE_DIRS})
