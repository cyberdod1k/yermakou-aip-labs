#include <iostream>
#include <string>
#include <clocale>
#include <cstdlib>

struct Discipline
{
    std::string name;
    int mark;
};

struct Student
{
    std::string fio;
    int count;
    Discipline* list;
};

int readInt(int min, int max)
{
    int x;
    while (!(std::cin >> x) || x < min || x > max)
    {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Ошибка, введите число от " << min << " до " << max << ": ";
    }
    std::cin.ignore(1000, '\n');
    return x;
}

std::string readText()
{
    std::string s;
    while (s.find_first_not_of(" \t") == std::string::npos)
    {
        if (!std::getline(std::cin, s)) std::exit(0);
    }
    return s;
}

double average(const Student& s)
{
    int sum = 0;
    for (int i = 0; i < s.count; i++)
    {
        sum += s.list[i].mark;
    }
    return (double)sum / s.count;
}

int main()
{
    std::system("chcp 1251 > nul");
    setlocale(0, "");

    std::cout << "Введите количество студентов (от 1 до 100): ";
    int n = readInt(1, 100);

    Student* group = new Student[n];

    for (int i = 0; i < n; i++)
    {
        std::cout << std::endl << "Студент " << i + 1 << std::endl;
        std::cout << "Ф.И.О.: ";
        group[i].fio = readText();

        std::cout << "Количество дисциплин (от 4 до 10): ";
        group[i].count = readInt(4, 10);
        group[i].list = new Discipline[group[i].count];

        for (int j = 0; j < group[i].count; j++)
        {
            std::cout << "Название дисциплины " << j + 1 << ": ";
            group[i].list[j].name = readText();
            std::cout << "Оценка (от 2 до 5): ";
            group[i].list[j].mark = readInt(2, 5);
        }
    }

    std::cout << std::endl << "Введенные данные:" << std::endl;
    int result = 0;

    for (int i = 0; i < n; i++)
    {
        std::cout << i + 1 << ". " << group[i].fio << std::endl;

        for (int j = 0; j < group[i].count; j++)
        {
            std::cout << "   " << group[i].list[j].name << ": " << group[i].list[j].mark << std::endl;
        }

        double avg = average(group[i]);
        std::cout << "   Средний балл: " << avg << std::endl;

        if (avg >= 4 && avg <= 5) result++;
    }

    std::cout << std::endl << "Студентов со средним баллом от 4 до 5: " << result << std::endl;

    for (int i = 0; i < n; i++)
    {
        delete[] group[i].list;
    }
    delete[] group;

    return 0;
}
