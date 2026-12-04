#include "AppManager.h"
#include "Console.h"
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <algorithm>
#include <vector>

ApplicationManager::ApplicationManager(int frequency, int speed, int length, char epilepsyMode)
    : frequency(frequency),
    speed(speed),
    length(length),
    epilepsyMode(epilepsyMode)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void ApplicationManager::run()
{
    Console::clear();

    auto startTime = std::chrono::steady_clock::now();
    
    int lastSecond = -1;
    std::vector<int> spawnTimestamps; // массив с расписанием появления линий
    size_t nextSpawnIndex = 0;

    while (true)
    {
        auto now = std::chrono::steady_clock::now();
        
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count();
        
        int currentSecond = elapsedMs / 1000;          
        int msInCurrentSecond = elapsedMs % 1000;      

        //Генерация таймеров появления (раз в секунду)
        if (currentSecond != lastSecond)
        {
            lastSecond = currentSecond;
            spawnTimestamps.clear();
            nextSpawnIndex = 0;

            for (int i = 0; i < frequency; ++i) 
            {
                spawnTimestamps.push_back(std::rand() % 1000);
            }
            std::sort(spawnTimestamps.begin(), spawnTimestamps.end());
        }

        //Создание линий
        while (nextSpawnIndex < spawnTimestamps.size() && 
               msInCurrentSecond >= spawnTimestamps[nextSpawnIndex])
        {
            if (createLine()) 
            {
                nextSpawnIndex++;
            }
            else 
            {
                break; 
            }
        }

        for (auto it = lines.begin(); it != lines.end(); )
        {
            Line* currentLine = it->get();

            if (currentLine->isTimeToMove(now))
            {
                currentLine->move(now);
                renderNewCharacter(currentLine);
                clearRemovedCharacter(currentLine);
            }

            if (isLineFinished(currentLine))
            {
                it = lines.erase(it); 
            }
            else
            {
                ++it;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1)); 
    }
}

bool ApplicationManager::createLine()
{
    int consoleHeight = Console::getHeight();
    std::vector<int> freeRows;

    // Ищем строки, где нет ни одной линии
    for (int i = 1; i < consoleHeight - 1; ++i) 
    {
        bool occupied = false;
        for (const auto& line : lines) 
        {
            if (line->getY() == i) 
            {
                occupied = true;
                break;
            }
        }
        if (!occupied) freeRows.push_back(i);
    }

    int y;
    if (!freeRows.empty()) 
    {
        // Выбираем случайную свободную строку
        y = freeRows[std::rand() % freeRows.size()];
    } 
    else 
    {
        // Если все строки заняты, ищем строку, где хвост уже отполз от правого края
        std::vector<int> readyRows;
        for (int i = 1; i < consoleHeight - 1; ++i) 
        {
            bool hasSpace = true;
            for (const auto& line : lines) 
            {
                if (line->getY() == i) 
                {
                    int tailX = line->getX() + line->getCharacterCount() - 1;
                    
                    if (tailX > Console::getWidth() - 3) 
                    {
                        hasSpace = false;
                        break;
                    }
                }
            }
            if (hasSpace) readyRows.push_back(i);
        }

        if (readyRows.empty()) 
        {
            return false; // Ни одна строка ещё не готова, подождём следующую миллисекунду
        }
        y = readyRows[std::rand() % readyRows.size()];
    }

    int x = Console::getWidth();
    lines.push_back(std::make_unique<Line>(length, x, y, epilepsyMode, speed));
    return true;
}

void ApplicationManager::renderNewCharacter(Line* line) 
{
    int characterX = line->getNewCharacterX();

    if (characterX >= 0 && characterX < Console::getWidth())
    {
        Console::setCursorPosition(characterX, line->getNewCharacterY());
        Console::writeCharacter(line->getNewCharacter());
    }
}

void ApplicationManager::clearRemovedCharacter(Line* line) 
{
    if (!line->hasRemovedCharacter())
    {
        return;
    }

    drawCell(line->getRemovedCharacterX(), line->getRemovedCharacterY());
}

bool ApplicationManager::isLineFinished(const Line* line) const 
{
    return line->getX() + line->getLength() <= 0;
}

void ApplicationManager::drawCell(int x, int y)
{
    if (x < 0 || x >= Console::getWidth()) return;

    for (const auto& line : lines)
    {
        if (line->getY() == y)
        {
            int lineX = line->getX();
            int count = line->getCharacterCount();
            

            if (x >= lineX && x < lineX + count)
            {
                int index = x - lineX;
                Console::setCursorPosition(x, y);
                Console::writeCharacter(line->getCharacter(index));
                return;
            }
        }
    }

    Console::clearCharacter(x, y);
}