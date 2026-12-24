#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Переставить элементы массива в обратном порядке." << std::endl;

    double a[100];
    int n;

    std::cout << "Введите размер массива n (от 1 до 100): ";
    while (!(std::cin >> n) || n < 1 || n > 100)
    {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите" << std::endl;
    }

    std::cout << "Введите элементы массива:" << std::endl;
    for (int i = 0; i < n; i++)
    {
        while (!(std::cin >> a[i]))
        {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите" << std::endl;
        }
    }

    for (int i = 0; i < n / 2; i++)
    {
        double temp = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = temp;
    }

    std::cout << "Новый массив: ";
    for (int i = 0; i < n; i++)
    {
        std::cout << a[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
