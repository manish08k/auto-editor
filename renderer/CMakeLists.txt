add_library(hs_renderer STATIC
    RenderEngine.h
    RenderEngine.cpp
    RenderQueue.h
    RenderQueue.cpp
)
target_include_directories(hs_renderer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_renderer PUBLIC hs_utils hs_timeline hs_effects hs_transitions
    hs_playback PkgConfig::FFMPEG)
