#ifndef STACK_IPP
#define STACK_IPP

#include "Stack.hpp"
#include <algorithm>
#include <utility>

template <typename T>
Stack<T>::Node::Node(const T &v, Node *n, const value_allocator_type &alloc)
    : value(v), next(n)
{
    std::allocator_traits<value_allocator_type>::construct(
        const_cast<value_allocator_type &>(alloc), &value, v);
}

template <typename T>
Stack<T>::Node::Node(T &&v, Node *n, const value_allocator_type &alloc)
    : value(std::move(v)), next(n)
{
    std::allocator_traits<value_allocator_type>::construct(
        const_cast<value_allocator_type &>(alloc), &value, std::move(v));
}

template <typename T>
Stack<T>::Stack(const value_allocator_type &a)
    : head(nullptr), value_alloc(a), node_alloc(a.resource()) {}

template <typename T>
Stack<T>::Stack(const Stack &other)
    : head(nullptr),
      value_alloc(other.value_alloc),
      node_alloc(other.value_alloc.resource())
{
    Node *curr = other.head;
    Node *prev = nullptr;
    while (curr)
    {
        Node *new_node = create_node(curr->value, prev);
        if (!prev)
            head = new_node;
        prev = new_node;
        curr = curr->next;
    }
    reverse_stack(head);
}

template <typename T>
Stack<T>::Stack(Stack &&other) noexcept
    : head(other.head),
      value_alloc(std::move(other.value_alloc)),
      node_alloc(std::move(other.node_alloc))
{
    other.head = nullptr;
}

template <typename T>
Stack<T> &Stack<T>::operator=(Stack other)
{
    swap(other);
    return *this;
}

template <typename T>
Stack<T>::~Stack() { clear(); }

template <typename T>
void Stack<T>::swap(Stack &other) noexcept
{
    using std::swap;
    swap(head, other.head);

    swap(value_alloc, other.value_alloc);

    auto temp_resource = node_alloc.resource();
    node_alloc = std::pmr::polymorphic_allocator<std::byte>(other.node_alloc.resource());
    other.node_alloc = std::pmr::polymorphic_allocator<std::byte>(temp_resource);
}

template <typename T>
void Stack<T>::push(const T &value) { head = create_node(value, head); }

template <typename T>
void Stack<T>::push(T &&value) { head = create_node(std::move(value), head); }

template <typename T>
void Stack<T>::pop()
{
    if (!head)
        return;
    Node *old = head;
    head = head->next;
    destroy_node(old);
}

template <typename T>
T &Stack<T>::top() { return head->value; }

template <typename T>
const T &Stack<T>::top() const { return head->value; }

template <typename T>
bool Stack<T>::empty() const { return head == nullptr; }

template <typename T>
std::size_t Stack<T>::size() const
{
    std::size_t count = 0;
    for (Node *n = head; n; n = n->next)
        ++count;
    return count;
}

template <typename T>
void Stack<T>::clear()
{
    while (head)
        pop();
}

template <typename T>
typename Stack<T>::iterator Stack<T>::begin() { return iterator(head); }

template <typename T>
typename Stack<T>::iterator Stack<T>::end() { return iterator(nullptr); }

template <typename T>
const typename Stack<T>::iterator Stack<T>::begin() const { return iterator(head); }

template <typename T>
const typename Stack<T>::iterator Stack<T>::end() const { return iterator(nullptr); }

template <typename T>
typename Stack<T>::Node *Stack<T>::create_node(const T &v, Node *next)
{
    std::byte *raw = node_alloc.allocate(sizeof(Node));
    Node *node = new (raw) Node(v, next, value_alloc);
    return node;
}

template <typename T>
typename Stack<T>::Node *Stack<T>::create_node(T &&v, Node *next)
{
    std::byte *raw = node_alloc.allocate(sizeof(Node));
    Node *node = new (raw) Node(std::move(v), next, value_alloc);
    return node;
}

template <typename T>
void Stack<T>::destroy_node(Node *node)
{
    node->~Node();
    node_alloc.deallocate(reinterpret_cast<std::byte *>(node), sizeof(Node));
}

template <typename T>
void Stack<T>::reverse_stack(Node *&head)
{
    Node *prev = nullptr;
    Node *curr = head;
    Node *next = nullptr;
    while (curr)
    {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    head = prev;
}

#endif // STACK_IPP