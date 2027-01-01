cmake_minimum_required(VERSION 3.24)
project(LEGENDStudio VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Widgets)

add_executable(LEGENDStudio WIN32
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
)

target_link_libraries(LEGENDStudio PRIVATE Qt6::Widgets)
target_compile_definitions(LEGENDStudio PRIVATE LEGEND_VERSION="0.1.0")

if(MSVC)
    target_compile_options(LEGENDStudio PRIVATE /W4 /permissive-)
endif()
