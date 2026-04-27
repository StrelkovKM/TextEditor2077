qt_add_executable(TextEditorAI
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(TextEditorAI PRIVATE project_includes)

target_link_libraries(TextEditorAI PRIVATE CoreLogic)

target_link_libraries(TextEditorAI PRIVATE
    Qt6::Widgets
    Qt6::Gui
    Qt6::Core
)

set_target_properties(TextEditorAI PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)