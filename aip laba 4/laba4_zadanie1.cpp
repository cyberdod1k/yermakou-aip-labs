#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Циклический сдвиг массива на n позиций влево." << std::endl;

    double a[100];
    double b[100];
    int k, n;

    std::cout << "Введите размер массива k (от 1 до 100): ";
    while (!(std::cin >> k) || k < 1 || k > 100)
    {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите" << std::endl;
    }

    std::cout << "Введите элементы массива:" << std::endl;
    for (int i = 0; i < k; i++)
    {
        while (!(std::cin >> a[i]))
        {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите" << std::endl;
        }
    }

    std::cout << "Введите n (на сколько сдвинуть): ";
    while (!(std::cin >> n) || n < 0)
    {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите" << std::endl;
    }

    for (int i = 0; i < k; i++)
    {
        b[i] = a[(i + n % k) % k];
    }

    std::cout << "Результат: ";
    for (int i = 0; i < k; i++)
    {
        std::cout << b[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}
