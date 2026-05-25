cmake_minimum_required(VERSION 3.15)
project(CCSDS_Telemetry_Engine VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(satellite_generator src/generator.cpp)
add_executable(telemetry_parser src/parser.cpp)
add_executable(ccsd_core src/main.cpp)