add_library(stakhanov3d_math STATIC)

target_include_directories(stakhanov3d_math
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../../include
)

target_sources(stakhanov3d_math
    PRIVATE
        Vector.cpp
        Matrix.cpp
        Quaternion.cpp
)

if(COMMAND set_target_compile_options)
    set_target_compile_options(stakhanov3d_math)
endif()

set_target_properties(stakhanov3d_math PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    OUTPUT_NAME "stakhanov3d_math"
)