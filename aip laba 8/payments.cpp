#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <clocale>

struct Payment
{
    char date[11];
    int order;
    char text[61];
    int code;
    int account;
    long long sum;
};

struct Customer
{
    int code;
    char name[61];
};

struct Record
{
    char date[11];
    int order;
    char text[61];
    char customer[61];
    int account;
    long long sum;
};

std::string trim(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t\r");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}

std::vector<std::string> split(const std::string& line)
{
    std::vector<std::string> parts;
    std::stringstream stream(line);
    std::string part;
    while (std::getline(stream, part, ';'))
    {
        parts.push_back(trim(part));
    }
    return parts;
}

bool toNumber(const std::string& s, long long& x)
{
    char* end;
    x = std::strtoll(s.c_str(), &end, 10);
    return !s.empty() && *end == '\0';
}

void copyText(char* dest, const std::string& s, int size)
{
    std::strncpy(dest, s.c_str(), size - 1);
    dest[size - 1] = '\0';
}

bool paymentsToBinary(const char* textName, const char* binName)
{
    std::ifstream in(textName);
    if (!in)
    {
        std::cout << "Нет файла " << textName << std::endl;
        return false;
    }
    FILE* out = std::fopen(binName, "wb");
    if (out == nullptr) return false;

    std::string line;
    while (std::getline(in, line))
    {
        if (trim(line).empty()) continue;

        std::vector<std::string> v = split(line);
        long long order, code, account, sum;

        if (v.size() != 6 || v[0].size() != 10 || !toNumber(v[1], order) || !toNumber(v[3], code)
            || !toNumber(v[4], account) || !toNumber(v[5], sum))
        {
            std::cout << "Пропущена неверная строка: " << line << std::endl;
            continue;
        }

        Payment p = {};
        copyText(p.date, v[0], 11);
        p.order = (int)order;
        copyText(p.text, v[2], 61);
        p.code = (int)code;
        p.account = (int)account;
        p.sum = sum;
        std::fwrite(&p, sizeof(Payment), 1, out);
    }
    std::fclose(out);
    return true;
}

bool customersToBinary(const char* textName, const char* binName)
{
    std::ifstream in(textName);
    if (!in)
    {
        std::cout << "Нет файла " << textName << std::endl;
        return false;
    }
    FILE* out = std::fopen(binName, "wb");
    if (out == nullptr) return false;

    std::string line;
    while (std::getline(in, line))
    {
        if (trim(line).empty()) continue;

        std::vector<std::string> v = split(line);
        long long code;

        if (v.size() != 2 || !toNumber(v[0], code))
        {
            std::cout << "Пропущена неверная строка: " << line << std::endl;
            continue;
        }

        Customer c = {};
        c.code = (int)code;
        copyText(c.name, v[1], 61);
        std::fwrite(&c, sizeof(Customer), 1, out);
    }
    std::fclose(out);
    return true;
}

bool lessCode(const Payment& a, const Payment& b)
{
    return a.code < b.code;
}

void sortInMemory(const char* name)
{
    std::vector<Payment> list;
    Payment p;

    FILE* f = std::fopen(name, "rb");
    if (f == nullptr) return;
    while (std::fread(&p, sizeof(Payment), 1, f) == 1) list.push_back(p);
    std::fclose(f);

    std::stable_sort(list.begin(), list.end(), lessCode);

    f = std::fopen(name, "wb");
    if (f == nullptr) return;
    for (size_t i = 0; i < list.size(); i++) std::fwrite(&list[i], sizeof(Payment), 1, f);
    std::fclose(f);
}

void sortOnDisk(const char* name)
{
    FILE* f = std::fopen(name, "r+b");
    if (f == nullptr) return;

    std::fseek(f, 0, SEEK_END);
    long size = sizeof(Customer);
    long n = std::ftell(f) / size;

    for (long i = 0; i < n - 1; i++)
    {
        for (long j = 0; j < n - 1 - i; j++)
        {
            Customer a, b;
            std::fseek(f, j * size, SEEK_SET);
            std::fread(&a, size, 1, f);
            std::fread(&b, size, 1, f);

            if (a.code > b.code)
            {
                std::fseek(f, j * size, SEEK_SET);
                std::fwrite(&b, size, 1, f);
                std::fwrite(&a, size, 1, f);
                std::fflush(f);
            }
        }
    }
    std::fclose(f);
}

void merge(const char* paymentsName, const char* customersName, const char* resultName)
{
    FILE* fp = std::fopen(paymentsName, "rb");
    FILE* fc = std::fopen(customersName, "rb");
    FILE* out = std::fopen(resultName, "wb");
    if (fp == nullptr || fc == nullptr || out == nullptr) std::exit(1);

    Payment p;
    Customer c;
    bool hasCustomer = std::fread(&c, sizeof(Customer), 1, fc) == 1;

    while (std::fread(&p, sizeof(Payment), 1, fp) == 1)
    {
        while (hasCustomer && c.code < p.code)
        {
            hasCustomer = std::fread(&c, sizeof(Customer), 1, fc) == 1;
        }

        Record r = {};
        copyText(r.date, p.date, 11);
        r.order = p.order;
        copyText(r.text, p.text, 61);
        copyText(r.customer, hasCustomer && c.code == p.code ? c.name : "неизвестен", 61);
        r.account = p.account;
        r.sum = p.sum;
        std::fwrite(&r, sizeof(Record), 1, out);
    }

    std::fclose(fp);
    std::fclose(fc);
    std::fclose(out);
}

void print(const Record& r)
{
    std::cout << r.date << "; " << r.order << "; " << r.text << "; " << r.customer
              << "; " << r.account << "; " << r.sum << std::endl;
}

long long readNumber(const char* prompt)
{
    std::string s;
    long long x;
    std::cout << prompt;
    while (true)
    {
        if (!std::getline(std::cin, s)) std::exit(0);
        if (toNumber(trim(s), x)) return x;
        std::cout << "Ошибка, введите целое число: ";
    }
}

std::string dateKey(const Record& r)
{
    std::string d = r.date;
    return d.substr(6, 4) + d.substr(3, 2) + d.substr(0, 2);
}

bool earlier(const Record& a, const Record& b)
{
    return dateKey(a) < dateKey(b);
}

bool lessSum(const Record& a, const Record& b)
{
    return a.sum < b.sum;
}

void solve(const char* inputName, const char* outputName)
{
    std::vector<Record> list;
    Record r;

    FILE* f = std::fopen(inputName, "rb");
    if (f == nullptr) return;
    while (std::fread(&r, sizeof(Record), 1, f) == 1) list.push_back(r);
    std::fclose(f);

    int choice;
    do
    {
        std::cout << std::endl
                  << "1 - Поиск по тексту в названии заказчика" << std::endl
                  << "2 - Записи с суммой в диапазоне" << std::endl
                  << "3 - Изменить сумму по номеру платежного поручения" << std::endl
                  << "4 - Удалить записи по номеру счета" << std::endl
                  << "5 - Поменять местами минимальную и максимальную суммы" << std::endl
                  << "6 - Упорядочить по дате" << std::endl
                  << "7 - Показать все записи" << std::endl
                  << "0 - Выход" << std::endl;

        choice = (int)readNumber("Ваш выбор: ");
        int found = 0;

        if (choice == 1)
        {
            std::string text;
            std::cout << "Введите текст: ";
            std::getline(std::cin, text);
            for (size_t i = 0; i < list.size(); i++)
            {
                if (std::string(list[i].customer).find(text) != std::string::npos)
                {
                    print(list[i]);
                    found++;
                }
            }
            if (found == 0) std::cout << "Ничего не найдено" << std::endl;
        }
        else if (choice == 2)
        {
            long long a = readNumber("Сумма от: ");
            long long b = readNumber("Сумма до: ");
            if (a > b) std::cout << "Ошибка: начало больше конца" << std::endl;
            else
            {
                for (size_t i = 0; i < list.size(); i++)
                {
                    if (list[i].sum >= a && list[i].sum <= b)
                    {
                        print(list[i]);
                        found++;
                    }
                }
                if (found == 0) std::cout << "Ничего не найдено" << std::endl;
            }
        }
        else if (choice == 3)
        {
            long long order = readNumber("Номер платежного поручения: ");
            for (size_t i = 0; i < list.size(); i++)
            {
                if (list[i].order == order)
                {
                    list[i].sum = readNumber("Новая сумма: ");
                    print(list[i]);
                    found++;
                }
            }
            if (found == 0) std::cout << "Такого номера нет" << std::endl;
        }
        else if (choice == 4)
        {
            long long account = readNumber("Номер счета: ");
            for (size_t i = 0; i < list.size(); )
            {
                if (list[i].account == account)
                {
                    list.erase(list.begin() + i);
                    found++;
                }
                else i++;
            }
            std::cout << "Удалено записей: " << found << std::endl;
        }
        else if (choice == 5)
        {
            if (list.empty()) std::cout << "Список пуст" << std::endl;
            else
            {
                std::iter_swap(std::min_element(list.begin(), list.end(), lessSum),
                               std::max_element(list.begin(), list.end(), lessSum));
                std::cout << "Записи поменяны местами" << std::endl;
            }
        }
        else if (choice == 6)
        {
            std::stable_sort(list.begin(), list.end(), earlier);
            std::cout << "Записи упорядочены" << std::endl;
        }
        else if (choice == 7)
        {
            for (size_t i = 0; i < list.size(); i++) print(list[i]);
        }
        else if (choice != 0)
        {
            std::cout << "Нет такого пункта" << std::endl;
        }
    } while (choice != 0);

    f = std::fopen(outputName, "wb");
    if (f == nullptr) return;
    for (size_t i = 0; i < list.size(); i++) std::fwrite(&list[i], sizeof(Record), 1, f);
    std::fclose(f);
}

void binaryToText(const char* binName, const char* textName)
{
    FILE* f = std::fopen(binName, "rb");
    if (f == nullptr) return;
    std::ofstream out(textName);

    Record r;
    while (std::fread(&r, sizeof(Record), 1, f) == 1)
    {
        out << r.date << "; " << r.order << "; " << r.text << "; " << r.customer
            << "; " << r.account << "; " << r.sum << std::endl;
    }
    std::fclose(f);
}

int main()
{
    std::system("chcp 1251 > nul");
    setlocale(0, "");

    if (!paymentsToBinary("payments.txt", "payments.bin")) return 1;
    if (!customersToBinary("customers.txt", "customers.bin")) return 1;

    sortInMemory("payments.bin");
    sortOnDisk("customers.bin");
    merge("payments.bin", "customers.bin", "M1.bin");

    solve("M1.bin", "M2.bin");

    binaryToText("M2.bin", "M2.txt");
    std::cout << "Результат сохранен в M2.txt" << std::endl;

    return 0;
}
