add_library(hs_exporters STATIC
    ExportProfile.h
    ExportProfile.cpp
)
target_include_directories(hs_exporters PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_exporters PUBLIC hs_utils hs_renderer)
