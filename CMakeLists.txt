cmake_minimum_required(VERSION 3.16)
project(ClinicaMVC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ClinicaMVC-Consola src/main.cpp)
target_include_directories(ClinicaMVC-Consola PRIVATE include)

option(BUILD_GUI "Build the Qt Widgets graphical interface" OFF)

if(BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(ClinicaMVC-GUI
        src/gui_main.cpp
        src/ClinicaWindow.cpp
    )
    target_include_directories(ClinicaMVC-GUI PRIVATE include)
    target_link_libraries(ClinicaMVC-GUI PRIVATE Qt6::Widgets)
endif()
