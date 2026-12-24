#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Произведение чисел, введенных до первого отрицательного." << std::endl;

    double x;
    double product = 1;
    int count = 0;

    std::cout << "Вводите числа, в конце отрицательное:" << std::endl;

    while (true)
    {
        if (!(std::cin >> x))
        {
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Ошибка ввода, введите число" << std::endl;
            continue;
        }

        if (x < 0) break;

        product *= x;
        count++;
    }

    if (count == 0)
        std::cout << "Чисел до отрицательного нет" << std::endl;
    else
        std::cout << "Произведение: " << product << std::endl;

    return 0;
}
