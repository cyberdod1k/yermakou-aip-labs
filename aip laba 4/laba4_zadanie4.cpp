#include <iostream>
#include <clocale>
#include <cstdlib>
#include <ctime>

int main()
{
    setlocale(0, "");

    std::cout << "Разделить все элементы массива 5x10 на наибольший по модулю." << std::endl;

    const int rows = 5;
    const int cols = 10;
    int a[rows][cols];
    double b[rows][cols];
    int max = 0;

    std::srand(std::time(0));

    std::cout << "Исходный массив:" << std::endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            a[i][j] = std::rand() % 101 - 50;
            std::cout << a[i][j] << "\t";

            if (std::abs(a[i][j]) > std::abs(max)) max = a[i][j];
        }
        std::cout << std::endl;
    }

    if (max == 0)
    {
        std::cout << "Все элементы равны 0, делить нельзя" << std::endl;
        return 0;
    }

    std::cout << "Наибольший по модулю: " << max << std::endl;
    std::cout << "Новый массив:" << std::endl;

    std::cout.precision(2);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            b[i][j] = (double)a[i][j] / max + 0.0;
            std::cout << b[i][j] << "\t";
        }
        std::cout << std::endl;
    }

    return 0;
}
