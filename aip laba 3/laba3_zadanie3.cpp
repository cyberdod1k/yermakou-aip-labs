#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Подсчет чисел в последовательности, конец ввода - 0." << std::endl;

    int x;
    int odd = 0;
    int three = 0;
    int squares = 0;

    std::cout << "Вводите целые числа, в конце 0:" << std::endl;

    while (true)
    {
        if (!(std::cin >> x))
        {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Ошибка ввода, введите целое число" << std::endl;
            continue;
        }

        if (x == 0) break;

        if (x % 2 != 0) odd++;

        if (x % 3 == 0 && x % 5 != 0) three++;

        for (long long k = 2; k * k <= x; k += 2)
        {
            if (k * k == x) squares++;
        }
    }

    std::cout << "Нечетных: " << odd << std::endl;
    std::cout << "Кратных 3 и не кратных 5: " << three << std::endl;
    std::cout << "Квадратов четных чисел: " << squares << std::endl;

    return 0;
}
