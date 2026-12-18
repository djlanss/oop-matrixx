#pragma once

#include "List.h"
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class ArrayList : public List<T>
{
private:
    std::unique_ptr<T[]> data; // умный указатель на массив
    std::size_t count;
    std::size_t capacity;

    void grow() // если места не хватает
    {
        std::size_t newCapacity = capacity * 2;
        auto newData = std::make_unique<T[]>(newCapacity);
        for (std::size_t i = 0; i < count; ++i)
            newData[i] = std::move(data[i]);

        data = std::move(newData);
        capacity = newCapacity;
    }

public:
    ArrayList() : data(std::make_unique<T[]>(1)), count(0), capacity(1) {} // конструктор

    void push_back(T value) override
    {
        insert(count, std::move(value));
    }

    void insert(std::size_t index, T value) override
    {
        if (index > count)
            throw std::out_of_range("ArrayList index");

        if (count == capacity)
            grow();

        for (std::size_t i = count; i > index; --i) // цикл с конца массива
            data[i] = std::move(data[i - 1]);

        data[index] = std::move(value);
        ++count;
    }

    void erase(std::size_t index) override // метод стирания 
    {
        if (index >= count)
            throw std::out_of_range("ArrayList index");

        for (std::size_t i = index; i + 1 < count; ++i)
            data[i] = std::move(data[i + 1]);

        data[--count] = T{};
    }

    std::size_t size() const override { return count; }
    bool empty() const { return count == 0; }

    void clear()
    {
        while (count > 0)
            erase(count - 1);
    }

    const T& operator[](std::size_t index) const
    {
        if (index >= count)
            throw std::out_of_range("ArrayList index");
        return data[index];
    }

    T* begin() { return data.get(); }
    T* end() { return data.get() + count; }
};
