cmake_minimum_required(VERSION 3.18)

project(ComputationalGeometry LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# change "Debug" => "Release" for a faster executable (but less runtime checks)!
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

file(GLOB SRC_FILES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

# Librairie contenant ton code
add_library(CompGeo ${SRC_FILES})

target_include_directories(CompGeo PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Chapitres
add_subdirectory(chapters/chapter1)
