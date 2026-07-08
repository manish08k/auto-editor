add_library(hs_effects STATIC
    IEffect.h
    EffectRegistry.h
    EffectRegistry.cpp
    BlurEffect.h
    BlurEffect.cpp
    ColorCorrectionEffect.h
    ColorCorrectionEffect.cpp
    VignetteEffect.h
    VignetteEffect.cpp
)
target_include_directories(hs_effects PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_effects PUBLIC hs_utils ${OpenCV_LIBS})
target_include_directories(hs_effects PUBLIC ${OpenCV_INCLUDE_DIRS})
