#include "stakhanov3d/math/Vector.hpp"
#include <iostream>
#include <cassert>

int main() {
    using namespace stakhanov3d::math;
    
    std::cout << "Тестирование Vector..." << std::endl;
    
    // Тест 1: Конструкторы
    Vector2 v2(1.0, 2.0);
    assert(v2.x() == 1.0);
    assert(v2.y() == 2.0);
    
    Vector3 v3(1.0, 2.0, 3.0);
    assert(v3.x() == 1.0);
    assert(v3.y() == 2.0);
    assert(v3.z() == 3.0);
    
    // Тест 2: Сложение
    Vector3 a(1.0, 2.0, 3.0);
    Vector3 b(4.0, 5.0, 6.0);
    Vector3 sum = a + b;
    assert(sum.x() == 5.0);
    assert(sum.y() == 7.0);
    assert(sum.z() == 9.0);
    
    // Тест 3: Скалярное произведение
    double dot = a.dot(b);
    assert(dot == 32.0);
    
    // Тест 4: Векторное произведение
    Vector3 x_axis(1.0, 0.0, 0.0);
    Vector3 y_axis(0.0, 1.0, 0.0);
    Vector3 cross = x_axis.cross(y_axis);
    assert(cross.x() == 0.0);
    assert(cross.y() == 0.0);
    assert(cross.z() == 1.0);
    
    // Тест 5: Нормализация
    Vector3 v(3.0, 4.0, 0.0);
    Vector3 norm = v.normalized();
    double len = norm.length();
    assert(std::abs(len - 1.0) < 1e-10);
    assert(std::abs(norm.x() - 0.6) < 1e-10);
    assert(std::abs(norm.y() - 0.8) < 1e-10);
    assert(std::abs(norm.z() - 0.0) < 1e-10);
    
    // Тест 6: Расстояние
    Vector3 p1(0.0, 0.0, 0.0);
    Vector3 p2(3.0, 4.0, 0.0);
    double dist = Vector3::distance(p1, p2);
    assert(std::abs(dist - 5.0) < 1e-10);
    
    // Тест 7: Статические методы
    Vector3 zero = Vector3::zero();
    assert(zero.x() == 0.0 && zero.y() == 0.0 && zero.z() == 0.0);
    
    Vector3 unit_x = Vector3::unit_x();
    assert(unit_x.x() == 1.0 && unit_x.y() == 0.0 && unit_x.z() == 0.0);
    
    std::cout << "Все тесты Vector пройдены успешно!" << std::endl;
    return 0;
}