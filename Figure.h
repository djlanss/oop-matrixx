#pragma once

// Общий абстрактный базовый класс для объектов, которые рисуются в консоли.
class Figure
{
public:
    virtual ~Figure() = default;

    virtual void draw() const = 0;
    virtual void clear() const = 0;
};
