#include <iostream>
#include <iomanip>
#include <clocale>
#include <cstdlib>
#include <ctime>

int readSize(const char* name)
{
    int x;
    std::cout << "Введите " << name << " (от 1 до 20): ";
    while (!(std::cin >> x) || x < 1 || x > 20)
    {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите: ";
    }
    return x;
}

void print(const int* a, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            std::cout << std::setw(5) << *(a + i * m + j);
        }
        std::cout << std::endl;
    }
}

int main()
{
    setlocale(0, "");

    std::cout << "Поменять местами максимальный отрицательный и минимальный положительный элементы" << std::endl;

    int n = readSize("количество строк");
    int m = readSize("количество столбцов");

    int* a = new int[n * m];
    std::srand(std::time(0));

    for (int* p = a; p < a + n * m; p++)
    {
        *p = std::rand() % 101 - 50;
    }

    std::cout << "Исходная матрица:" << std::endl;
    print(a, n, m);

    int* maxNeg = nullptr;
    int* minPos = nullptr;

    for (int* p = a; p < a + n * m; p++)
    {
        if (*p < 0 && (maxNeg == nullptr || *p > *maxNeg)) maxNeg = p;
        if (*p > 0 && (minPos == nullptr || *p < *minPos)) minPos = p;
    }

    if (maxNeg == nullptr || minPos == nullptr)
    {
        std::cout << "Нет отрицательных или положительных элементов" << std::endl;
    }
    else
    {
        std::cout << "Меняем " << *maxNeg << " и " << *minPos << std::endl;

        int temp = *maxNeg;
        *maxNeg = *minPos;
        *minPos = temp;

        std::cout << "Новая матрица:" << std::endl;
        print(a, n, m);
    }

    delete[] a;
    return 0;
}
