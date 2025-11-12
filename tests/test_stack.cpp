#include <gtest/gtest.h>
#include "stack/Stack.hpp"
#include <string>

struct Person
{
    std::string name;
    int age;
    Person(const std::string &n, int a) : name(n), age(a) {}
    bool operator==(const Person &other) const
    {
        return name == other.name && age == other.age;
    }
};

TEST(StackTest, PushPopInt)
{
    FixedBlockMemoryResource resource;
    std::pmr::polymorphic_allocator<int> alloc(&resource);
    Stack<int> s(alloc);

    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.top(), 3);
    s.pop();
    EXPECT_EQ(s.top(), 2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, CopyConstructor)
{
    FixedBlockMemoryResource resource;
    std::pmr::polymorphic_allocator<int> alloc(&resource);
    Stack<int> s1(alloc);
    s1.push(10);
    s1.push(20);

    Stack<int> s2(s1);
    EXPECT_EQ(s2.size(), 2);
    EXPECT_EQ(s2.top(), 20);
    s2.pop();
    EXPECT_EQ(s2.top(), 10);
}

TEST(StackTest, Iterator)
{
    FixedBlockMemoryResource resource;
    std::pmr::polymorphic_allocator<int> alloc(&resource);
    Stack<int> s(alloc);
    s.push(1);
    s.push(2);
    s.push(3);

    std::vector<int> values;
    for (int x : s)
        values.push_back(x);
    EXPECT_EQ(values, std::vector<int>({3, 2, 1}));
}

TEST(StackTest, ComplexType)
{
    FixedBlockMemoryResource resource;
    std::pmr::polymorphic_allocator<Person> alloc(&resource);
    Stack<Person> s(alloc);

    s.push(Person("Alice", 30));
    s.push(Person("Bob", 25));

    EXPECT_EQ(s.top().name, "Bob");
    s.pop();
    EXPECT_EQ(s.top().name, "Alice");
}