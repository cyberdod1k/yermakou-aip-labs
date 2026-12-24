#include <iostream>
#include <clocale>

int main()
{
    setlocale(LC_ALL, "Russian");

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
