cmake_minimum_required(VERSION 4.0)
project(Calculator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)

add_executable(Calculator main.cpp
        calculator.cpp
        calculator.h
        calculator.ui)
target_link_libraries(Calculator
        Qt::Core
        Qt::Gui
        Qt::Widgets
)

