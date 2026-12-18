#include "AppManager.h"
#include "ArrayList.h"
#include "Console.h"
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <algorithm>

ApplicationManager::ApplicationManager(
    int frequency, int speed, int length, char epilepsyMode,
    int explosionProbability, int minExplosionRadius, int maxExplosionRadius)
    : frequency(frequency),
      speed(speed),
      length(length),
      epilepsyMode(epilepsyMode),
      explosionProbability(explosionProbability),
      minExplosionRadius(minExplosionRadius),
      maxExplosionRadius(maxExplosionRadius)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void ApplicationManager::run()
{
    Console::clear();

    auto startTime = std::chrono::steady_clock::now();
    int lastSecond = -1;
    ArrayList<int> spawnTimestamps;
    size_t nextSpawnIndex = 0;

    while (true)
    {
        auto now = std::chrono::steady_clock::now();
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - startTime).count();

        int currentSecond = static_cast<int>(elapsedMs / 1000);
        int msInCurrentSecond = static_cast<int>(elapsedMs % 1000);

        if (currentSecond != lastSecond)
        {
            lastSecond = currentSecond;
            spawnTimestamps.clear();
            nextSpawnIndex = 0;

            for (int i = 0; i < frequency; ++i)
                spawnTimestamps.push_back(std::rand() % 1000);

            std::sort(spawnTimestamps.begin(), spawnTimestamps.end());
        }

        while (nextSpawnIndex < spawnTimestamps.size() &&
               msInCurrentSecond >= spawnTimestamps[nextSpawnIndex])
        {
            if (createLine())
                ++nextSpawnIndex;
            else
                break;
        }

        // Удаляем старые изображения взрывов перед обновлением этапов.
        for (auto& explosion : explosions)
            explosion->clear();

        for (auto it = explosions.begin(); it != explosions.end();)
        {
            if (!(*it)->update(now))
                it = explosions.erase(it);
            else
                ++it;
        }

        // Каждая линия проверяется на вероятность взрыва при каждом её шаге.
        for (auto it = lines.begin(); it != lines.end();)
        {
            Line* currentLine = it->get();

            if (currentLine->isTimeToMove(now))
            {
                currentLine->move(now);
                renderNewCharacter(currentLine);
                clearRemovedCharacter(currentLine);

                if (currentLine->getLength() > 0 &&
                    std::rand() % 1000 < explosionProbability)
                {
                    createExplosionFor(currentLine);
                }
            }

            if (isLineFinished(currentLine))
                it = lines.erase(it);
            else
                ++it;
        }

        // После очистки предыдущих этапов взрывов восстанавливаем линии,
        // затем рисуем взрывы поверх них.
        for (const auto& line : lines)
            line->draw();

        for (const auto& explosion : explosions)
            explosion->draw();

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

bool ApplicationManager::createLine()
{
    int consoleHeight = Console::getHeight();
    ArrayList<int> freeRows;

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

        if (!occupied)
            freeRows.push_back(i);
    }

    int y = 0;

    if (!freeRows.empty())
    {
        y = freeRows[std::rand() % freeRows.size()];
    }
    else
    {
        ArrayList<int> readyRows;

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

            if (hasSpace)
                readyRows.push_back(i);
        }

        if (readyRows.empty())
            return false;

        y = readyRows[std::rand() % readyRows.size()];
    }

    int x = Console::getWidth();
    lines.push_back(std::make_unique<Line>(length, x, y, epilepsyMode, speed));
    return true;
}

void ApplicationManager::createExplosionFor(Line* line)
{
    int centerX = line->getX();
    int centerY = line->getY();
    int radiusRange = maxExplosionRadius - minExplosionRadius + 1;
    int radius = minExplosionRadius + std::rand() % radiusRange;

    explosions.push_back(std::make_unique<Explosion>(centerX, centerY, radius));

    // Взрывается первый символ; линия продолжает двигаться, но становится короче.
    Console::clearCharacter(centerX, centerY);
    line->explodeHead();
}

void ApplicationManager::renderNewCharacter(Line* line)
{
    if (line->getCharacterCount() == 0)
        return;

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
        return;

    drawCell(line->getRemovedCharacterX(), line->getRemovedCharacterY());
}

bool ApplicationManager::isLineFinished(const Line* line) const
{
    return line->getLength() <= 0 ||
           line->getX() + line->getLength() <= 0;
}

void ApplicationManager::drawCell(int x, int y)
{
    if (x < 0 || x >= Console::getWidth())
        return;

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
