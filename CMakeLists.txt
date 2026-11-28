cmake_minimum_required(VERSION 3.21)
project(Orbit VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ORBIT_BUILD_TESTS "Build unit tests" ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Gui Qml Quick QuickControls2 Sql Concurrent Test)
qt_standard_project_setup(REQUIRES 6.5)
find_package(SDL2 CONFIG REQUIRED)

add_subdirectory(src)

if(ORBIT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
