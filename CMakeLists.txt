cmake_minimum_required(VERSION 3.20)
project(comfyc VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 'stoke add' lists libraries below. They are linked to every target declared after them.
include(.stoke/stoke.cmake)
stoke_add_package(cx-cpp/gui main TARGETS cx_gui)

# Builds src/main as the program, the rest of src/ as a library, and each file in tests/ as a test.
stoke_project()
