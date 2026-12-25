#include <iostream>
#include <clocale>
#include <cmath>

double f(double x)
{
    return 7 * std::sin(x) * std::sin(x);
}

double minRec(double a, double b, double eps)
{
    if (b - a <= eps) return (a + b) / 2;

    double c = (a + b) / 2;
    double x1 = c - eps / 4;
    double x2 = c + eps / 4;

    if (f(x1) < f(x2)) return minRec(a, x2, eps);
    else return minRec(x1, b, eps);
}

double minLoop(double a, double b, double eps)
{
    while (b - a > eps)
    {
        double c = (a + b) / 2;
        double x1 = c - eps / 4;
        double x2 = c + eps / 4;

        if (f(x1) < f(x2)) b = x2;
        else a = x1;
    }
    return (a + b) / 2;
}

int main()
{
    setlocale(0, "");

    std::cout << "Минимум функции 7*sin^2(x) на отрезке [2, 6]" << std::endl;

    double eps;
    std::cout << "Введите точность (от 0.000001 до 1, например 0.01): ";

    while (!(std::cin >> eps) || eps < 0.000001 || eps > 1)
    {
        if (std::cin.eof()) return 0;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка ввода, повторите: ";
    }

    double r = minRec(2, 6, eps);
    double s = minLoop(2, 6, eps);

    std::cout << "С рекурсией: x = " << r << ", f(x) = " << f(r) << std::endl;
    std::cout << "Без рекурсии: x = " << s << ", f(x) = " << f(s) << std::endl;

    return 0;
}
