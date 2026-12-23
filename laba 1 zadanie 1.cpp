#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const double PI = 3.14159265;
    double R;

    std::cout << "Введите радиус окружности:" << std::endl;
    std::cin >> R;

    double L = 2 * PI * R;
    double S = PI * R * R;

    std::cout << "Длина окружности равна " << L
        << " и площадь окружности равна " << S << std::endl;

    return 0;
}
