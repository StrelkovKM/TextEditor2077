cmake_minimum_required(VERSION 3.16)

project(TextEditor2077 VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

set(LLAMA_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(LLAMA_BUILD_SERVER OFF CACHE BOOL "" FORCE)
set(LLAMA_BUILD_TESTS OFF CACHE BOOL "" FORCE)

add_subdirectory(thirdparty/llama.cpp)
add_subdirectory(thirdparty/googletest)

add_library(project_warnings INTERFACE)
add_library(project_includes INTERFACE)
target_include_directories(project_includes INTERFACE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(src)
add_subdirectory(ui)
add_subdirectory(tests)

message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Qt6 Version: ${Qt6_VERSION}")