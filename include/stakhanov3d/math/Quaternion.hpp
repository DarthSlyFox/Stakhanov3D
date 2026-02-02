// include/stakhanov3d/math/Quaternion.hpp
#pragma once
#ifndef STAKHANOV3D_MATH_QUATERNION_HPP
#define STAKHANOV3D_MATH_QUATERNION_HPP

#include "Vector.hpp"
#include "Matrix.hpp"
#include <cmath>

namespace stakhanov3d::math {

template<typename T>
class Quaternion {
private:
    T m_w, m_x, m_y, m_z;
    
public:
    // Конструкторы
    constexpr Quaternion() noexcept : m_w(1), m_x(0), m_y(0), m_z(0) {}
    
    constexpr Quaternion(T w, T x, T y, T z) noexcept 
        : m_w(w), m_x(x), m_y(y), m_z(z) {}
    
    // Создание из угла и оси (теперь работает с Vector3)
  // В классе Quaternion в Quaternion.hpp:
static constexpr Quaternion from_angle_axis(T angle, const Vector3& axis) noexcept {
    const T half_angle = angle * T(0.5);
    const T sin_half = std::sin(half_angle);
    const T cos_half = std::cos(half_angle);
    
    Vector3 normalized_axis = axis.normalized();
    return Quaternion(
        cos_half,
        normalized_axis.x() * sin_half,
        normalized_axis.y() * sin_half,
        normalized_axis.z() * sin_half
    );
}
    
    // Компоненты
    constexpr T w() const noexcept { return m_w; }
    constexpr T x() const noexcept { return m_x; }
    constexpr T y() const noexcept { return m_y; }
    constexpr T z() const noexcept { return m_z; }
    
    // Векторная часть
    constexpr Vector3 vector() const noexcept {
        return Vector3(m_x, m_y, m_z);
    }
    
    // Норма
    constexpr T norm() const noexcept {
        return std::sqrt(m_w * m_w + m_x * m_x + m_y * m_y + m_z * m_z);
    }
    
    // Нормализация
    constexpr Quaternion normalized() const noexcept {
        const T n = norm();
        if (n < REAL_EPSILON) {
            return Quaternion(1, 0, 0, 0);
        }
        const T inv_n = T(1) / n;
        return Quaternion(m_w * inv_n, m_x * inv_n, m_y * inv_n, m_z * inv_n);
    }
    
    // Сопряженный кватернион
    constexpr Quaternion conjugate() const noexcept {
        return Quaternion(m_w, -m_x, -m_y, -m_z);
    }
    
    // Умножение кватернионов
    constexpr Quaternion operator*(const Quaternion& other) const noexcept {
        return Quaternion(
            m_w * other.m_w - m_x * other.m_x - m_y * other.m_y - m_z * other.m_z,
            m_w * other.m_x + m_x * other.m_w + m_y * other.m_z - m_z * other.m_y,
            m_w * other.m_y - m_x * other.m_z + m_y * other.m_w + m_z * other.m_x,
            m_w * other.m_z + m_x * other.m_y - m_y * other.m_x + m_z * other.m_w
        );
    }
};

using Quaterniond = Quaternion<real>;

} // namespace stakhanov3d::math
#endif