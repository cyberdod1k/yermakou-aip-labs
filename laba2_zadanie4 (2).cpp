#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Открыт ли магазин в указанное время." << std::endl;

    int a11, b11, a12, b12;
    int a21, b21, a22, b22;
    int n, m;

    std::cout << "Первый интервал (часы минуты открытия, часы минуты закрытия): ";
    std::cin >> a11 >> b11 >> a12 >> b12;
    std::cout << "Второй интервал (так же): ";
    std::cin >> a21 >> b21 >> a22 >> b22;
    std::cout << "Время прихода покупателя (часы минуты): ";
    std::cin >> n >> m;

    if (!std::cin ||
        a11 < 0 || a11 > 23 || b11 < 0 || b11 > 59 ||
        a12 < 0 || a12 > 23 || b12 < 0 || b12 > 59 ||
        a21 < 0 || a21 > 23 || b21 < 0 || b21 > 59 ||
        a22 < 0 || a22 > 23 || b22 < 0 || b22 > 59 ||
        n < 0 || n > 23 || m < 0 || m > 59)
    {
        std::cout << "Ошибка ввода" << std::endl;
        return 0;
    }

    int start1 = a11 * 60 + b11;
    int end1 = a12 * 60 + b12;
    int start2 = a21 * 60 + b21;
    int end2 = a22 * 60 + b22;
    int time = n * 60 + m;

    if (start1 >= end1 || start2 >= end2)
    {
        std::cout << "Ошибка: открытие должно быть раньше закрытия" << std::endl;
        return 0;
    }

    int open = (time >= start1 && time < end1) || (time >= start2 && time < end2);

    switch (open)
    {
    case 1:
        std::cout << "Магазин открыт" << std::endl;
        break;
    default:
        std::cout << "Магазин закрыт" << std::endl;
    }

    return 0;
}
