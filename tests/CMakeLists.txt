add_executable(TextEditorTests
    test_main.cpp
    test_memory.cpp
    test_navigation.cpp
)

target_link_libraries(TextEditorTests PRIVATE project_includes)

target_link_libraries(TextEditorTests PRIVATE CoreLogic)

target_link_libraries(TextEditorTests PRIVATE gtest gtest_main)

include(GoogleTest)
gtest_discover_tests(TextEditorTests)