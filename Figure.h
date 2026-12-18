#pragma once

// класс для объектов, которые рисуются в консоли (линии и взрывы)
class Figure
{
public:
    virtual ~Figure() = default;

    virtual void draw() const = 0;
    virtual void clear() const = 0;
};
