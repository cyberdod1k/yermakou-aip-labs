#include <iostream>
#include <clocale>

int main()
{
    setlocale(LC_ALL, "Russian");

    double a, b;

    std::cout << "Введите два ненулевых числа:" << std::endl;
    std::cin >> a >> b;

    double a2 = a * a;
    double b2 = b * b;

    std::cout << "Сумма квадратов: " << a2 + b2 << std::endl;
    std::cout << "Разность квадратов: " << a2 - b2 << std::endl;
    std::cout << "Произведение квадратов: " << a2 * b2 << std::endl;
    std::cout << "Частное квадратов: " << a2 / b2 << std::endl;

    return 0;
}
