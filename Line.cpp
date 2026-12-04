#include "Line.h"
#include <cstdlib>

Line::Line(int length, int x, int y, char epilepsyMode, int speed)
    : length(length),
    x(x),
    y(y),
    epilepsyMode(epilepsyMode),
    removedCharacterX(0),          
    characterRemoved(false)
{
    moveDelayMs = 1000 / speed; // вычисляем на сколько линия должна задержаться
    
    lastMoveTime = std::chrono::steady_clock::now(); // время рождения линии

    if (epilepsyMode == 'Y' || epilepsyMode == 'y')
    {
        lineColor = static_cast<CharacterColor>(std::rand() % 7);
    }
    else
    {
        lineColor = CharacterColor::Green;
    }
}

// добавила проверку 
bool Line::isTimeToMove(std::chrono::steady_clock::time_point now) const
{
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastMoveTime).count();
    return elapsed >= moveDelayMs;
}


void Line::move(std::chrono::steady_clock::time_point now) //добавила парметр 
{
    lastMoveTime = now; // сброс таймера
    
    --x;                                   
    characterRemoved = false;

    characters.push_front(createCharacter());

    if (static_cast<int>(characters.size()) > length)
    {
        removedCharacterX = x + length;     
        characters.pop_back();
        characterRemoved = true;
    }
}

int Line::getLength() const
{
    return length;
}

int Line::getX() const
{
    return x;
}

int Line::getY() const
{
    return y;
}

const Character& Line::getNewCharacter() const
{
    return characters.front();
}


int Line::getNewCharacterX() const
{
    return x;
}

int Line::getNewCharacterY() const
{
    return y;
}

bool Line::hasRemovedCharacter() const
{
    return characterRemoved;
}

int Line::getRemovedCharacterX() const
{
    return removedCharacterX;
}

int Line::getRemovedCharacterY() const
{
    return y;
}

int Line::getCharacterCount() const
{
    return static_cast<int>(characters.size());
}

const Character& Line::getCharacter(int index) const
{
    return characters[index];
}

Character Line::createCharacter() const
{
    char symbol = static_cast<char>('A' + std::rand() % 26);
    return Character(symbol, lineColor);    
}

