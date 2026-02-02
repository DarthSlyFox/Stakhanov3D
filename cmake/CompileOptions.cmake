function(set_target_compile_options target)
    if(MSVC)
        target_compile_options(${target} PRIVATE
            /W4
            /WX
            /permissive-
            /utf-8
            $<$<CONFIG:Debug>:
                /Od
                /Zi
                /MTd
            >
            $<$<CONFIG:Release>:
                /O2
                /MT
                /fp:fast
            >
        )
    else()
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Werror
            -Wno-missing-braces
            $<$<CONFIG:Debug>:
                -O0
                -g
                -fno-omit-frame-pointer
            >
            $<$<CONFIG:Release>:
                -O3
                -march=native
                -ffast-math
                -flto
            >
        )
    endif()
    
    target_compile_definitions(${target} PRIVATE
        $<$<CONFIG:Debug>:STAKHANOV3D_DEBUG>
        $<$<CONFIG:Release>:STAKHANOV3D_RELEASE>
    )
    
    set_target_properties(${target} PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
        POSITION_INDEPENDENT_CODE ON
    )
endfunction()