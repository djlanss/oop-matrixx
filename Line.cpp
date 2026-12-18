#include "Line.h"
#include "Console.h"
#include <cstdlib>

Line::Line(int length, int x, int y, char epilepsyMode, int speed)
    : length(length),
      x(x),
      y(y),
      epilepsyMode(epilepsyMode),
      lineColor(CharacterColor::Green),
      removedCharacterX(0),
      characterRemoved(false)
{
    moveDelayMs = 1000 / speed;
    lastMoveTime = std::chrono::steady_clock::now();

    if (epilepsyMode == 'Y' || epilepsyMode == 'y')
        lineColor = static_cast<CharacterColor>(std::rand() % 7);
}

bool Line::isTimeToMove(std::chrono::steady_clock::time_point now) const
{
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - lastMoveTime).count();

    return elapsed >= moveDelayMs;
}

void Line::move(std::chrono::steady_clock::time_point now)
{
    lastMoveTime = now;
    --x;
    characterRemoved = false;

    characters.insert(0, createCharacter()); //вставляем на 1 позицию через insert

    if (static_cast<int>(characters.size()) > length)
    {
        removedCharacterX = x + length;
        characters.erase(characters.size() - 1); //стираем
        characterRemoved = true;
    }
}

bool Line::explodeHead()
{
    if (length <= 0)
        return false;

    --length;

    if (!characters.empty())
    {
        characters.erase(0);
        ++x;
    }

    return true;
}

int Line::getLength() const { return length; }
int Line::getX() const { return x; }
int Line::getY() const { return y; }

const Character& Line::getNewCharacter() const
{
    return characters[0];
}

int Line::getNewCharacterX() const { return x; }
int Line::getNewCharacterY() const { return y; }

bool Line::hasRemovedCharacter() const { return characterRemoved; }
int Line::getRemovedCharacterX() const { return removedCharacterX; }
int Line::getRemovedCharacterY() const { return y; }
int Line::getCharacterCount() const
{
    return static_cast<int>(characters.size());
}

const Character& Line::getCharacter(int index) const
{
    return characters[static_cast<size_t>(index)];
}

void Line::draw() const
{
    int drawX = x;
    for (const Character& character : characters)
    {
        if (drawX >= 0 && drawX < Console::getWidth() &&
            y >= 0 && y < Console::getHeight())
        {
            Console::setCursorPosition(drawX, y);
            Console::writeCharacter(character);
        }
        ++drawX;
    }
}

void Line::clear() const
{
    for (size_t i = 0; i < characters.size(); ++i)
    {
        int clearX = x + static_cast<int>(i);
        if (clearX >= 0 && clearX < Console::getWidth() &&
            y >= 0 && y < Console::getHeight())
            Console::clearCharacter(clearX, y);
    }
}

Character Line::createCharacter() const
{
    char symbol = static_cast<char>('A' + std::rand() % 26);
    return Character(symbol, lineColor);
}
