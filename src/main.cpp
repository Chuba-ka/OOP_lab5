// src/main.cpp
#include "stack/Stack.hpp"
#include <iostream>
#include <cstring>

struct Person
{
    char name[32];
    int age;
    double salary;

    Person(const char *n, int a, double s) : age(a), salary(s)
    {
        std::strncpy(name, n, 31);
        name[31] = '\0';
    }

    friend std::ostream &operator<<(std::ostream &os, const Person &p)
    {
        return os << "{ " << p.name << ", " << p.age << ", " << p.salary << " }";
    }
};

int main()
{
    FixedBlockMemoryResource resource;

    {
        std::pmr::polymorphic_allocator<int> alloc(&resource);
        Stack<int> s(alloc);
        s.push(10);
        s.push(20);
        s.push(30);

        std::cout << "Stack<int>: ";
        for (int x : s)
            std::cout << x << " ";
        std::cout << "\n";
    }

    {
        std::pmr::polymorphic_allocator<Person> alloc(&resource);
        Stack<Person> ps(alloc);

        ps.push(Person("Alice", 30, 70000));
        ps.push(Person("Bob", 25, 55000));

        std::cout << "\nStack<Person>:\n";
        for (const auto &p : ps)
        {
            std::cout << "  " << p << "\n";
        }
    }

    std::cout << "\nMemory cleaned up.\n";
    return 0;
}