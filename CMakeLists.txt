cmake_minimum_required(VERSION 3.25.0)
project(Doomy
        VERSION 0.1.0
        DESCRIPTION "A clone of the original Doom Engine"
        LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/Deps.cmake)
include(cmake/Module.cmake)

add_subdirectory(src)