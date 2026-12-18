#include "Console.h"
#include <windows.h>
#include <iostream>

void Console::setCursorPosition(int x, int y)
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD position;
    position.X = static_cast<SHORT>(x);
    position.Y = static_cast<SHORT>(y);

    SetConsoleCursorPosition(consoleHandle, position);
}

void Console::setColor(CharacterColor color)
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    WORD attributes = FOREGROUND_GREEN;

    switch (color)
    {
    case CharacterColor::Green:
        attributes = FOREGROUND_GREEN;
        break;
    case CharacterColor::Red:
        attributes = FOREGROUND_RED;
        break;
    case CharacterColor::Blue:
        attributes = FOREGROUND_BLUE;
        break;
    case CharacterColor::Cyan:
        attributes = FOREGROUND_GREEN | FOREGROUND_BLUE;
        break;
    case CharacterColor::Yellow:
        attributes = FOREGROUND_RED | FOREGROUND_GREEN;
        break;
    case CharacterColor::Magenta:
        attributes = FOREGROUND_RED | FOREGROUND_BLUE;
        break;
    case CharacterColor::White:
        attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
        break;
    case CharacterColor::Black:
        attributes = 0;
        break;
    case CharacterColor::Purple:
        attributes = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        break;
    case CharacterColor::Orange:
        attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        break;
    case CharacterColor::Brown:
        attributes = FOREGROUND_RED | FOREGROUND_GREEN;
        break;
    case CharacterColor::Grey:
        attributes = FOREGROUND_INTENSITY;
        break;
    case CharacterColor::Pink:
        attributes = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        break;
    }

    SetConsoleTextAttribute(consoleHandle, attributes);
}

void Console::writeCharacter(const Character& character)
{
    setColor(character.getColor());
    std::cout << character.getSymbol();
    std::cout.flush();
}

void Console::clearCharacter(int x, int y)
{
    setCursorPosition(x, y);
    std::cout << ' ';
    std::cout.flush();
}

int Console::getWidth()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo{};

    if (!GetConsoleScreenBufferInfo(consoleHandle, &consoleInfo))
        return 80;

    return consoleInfo.srWindow.Right - consoleInfo.srWindow.Left + 1;
}

int Console::getHeight()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo{};

    if (!GetConsoleScreenBufferInfo(consoleHandle, &consoleInfo))
        return 25;

    return consoleInfo.srWindow.Bottom - consoleInfo.srWindow.Top + 1;
}

void Console::clear()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo{};

    if (!GetConsoleScreenBufferInfo(consoleHandle, &consoleInfo))
        return;

    DWORD cellCount = consoleInfo.dwSize.X * consoleInfo.dwSize.Y;
    DWORD written = 0;
    COORD homeCoords = { 0, 0 };

    FillConsoleOutputCharacter(consoleHandle, ' ', cellCount, homeCoords, &written);
    FillConsoleOutputAttribute(consoleHandle, 7, cellCount, homeCoords, &written);
    SetConsoleCursorPosition(consoleHandle, homeCoords);
}
