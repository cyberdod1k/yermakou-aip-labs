#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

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
