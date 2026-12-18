#pragma once

#include "List.h"
#include <stdexcept>
#include <utility>

template <typename T>
class LinkedList : public List<T>
{
private:
    struct Node
    {
        T value;
        Node* prev;
        Node* next;
    };

    Node* head;
    Node* tail;
    std::size_t count;

    Node* nodeAt(std::size_t index) const
    {
        if (index >= count)
            throw std::out_of_range("LinkedList index");

        if (index == count - 1)
            return tail;

        Node* node = head;
        for (std::size_t i = 0; i < index; ++i)
            node = node->next;
        return node;
    }

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {} // конструктор

    LinkedList(const LinkedList&) = delete; //запрещаем копирование 
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() override
    {
        clear();
    }

    void push_back(T value) override
    {
        insert(count, std::move(value));
    }

    void insert(std::size_t index, T value) override
    {
        Node* next = (index == count) ? nullptr : nodeAt(index);
        Node* prev = next ? next->prev : tail;
        Node* node = new Node{std::move(value), prev, next};

        if (prev)
            prev->next = node;
        else
            head = node;

        if (next)
            next->prev = node;
        else
            tail = node;

        ++count;
    }

    std::size_t size() const override { return count; }
    bool empty() const { return count == 0; }

    const T& operator[](std::size_t index) const
    {
        return nodeAt(index)->value;
    }

    class Iterator
    {
        friend class LinkedList;
        Node* node;

        explicit Iterator(Node* node) : node(node) {}

    public:
        const T& operator*() const { return node->value; }
        const T* operator->() const { return &node->value; }
        bool operator!=(Iterator other) const { return node != other.node; }

        Iterator& operator++()
        {
            node = node->next;
            return *this;
        }
    };

    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

    Iterator erase(Iterator it)
    {
        Node* node = it.node;
        if (!node)
            throw std::out_of_range("LinkedList end");

        Node* next = node->next;
        if (node->prev)
            node->prev->next = next;
        else
            head = next;

        if (next)
            next->prev = node->prev;
        else
            tail = node->prev;

        delete node;
        --count;
        return Iterator(next);
    }

    void erase(std::size_t index) override
    {
        erase(Iterator(nodeAt(index)));
    }

    void clear()
    {
        while (head)
            erase(begin());
    }
};
