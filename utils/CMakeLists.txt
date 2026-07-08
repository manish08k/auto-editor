add_library(hs_utils STATIC
    Logger.cpp
    Logger.h
    Result.h
)
target_include_directories(hs_utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hs_utils PUBLIC spdlog::spdlog)
