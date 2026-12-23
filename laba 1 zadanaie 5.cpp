#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int A, B;

    std::cout << "Введите два целых числа:" << std::endl;
    std::cin >> A >> B;

    bool result = (A % 2 != 0) && (B % 2 != 0);

    std::cout << "Каждое из чисел нечетное (1 - да, 0 - нет): " << result << std::endl;

    return 0;
}
