cmake_minimum_required(VERSION 3.21)

project(BloodBridge LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.0/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(BloodBridge
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/donor.cpp
    src/donor.h
    src/request.cpp
    src/request.h
)

target_link_libraries(BloodBridge PRIVATE Qt6::Widgets)