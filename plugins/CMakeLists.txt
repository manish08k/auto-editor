add_library(hs_plugins STATIC
    IPlugin.h
    PluginManager.h
    PluginManager.cpp
)
target_include_directories(hs_plugins PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_plugins PUBLIC hs_utils hs_effects)
