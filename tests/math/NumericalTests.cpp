// tests/math/NumericalTests.cpp
#include "stakhanov3d/math/Config.hpp"
#include <iostream>
#include <cassert>  // Добавьте эту строку

int main() {
    using namespace stakhanov3d::math;
    
    std::cout << "Тестирование численных методов..." << std::endl;
    
    // Простой тест для начала
    assert(approx_equal(1.0, 1.0, 1e-9));
    assert(approx_zero(0.0, 1e-9));
    
    // Тест на неравенство
    assert(!approx_equal(1.0, 2.0, 1e-9));
    assert(!approx_zero(1.0, 1e-9));
    
    // Тест с заданным допуском
    assert(approx_equal(1.0, 1.000000001, 1e-8));
    
    std::cout << "Базовые численные тесты пройдены успешно!" << std::endl;
    return 0;
}