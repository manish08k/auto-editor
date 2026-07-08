add_library(hs_playback STATIC
    PlaybackEngine.h
    PlaybackEngine.cpp
    FrameDecoder.h
    FrameDecoder.cpp
)
target_include_directories(hs_playback PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_playback PUBLIC hs_utils hs_timeline PkgConfig::FFMPEG)
