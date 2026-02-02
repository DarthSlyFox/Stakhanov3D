#pragma once
#ifndef STAKHANOV3D_MATH_VECTOR_HPP
#define STAKHANOV3D_MATH_VECTOR_HPP

#include "Config.hpp"
#include <array>
#include <cmath>
#include <type_traits>

namespace stakhanov3d::math {

template<typename T, std::size_t N>
class Vector {
    static_assert(N > 0, "Vector dimension must be greater than 0");
    
private:
    std::array<T, N> m_data;
    
public:
    // Конструкторы
    constexpr Vector() noexcept : m_data{} {}
    
    constexpr Vector(T value) noexcept {
        m_data.fill(value);
    }
    
    // Конструктор для 2D
    constexpr Vector(T x, T y) requires (N == 2) : m_data{x, y} {}
    
    // Конструктор для 3D
    constexpr Vector(T x, T y, T z) requires (N == 3) : m_data{x, y, z} {}
    
    // Конструктор для 4D
    constexpr Vector(T x, T y, T z, T w) requires (N == 4) : m_data{x, y, z, w} {}
    
    // Доступ к элементам
    constexpr T& operator[](std::size_t index) noexcept {
        return m_data[index];
    }
    
    constexpr const T& operator[](std::size_t index) const noexcept {
        return m_data[index];
    }
    
    // Доступ к компонентам по имени
    constexpr T x() const requires (N >= 1) { return m_data[0]; }
    constexpr T y() const requires (N >= 2) { return m_data[1]; }
    constexpr T z() const requires (N >= 3) { return m_data[2]; }
    constexpr T w() const requires (N >= 4) { return m_data[3]; }
    
    constexpr T& x() requires (N >= 1) { return m_data[0]; }
    constexpr T& y() requires (N >= 2) { return m_data[1]; }
    constexpr T& z() requires (N >= 3) { return m_data[2]; }
    constexpr T& w() requires (N >= 4) { return m_data[3]; }
    
    // Арифметические операции
    constexpr Vector operator+(const Vector& other) const noexcept {
        Vector result;
        for (std::size_t i = 0; i < N; ++i) {
            result[i] = m_data[i] + other[i];
        }
        return result;
    }
    
    constexpr Vector operator-(const Vector& other) const noexcept {
        Vector result;
        for (std::size_t i = 0; i < N; ++i) {
            result[i] = m_data[i] - other[i];
        }
        return result;
    }
    
    constexpr Vector operator*(T scalar) const noexcept {
        Vector result;
        for (std::size_t i = 0; i < N; ++i) {
            result[i] = m_data[i] * scalar;
        }
        return result;
    }
    
    constexpr Vector operator/(T scalar) const noexcept {
        Vector result;
        for (std::size_t i = 0; i < N; ++i) {
            result[i] = m_data[i] / scalar;
        }
        return result;
    }
    
    // Составные присваивания
    constexpr Vector& operator+=(const Vector& other) noexcept {
        for (std::size_t i = 0; i < N; ++i) {
            m_data[i] += other[i];
        }
        return *this;
    }
    
    constexpr Vector& operator-=(const Vector& other) noexcept {
        for (std::size_t i = 0; i < N; ++i) {
            m_data[i] -= other[i];
        }
        return *this;
    }
    
    constexpr Vector& operator*=(T scalar) noexcept {
        for (std::size_t i = 0; i < N; ++i) {
            m_data[i] *= scalar;
        }
        return *this;
    }
    
    constexpr Vector& operator/=(T scalar) noexcept {
        for (std::size_t i = 0; i < N; ++i) {
            m_data[i] /= scalar;
        }
        return *this;
    }
    
    // Скалярное произведение
    constexpr T dot(const Vector& other) const noexcept {
        T result{};
        for (std::size_t i = 0; i < N; ++i) {
            result += m_data[i] * other[i];
        }
        return result;
    }
    
    // Евклидова норма
    constexpr T length() const noexcept {
        return std::sqrt(this->dot(*this));
    }
    
    // Квадрат длины
    constexpr T length_squared() const noexcept {
        return this->dot(*this);
    }
    
    // Нормализация
    constexpr Vector normalized() const {
        const T len = length();
        if (len < REAL_EPSILON) {
            return Vector{};
        }
        return *this / len;
    }
    
    // Векторное произведение (только для 3D)
    constexpr Vector cross(const Vector& other) const requires (N == 3) {
        return Vector(
            y() * other.z() - z() * other.y(),
            z() * other.x() - x() * other.z(),
            x() * other.y() - y() * other.x()
        );
    }
    
    // Статические методы
    static constexpr T distance(const Vector& a, const Vector& b) noexcept {
        return (a - b).length();
    }
    
    static constexpr T distance_squared(const Vector& a, const Vector& b) noexcept {
        return (a - b).length_squared();
    }
    
    static constexpr Vector lerp(const Vector& a, const Vector& b, T t) noexcept {
        return a + (b - a) * t;
    }
    
    static constexpr Vector zero() noexcept {
        return Vector{T(0)};
    }
    
    // Единичные векторы осей
    static constexpr Vector unit_x() noexcept requires (N >= 1) {
        Vector result{};
        result[0] = T(1);
        return result;
    }
    
    static constexpr Vector unit_y() noexcept requires (N >= 2) {
        Vector result{};
        result[1] = T(1);
        return result;
    }
    
    static constexpr Vector unit_z() noexcept requires (N >= 3) {
        Vector result{};
        result[2] = T(1);
        return result;
    }
};

// Внешние операторы
template<typename T, std::size_t N>
constexpr Vector<T, N> operator*(T scalar, const Vector<T, N>& vec) noexcept {
    return vec * scalar;
}

// Псевдонимы
using Vector2 = Vector<real, 2>;
using Vector3 = Vector<real, 3>;
using Vector4 = Vector<real, 4>;

} // namespace stakhanov3d::math
#endif