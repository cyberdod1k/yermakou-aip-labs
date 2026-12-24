#include <iostream>
#include <clocale>

int main()
{
    setlocale(0, "");

    std::cout << "Слово «сантиметр» в правильной форме (число от 1 до 99)." << std::endl;

    int n;

    std::cout << "Введите число от 1 до 99: ";
    std::cin >> n;

    if (!std::cin || n < 1 || n > 99)
    {
        std::cout << "Ошибка ввода" << std::endl;
        return 0;
    }

    int last = n % 10;

    if (n >= 11 && n <= 14)
        last = 0;

    switch (last)
    {
    case 1:
        std::cout << n << " сантиметр" << std::endl;
        break;
    case 2:
    case 3:
    case 4:
        std::cout << n << " сантиметра" << std::endl;
        break;
    default:
        std::cout << n << " сантиметров" << std::endl;
    }

    return 0;
}
