#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Сумма квадратов всех целых чисел от A до B (A < B)." << std::endl;

    int A, B;
    bool ok;

    do
    {
        std::cout << "Введите целые A и B (от -10000 до 10000, A < B): ";
        ok = true;

        if (!(std::cin >> A >> B) || A >= B || A < -10000 || B > 10000)
        {
            ok = false;
            std::cout << "Ошибка ввода" << std::endl;
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(1000, '\n');
        }
    } while (!ok);

    long long sum = 0;

    for (int i = A; i <= B; i++)
    {
        sum += i * i;
    }

    std::cout << "Сумма квадратов: " << sum << std::endl;

    return 0;
}
