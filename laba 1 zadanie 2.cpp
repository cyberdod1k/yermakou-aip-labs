#include <iostream>
#include <clocale>

int main()
{
    setlocale(LC_ALL, "Russian");

    bool X = false, Y = false, Z = true;

    bool a = X || (Y && !Z);
    bool b = !X && !Y;
    bool c = !(X && Z) || Y;

    std::cout << "а) " << a << std::endl;
    std::cout << "б) " << b << std::endl;
    std::cout << "в) " << c << std::endl;

    return 0;
}
