#include <iostream>
#include <clocale>
#include <cstdlib>

int readInt()
{
    int x;
    while (!(std::cin >> x))
    {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, введите целое число: ";
    }
    return x;
}

int main()
{
    setlocale(0, "");

    std::cout << "Количество элементов массива на отрезке [c, d]" << std::endl;

    int n;
    std::cout << "Введите n (от 1 до 100): ";
    do
    {
        n = readInt();
        if (n < 1 || n > 100) std::cout << "n должно быть от 1 до 100: ";
    } while (n < 1 || n > 100);

    int* a = new int[n];

    std::cout << "Введите элементы массива:" << std::endl;
    for (int i = 0; i < n; i++)
    {
        *(a + i) = readInt();
    }

    int c, d;
    bool ok;
    do
    {
        std::cout << "Введите c и d (c < d): ";
        c = readInt();
        d = readInt();
        ok = c < d;
        if (!ok) std::cout << "Ошибка: c должно быть меньше d" << std::endl;
    } while (!ok);

    int count = 0;
    for (int* p = a; p < a + n; p++)
    {
        if (*p >= c && *p <= d) count++;
    }

    std::cout << "Элементов на отрезке: " << count << std::endl;

    delete[] a;
    return 0;
}
