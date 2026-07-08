add_library(hs_media STATIC
    MediaClip.h
    MediaImporter.cpp
    MediaImporter.h
    MediaProbe.cpp
    MediaProbe.h
)
target_include_directories(hs_media PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_media PUBLIC hs_utils PkgConfig::FFMPEG)
