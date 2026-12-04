#pragma once

#include <deque>
#include <chrono>
#include "Character.h"

class Line
{
public:
    Line(int length, int x, int y, char epilepsyMode, int speed); // новый параметр

    bool isTimeToMove(std::chrono::steady_clock::time_point now) const; 
    void move(std::chrono::steady_clock::time_point now);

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
private:
    Character createCharacter() const;

    int length;
    int x;
    int y;
    char epilepsyMode;

    CharacterColor lineColor;   

    std::deque<Character> characters;

    int removedCharacterX;     
    bool characterRemoved;

    int moveDelayMs; // время ожидания между шагами
    std::chrono::steady_clock::time_point lastMoveTime; // когда в последний раз
};