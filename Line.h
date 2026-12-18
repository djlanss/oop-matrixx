#pragma once

#include "LinkedList.h"
#include <chrono>
#include "Character.h"
#include "Figure.h"

class Line : public Figure
{
public:
    Line(int length, int x, int y, char epilepsyMode, int speed);

    bool isTimeToMove(std::chrono::steady_clock::time_point now) const;
    void move(std::chrono::steady_clock::time_point now);

    // Удаляет первый символ и уменьшает оставшуюся длину линии.
    bool explodeHead();

    int getLength() const;
    int getX() const;
    int getY() const;

    const Character& getNewCharacter() const;
    int getNewCharacterX() const;
    int getNewCharacterY() const;

    bool hasRemovedCharacter() const;
    int getRemovedCharacterX() const;
    int getRemovedCharacterY() const;

    int getCharacterCount() const;
    const Character& getCharacter(int index) const;

    void draw() const override;
    void clear() const override;

private:
    Character createCharacter() const;

    int length;
    int x;
    int y;
    char epilepsyMode;

    CharacterColor lineColor;
    LinkedList<Character> characters; //новый связанный список 

    int removedCharacterX;
    bool characterRemoved;

    int moveDelayMs;
    std::chrono::steady_clock::time_point lastMoveTime;
};
