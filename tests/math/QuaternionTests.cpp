#include "stakhanov3d/math/Quaternion.hpp"
#include <iostream>
#include <cassert>

int main() {
    using namespace stakhanov3d::math;
    
    std::cout << "Тестирование Quaternion..." << std::endl;
    
    // Тест 1: Конструктор по умолчанию
    Quaterniond q1;
    assert(q1.w() == 1.0);
    assert(q1.x() == 0.0);
    assert(q1.y() == 0.0);
    assert(q1.z() == 0.0);
    
    // Тест 2: Конструктор с параметрами
    Quaterniond q2(2.0, 3.0, 4.0, 5.0);
    assert(q2.w() == 2.0);
    assert(q2.x() == 3.0);
    assert(q2.y() == 4.0);
    assert(q2.z() == 5.0);
    
    // Тест 3: Нормализация
    Quaterniond q3(2.0, 0.0, 0.0, 0.0);
    Quaterniond q3_norm = q3.normalized();
    double norm = q3_norm.norm();
    assert(std::abs(norm - 1.0) < 1e-10);
    assert(std::abs(q3_norm.w() - 1.0) < 1e-10);
    assert(std::abs(q3_norm.x() - 0.0) < 1e-10);
    
    // Тест 4: Создание из угла и оси (используем Vector3 вместо Vector3d)
    Vector3 axis(0.0, 1.0, 0.0); // Ось Y
    Quaterniond q4 = Quaterniond::from_angle_axis(3.14159, axis);
    // Кватернион для поворота на 180 градусов вокруг оси Y
    assert(std::abs(q4.w()) < 1e-6); // cos(pi/2) ≈ 0
    assert(std::abs(q4.x() - 0.0) < 1e-6);
    assert(std::abs(q4.y() - 1.0) < 1e-6); // sin(pi/2) ≈ 1
    assert(std::abs(q4.z() - 0.0) < 1e-6);
    
    // Тест 5: Векторная часть
    Vector3 vec = q4.vector();
    assert(std::abs(vec.x() - 0.0) < 1e-6);
    assert(std::abs(vec.y() - 1.0) < 1e-6);
    assert(std::abs(vec.z() - 0.0) < 1e-6);
    
    // Тест 6: Сопряженный кватернион
    Quaterniond q5(1.0, 2.0, 3.0, 4.0);
    Quaterniond conj = q5.conjugate();
    assert(conj.w() == 1.0);
    assert(conj.x() == -2.0);
    assert(conj.y() == -3.0);
    assert(conj.z() == -4.0);
    
    // Тест 7: Умножение кватернионов
    Quaterniond q6(1.0, 0.0, 0.0, 0.0); // Единичный
    Quaterniond q7(0.0, 1.0, 0.0, 0.0);
    Quaterniond product = q6 * q7;
    assert(std::abs(product.w() - 0.0) < 1e-10);
    assert(std::abs(product.x() - 1.0) < 1e-10);
    assert(std::abs(product.y() - 0.0) < 1e-10);
    assert(std::abs(product.z() - 0.0) < 1e-10);
    
    std::cout << "Все тесты Quaternion пройдены успешно!" << std::endl;
    return 0;
}