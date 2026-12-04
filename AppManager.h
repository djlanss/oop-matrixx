#pragma once

#include <memory>
#include "Line.h"
#include <vector>


class ApplicationManager
{
public:
    ApplicationManager(int frequency, int speed, int length, char epilepsyMode);

    void run();

private:
    bool createLine();

    bool isLineFinished(const Line* line) const; // добавила параметры указатель на линию

    void renderNewCharacter(Line* line);

    void clearRemovedCharacter(Line* line);

    void drawCell(int x, int y);

    int frequency;
    int speed;
    int length;
    char epilepsyMode;
    std::vector<std::unique_ptr<Line>> lines; // массив линий вместо одной
};