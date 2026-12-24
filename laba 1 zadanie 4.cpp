#include <iostream>
#include <clocale>

int main()
{
    setlocale(LC_ALL, "Russian");

    int n;

    std::cout << "Введите трехзначное число:" << std::endl;
    std::cin >> n;

    int result = (n % 100) * 10 + n / 100;

    std::cout << "Полученное число: " << result << std::endl;

    return 0;
}

