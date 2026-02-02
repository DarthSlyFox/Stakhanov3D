#pragma once
#ifndef STAKHANOV3D_MATH_CONFIG_HPP
#define STAKHANOV3D_MATH_CONFIG_HPP

#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <cmath>
#include <algorithm>

namespace stakhanov3d::math {

using real = double;

template<typename T>
inline constexpr T pi = T(3.14159265358979323846);

template<typename T>
inline constexpr T two_pi = T(2) * pi<T>;

template<typename T>
inline constexpr T half_pi = pi<T> / T(2);

template<typename T>
inline constexpr T epsilon = std::numeric_limits<T>::epsilon();

inline constexpr real REAL_EPSILON = epsilon<real>;
inline constexpr real REAL_MAX = std::numeric_limits<real>::max();
inline constexpr real REAL_MIN = std::numeric_limits<real>::min();

template<typename T>
constexpr bool approx_equal(T a, T b, T tolerance = epsilon<T>) noexcept {
    return std::abs(a - b) <= tolerance;
}

template<typename T>
constexpr bool approx_zero(T a, T tolerance = epsilon<T>) noexcept {
    return std::abs(a) <= tolerance;
}

} // namespace stakhanov3d::math
#endif