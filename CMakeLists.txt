cmake_minimum_required(VERSION 3.21)
project(HighhStudio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# --- Dependencies (installed via vcpkg, see docs/BUILD.md) ---
find_package(Qt6 REQUIRED COMPONENTS Core Quick QuickControls2 Multimedia Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavcodec libavformat libavutil libswscale libswresample
)
find_package(OpenCV REQUIRED COMPONENTS core imgproc video features2d videoio)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(SQLite3 REQUIRED)

option(BUILD_TESTS "Build GoogleTest unit tests" ON)

# --- Core engine static library (everything except the app entry point) ---
add_subdirectory(utils)
add_subdirectory(media)
add_subdirectory(timeline)
add_subdirectory(playback)
add_subdirectory(effects)
add_subdirectory(transitions)
add_subdirectory(renderer)
add_subdirectory(automation)
add_subdirectory(exporters)
add_subdirectory(plugins)
add_subdirectory(engine)
add_subdirectory(app)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
