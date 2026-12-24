#include <iostream>
#include <clocale>
#include <cstdlib>

int main()
{
    std::system("chcp 1251 > nul");
    setlocale(0, "");

    std::cout << "Количество букв с слева от буквы ш в каждой строке." << std::endl;

    char a[10][81];
    int n;

    std::cout << "Введите количество строк (от 1 до 10): ";
    while (!(std::cin >> n) || n < 1 || n > 10)
    {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите" << std::endl;
    }
    std::cin.ignore(1000, '\n');

    for (int i = 0; i < n; i++)
    {
        int sh;

        do
        {
            std::cout << "Строка " << i + 1 << " (с одной буквой ш): ";
            if (!std::cin.getline(a[i], 81))
            {
                if (std::cin.eof()) return 0;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                a[i][0] = '\0';
            }

            sh = 0;
            for (int j = 0; a[i][j] != '\0'; j++)
            {
                if (a[i][j] == 'ш' || a[i][j] == 'Ш') sh++;
            }

            if (sh != 1) std::cout << "Ошибка: буква ш должна быть одна" << std::endl;
        } while (sh != 1);
    }

    for (int i = 0; i < n; i++)
    {
        int count = 0;

        for (int j = 0; a[i][j] != 'ш' && a[i][j] != 'Ш'; j++)
        {
            if (a[i][j] == 'с' || a[i][j] == 'С') count++;
        }

        std::cout << "В строке " << i + 1 << " букв с: " << count << std::endl;
    }

    return 0;
}
