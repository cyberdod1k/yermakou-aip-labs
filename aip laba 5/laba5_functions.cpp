#include <iostream>
#include <iomanip>
#include <clocale>
#include <cstdlib>
#include <ctime>

double sum(const double arr[], int size)
{
    double s = 0;
    for (int i = 0; i < size; i++)
    {
        s += arr[i];
    }
    return s;
}

bool readSize(const char* text, int& value)
{
    char* end;
    long x = std::strtol(text, &end, 10);

    if (*end != '\0' || x < 1 || x > 20) return false;

    value = x;
    return true;
}

void print(const double a[][20], int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            std::cout << std::setw(8) << a[i][j];
        }
        std::cout << "   сумма = " << sum(a[i], m) << std::endl;
    }
}

int main(int argc, char* argv[])
{
    setlocale(0, "");

    int n, m;

    if (argc != 3 || !readSize(argv[1], n) || !readSize(argv[2], m))
    {
        std::cout << "Ошибка: укажите два аргумента n и m (от 1 до 20)" << std::endl;
        return 1;
    }

    double a[20][20];
    std::srand(std::time(0));

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            a[i][j] = (std::rand() % 201 - 100) / 10.0;
        }
    }

    std::cout << "Исходная матрица:" << std::endl;
    print(a, n, m);

    for (int i = 0; i < n - 1; i++)
    {
        for (int k = 0; k < n - 1 - i; k++)
        {
            if (sum(a[k], m) < sum(a[k + 1], m))
            {
                for (int j = 0; j < m; j++)
                {
                    double temp = a[k][j];
                    a[k][j] = a[k + 1][j];
                    a[k + 1][j] = temp;
                }
            }
        }
    }

    std::cout << "Отсортированная матрица:" << std::endl;
    print(a, n, m);

    return 0;
}
