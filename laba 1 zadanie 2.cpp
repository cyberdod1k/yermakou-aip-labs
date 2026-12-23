#include <iostream>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    bool X = false, Y = false, Z = true;

    bool a = X || (Y && !Z);
    bool b = !X && !Y;
    bool c = !(X && Z) || Y;

    std::cout << "а) " << a << std::endl;
    std::cout << "б) " << b << std::endl;
    std::cout << "в) " << c << std::endl;

    return 0;
}
