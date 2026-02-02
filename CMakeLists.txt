cmake_minimum_required(VERSION 3.20)
project(Stakhanov3D
    VERSION 0.1.0
    DESCRIPTION "Геометрическое ядро для CAD системы Стаханов3D"
    LANGUAGES CXX
)

if(POLICY CMP0077)
    cmake_policy(SET CMP0077 NEW)
endif()

option(STAKHANOV3D_BUILD_TESTS "Построить тесты" ON)
option(STAKHANOV3D_BUILD_EXAMPLES "Построить примеры" ON)
option(STAKHANOV3D_BUILD_BENCHMARKS "Построить бенчмарки" OFF)
option(STAKHANOV3D_ENABLE_SIMD "Включить SIMD оптимизации" ON)
option(STAKHANOV3D_ENABLE_COVERAGE "Включить покрытие кода" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/CompileOptions.cmake)
include(cmake/DetectSIMD.cmake)
include(cmake/CodeCoverage.cmake)

add_subdirectory(src)

if(STAKHANOV3D_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(STAKHANOV3D_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(STAKHANOV3D_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

install(DIRECTORY include/stakhanov3d
    DESTINATION include
    PATTERN "*.hpp"
)