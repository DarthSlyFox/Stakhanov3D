#include "stakhanov3d/math/Matrix.hpp"
#include <iostream>
#include <cassert>

int main() {
    using namespace stakhanov3d::math;
    
    std::cout << "Тестирование Matrix..." << std::endl;
    
    // Тест 1: Создание матрицы
    Matrix3x3 m1;
    m1(0, 0) = 1.0;
    m1(1, 1) = 2.0;
    m1(2, 2) = 3.0;
    
    assert(m1(0, 0) == 1.0);
    assert(m1(1, 1) == 2.0);
    assert(m1(2, 2) == 3.0);
    assert(m1(0, 1) == 0.0);
    
    // Тест 2: Единичная матрица
    Matrix3x3 identity = Matrix3x3::identity();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (i == j) {
                assert(identity(i, j) == 1.0);
            } else {
                assert(identity(i, j) == 0.0);
            }
        }
    }
    
    // Тест 3: Нулевая матрица
    Matrix3x3 zero = Matrix3x3::zero();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            assert(zero(i, j) == 0.0);
        }
    }
    
    std::cout << "Все тесты Matrix пройдены успешно!" << std::endl;
    return 0;
}