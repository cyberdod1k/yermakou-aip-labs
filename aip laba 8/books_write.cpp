#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <clocale>

const char* FILE_NAME = "C:\\Users\\Public\\MyBook.dat";

struct Book
{
    char author[64];
    char title[128];
    char firm[64];
    int year;
    int pages;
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

void readText(char* dest, int size)
{
    std::string s;
    while (s.find_first_not_of(" \t") == std::string::npos)
    {
        if (!std::getline(std::cin, s)) std::exit(0);
    }
    std::strncpy(dest, s.c_str(), size - 1);
    dest[size - 1] = '\0';
}

int main()
{
    std::system("chcp 1251 > nul");
    setlocale(0, "");

    std::cout << "Количество книг (от 1 до 100): ";
    int n = readInt(1, 100);

    Book* books = new Book[n]();

    for (int i = 0; i < n; i++)
    {
        std::cout << "Книга " << i + 1 << std::endl;
        std::cout << "Ф.И.О. автора: ";
        readText(books[i].author, 64);
        std::cout << "Название: ";
        readText(books[i].title, 128);
        std::cout << "Издательство: ";
        readText(books[i].firm, 64);
        std::cout << "Год издания: ";
        books[i].year = readInt(1450, 2026);
        std::cout << "Количество страниц: ";
        books[i].pages = readInt(1, 10000);
    }

    FILE* f = std::fopen(FILE_NAME, "wb");
    if (f == nullptr)
    {
        std::cout << "Не удалось создать файл" << std::endl;
        delete[] books;
        return 1;
    }

    std::fwrite(&n, sizeof(int), 1, f);
    std::fwrite(books, sizeof(Book), n, f);
    std::fclose(f);

    std::cout << "Данные сохранены в файл" << std::endl;

    delete[] books;
    return 0;
}
