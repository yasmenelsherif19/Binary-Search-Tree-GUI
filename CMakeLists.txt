cmake_minimum_required(VERSION 3.20)
project(BSTGui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR "BST GUI uses the Win32 API and can only be built on Windows.")
endif()

add_executable(BSTGui WIN32 bst_gui.cpp)
target_link_libraries(BSTGui PRIVATE user32 gdi32)
