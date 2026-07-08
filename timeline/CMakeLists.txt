add_library(hs_timeline STATIC
    Clip.h
    Track.h
    Track.cpp
    Timeline.h
    Timeline.cpp
    Keyframe.h
    CommandStack.h
    CommandStack.cpp
)
target_include_directories(hs_timeline PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_timeline PUBLIC hs_utils hs_media)
