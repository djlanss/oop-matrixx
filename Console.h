#pragma once

#include "Character.h"

class Console
{
public:
    static void setCursorPosition(int x, int y);
    static void setColor(CharacterColor color);
    static void writeCharacter(const Character& character);
    static void clearCharacter(int x, int y);

    static void clear();
    static int getWidth();
    static int getHeight();
};
