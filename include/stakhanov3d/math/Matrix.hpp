#pragma once
#ifndef STAKHANOV3D_MATH_MATRIX_HPP
#define STAKHANOV3D_MATH_MATRIX_HPP

#include "Vector.hpp"
#include <array>

namespace stakhanov3d::math {

template<typename T, std::size_t Rows, std::size_t Cols>
class Matrix {
    static_assert(Rows > 0 && Cols > 0, "Matrix dimensions must be greater than 0");
    
private:
    std::array<T, Rows * Cols> m_data;
    
    constexpr std::size_t index(std::size_t row, std::size_t col) const noexcept {
        return row * Cols + col;
    }
    
public:
    // Конструкторы
    constexpr Matrix() noexcept : m_data{} {}
    
    explicit constexpr Matrix(T value) noexcept {
        m_data.fill(value);
    }
    
    // Доступ к элементам
    constexpr T& operator()(std::size_t row, std::size_t col) noexcept {
        return m_data[index(row, col)];
    }
    
    constexpr const T& operator()(std::size_t row, std::size_t col) const noexcept {
        return m_data[index(row, col)];
    }
    
    // Единичная матрица
    static constexpr Matrix identity() noexcept requires (Rows == Cols) {
        Matrix result{};
        for (std::size_t i = 0; i < Rows; ++i) {
            result(i, i) = T(1);
        }
        return result;
    }
    
    // Нулевая матрица
    static constexpr Matrix zero() noexcept {
        return Matrix{};
    }
    
    // Умножение на вектор
    constexpr Vector<T, Rows> operator*(const Vector<T, Cols>& vec) const noexcept {
        Vector<T, Rows> result{};
        for (std::size_t i = 0; i < Rows; ++i) {
            for (std::size_t j = 0; j < Cols; ++j) {
                result[i] += (*this)(i, j) * vec[j];
            }
        }
        return result;
    }
};

// Псевдонимы
using Matrix2x2 = Matrix<real, 2, 2>;
using Matrix3x3 = Matrix<real, 3, 3>;
using Matrix4x4 = Matrix<real, 4, 4>;

// Специализация для 4x4 матриц с методами преобразования
template<typename T>
class Matrix4x4_Transform : public Matrix<T, 4, 4> {
    using Base = Matrix<T, 4, 4>;
public:
    using Base::Base;
    
    // Создание матрицы переноса
    static constexpr Matrix4x4_Transform translation(T x, T y, T z) noexcept {
        Matrix4x4_Transform result = Base::identity();
        result(0, 3) = x;
        result(1, 3) = y;
        result(2, 3) = z;
        return result;
    }
    
    // Применение преобразования к точке
    constexpr Vector3 transform_point(const Vector3& point) const noexcept {
        const T x = point.x() * (*this)(0, 0) + point.y() * (*this)(0, 1) + 
                    point.z() * (*this)(0, 2) + (*this)(0, 3);
        const T y = point.x() * (*this)(1, 0) + point.y() * (*this)(1, 1) + 
                    point.z() * (*this)(1, 2) + (*this)(1, 3);
        const T z = point.x() * (*this)(2, 0) + point.y() * (*this)(2, 1) + 
                    point.z() * (*this)(2, 2) + (*this)(2, 3);
        return Vector3(x, y, z);
    }
};

using Transform4x4 = Matrix4x4_Transform<real>;

} // namespace stakhanov3d::math
#endif