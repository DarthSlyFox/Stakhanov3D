# Detect SIMD support
if(STAKHANOV3D_ENABLE_SIMD)
    include(CheckCXXSourceCompiles)
    
    # SSE2
    set(CMAKE_REQUIRED_FLAGS "-msse2")
    check_cxx_source_compiles("
        #include <emmintrin.h>
        int main() {
            __m128d a = _mm_set1_pd(1.0);
            __m128d b = _mm_set1_pd(2.0);
            __m128d c = _mm_add_pd(a, b);
            return 0;
        }
    " HAVE_SSE2)
    
    # AVX
    set(CMAKE_REQUIRED_FLAGS "-mavx")
    check_cxx_source_compiles("
        #include <immintrin.h>
        int main() {
            __m256d a = _mm256_set1_pd(1.0);
            __m256d b = _mm256_set1_pd(2.0);
            __m256d c = _mm256_add_pd(a, b);
            return 0;
        }
    " HAVE_AVX)
    
    # Add definitions
    if(HAVE_SSE2)
        add_definitions(-DSTAKHANOV3D_HAVE_SSE2)
    endif()
    
    if(HAVE_AVX)
        add_definitions(-DSTAKHANOV3D_HAVE_AVX)
    endif()
endif()