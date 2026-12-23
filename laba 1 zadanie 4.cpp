#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n;

    std::cout << "Введите трехзначное число:" << std::endl;
    std::cin >> n;

    int result = (n % 100) * 10 + n / 100;

    std::cout << "Полученное число: " << result << std::endl;

    return 0;
}
