#pragma once
#include "FixedBlockMemoryResource.hpp"
#include <memory_resource>
#include <cstddef>
#include <iterator>
#include <utility>

template <typename T>
class Stack
{
public:
    using value_allocator_type = std::pmr::polymorphic_allocator<T>;
    using node_allocator_type = std::pmr::polymorphic_allocator<std::byte>; 

private:
    struct Node
    {
        T value;
        Node *next;

        Node(const T &v, Node *n, const value_allocator_type &alloc);
        Node(T &&v, Node *n, const value_allocator_type &alloc);
        ~Node() = default;
    };

    Node *head;
    [[no_unique_address]] value_allocator_type value_alloc;
    [[no_unique_address]] node_allocator_type node_alloc;

public:
    explicit Stack(const value_allocator_type &a = value_allocator_type());
    Stack(const Stack &other);
    Stack(Stack &&other) noexcept;
    Stack &operator=(Stack other);
    ~Stack();

    void swap(Stack &other) noexcept;

    void push(const T &value);
    void push(T &&value);
    void pop();
    T &top();
    const T &top() const;
    bool empty() const;
    std::size_t size() const;
    void clear();

    class iterator
    {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T *;
        using reference = T &;

        iterator() : current(nullptr) {}
        explicit iterator(Node *n) : current(n) {}

        reference operator*() const { return current->value; }
        pointer operator->() const { return &(current->value); }
        iterator &operator++()
        {
            current = current->next;
            return *this;
        }
        iterator operator++(int)
        {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        friend bool operator==(const iterator &a, const iterator &b) { return a.current == b.current; }
        friend bool operator!=(const iterator &a, const iterator &b) { return !(a == b); }

    private:
        Node *current;
        friend class Stack;
    };

    iterator begin();
    iterator end();
    const iterator begin() const;
    const iterator end() const;

private:
    Node *create_node(const T &v, Node *next);
    Node *create_node(T &&v, Node *next);
    void destroy_node(Node *node);
    static void reverse_stack(Node *&head);
};

#include "Stack.ipp"