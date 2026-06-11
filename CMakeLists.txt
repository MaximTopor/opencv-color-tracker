cmake_minimum_required(VERSION 3.20)

project(untitled6)

set(CMAKE_CXX_STANDARD 17)

set(OpenCV_ROOT "C:/vcpkg/installed/x64-mingw-dynamic/share/opencv4")
find_package(OpenCV REQUIRED)

add_executable(untitled6 main.cpp)

target_link_libraries(untitled6 PRIVATE ${OpenCV_LIBS})