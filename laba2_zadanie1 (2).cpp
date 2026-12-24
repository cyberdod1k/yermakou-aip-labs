#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Стоимость разговора. В субботу и воскресенье скидка 20%." << std::endl;

    const double c = 50;
    double minutes;
    int day;

    std::cout << "Введите длительность разговора в минутах: ";
    std::cin >> minutes;
    std::cout << "Введите день недели (1-7): ";
    std::cin >> day;

    if (!std::cin || minutes <= 0 || day < 1 || day > 7)
    {
        std::cout << "Ошибка ввода" << std::endl;
        return 0;
    }

    double cost = minutes * c;

    if (day == 6 || day == 7)
        cost = cost * 0.8;

    std::cout << "Стоимость разговора: " << cost << " руб." << std::endl;

    return 0;
}
