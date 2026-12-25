#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstdlib>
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

struct Node
{
    Book book;
    Node* next;
};

int main()
{
    std::system("chcp 1251 > nul");
    setlocale(0, "");

    FILE* f = std::fopen(FILE_NAME, "rb");
    if (f == nullptr)
    {
        std::cout << "Файл не найден. Сначала запустите программу записи" << std::endl;
        return 1;
    }

    int n = 0;
    std::fread(&n, sizeof(int), 1, f);

    Node* head = nullptr;
    Node* tail = nullptr;
    Book b;

    for (int i = 0; i < n && std::fread(&b, sizeof(Book), 1, f) == 1; i++)
    {
        Node* node = new Node{ b, nullptr };

        if (head == nullptr) head = node;
        else tail->next = node;

        tail = node;
    }
    std::fclose(f);

    for (Node* p = head; p != nullptr; p = p->next)
    {
        std::cout << p->book.author << ", " << p->book.title << ", " << p->book.firm
                  << ", " << p->book.year << " г., " << p->book.pages << " стр." << std::endl;
    }

    while (head != nullptr)
    {
        Node* next = head->next;
        delete head;
        head = next;
    }

    return 0;
}
