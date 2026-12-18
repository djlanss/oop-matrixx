#pragma once

#include <cstddef>

template <typename T>
class List
{
public:
    virtual ~List() = default; // деструктор для уничтожения объектов через указатель на базовый класс

    virtual void push_back(T value) = 0; 
    virtual void insert(std::size_t index, T value) = 0;
    virtual void erase(std::size_t index) = 0; 
    virtual std::size_t size() const = 0; //возвращение текущего количества элементов 
};
