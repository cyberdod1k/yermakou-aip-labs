#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Если A, B, C идут по порядку, удвоить их, иначе поменять знак." << std::endl;

    double A, B, C;

    std::cout << "Введите три числа A, B, C: ";
    std::cin >> A >> B >> C;

    if (!std::cin)
    {
        std::cout << "Ошибка ввода" << std::endl;
        return 0;
    }

    if ((A < B && B < C) || (A > B && B > C))
    {
        A = A * 2;
        B = B * 2;
        C = C * 2;
    }
    else
    {
        A = 0 - A;
        B = 0 - B;
        C = 0 - C;
    }

    std::cout << "A = " << A << ", B = " << B << ", C = " << C << std::endl;

    return 0;
}
