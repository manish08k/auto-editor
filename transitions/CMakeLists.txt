add_library(hs_transitions STATIC
    ITransition.h
    FadeTransition.h
    FadeTransition.cpp
    DissolveTransition.h
    DissolveTransition.cpp
)
target_include_directories(hs_transitions PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_transitions PUBLIC hs_utils ${OpenCV_LIBS})
target_include_directories(hs_transitions PUBLIC ${OpenCV_INCLUDE_DIRS})
