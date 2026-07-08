qt_add_executable(HighhStudio
    main.cpp
    AppController.h
    AppController.cpp
)

qt_add_qml_module(HighhStudio
    URI HighhStudioApp
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/Timeline.qml
        qml/PreviewPanel.qml
        qml/MediaBin.qml
        qml/InspectorPanel.qml
)

target_link_libraries(HighhStudio PRIVATE
    Qt6::Core Qt6::Quick Qt6::QuickControls2 Qt6::Multimedia Qt6::Widgets
    hs_utils hs_media hs_timeline hs_playback hs_effects hs_transitions
    hs_renderer hs_automation hs_exporters hs_plugins hs_engine
)

target_include_directories(HighhStudio PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
