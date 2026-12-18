#include "Explosion.h"
#include "Console.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
    CharacterColor randomColor()
    {
        return static_cast<CharacterColor>(std::rand() % 13);
    }

    char randomSymbol()
    {
        static const char symbols[] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()[]{}<>?/\\";
        return symbols[std::rand() % (sizeof(symbols) - 1)];
    }
}

Explosion::Explosion(int centerX, int centerY, int maxRadius)
    : centerX(centerX),
      centerY(centerY),
      maxRadius(maxRadius),
      currentRadius(1),
      active(true)
{
    stageEndTimes.push_back(std::chrono::steady_clock::now() + std::chrono::milliseconds(500));
    createStage(); // при взрыве сразу первый этап
}

bool Explosion::update(std::chrono::steady_clock::time_point now)
{
    if (!active)
        return false;

    // Один новый этап каждые 500 мс: скорость расхождения 2 символа/сек.
    if (now < stageEndTimes[currentRadius - 1])
        return true;

    if (currentRadius >= maxRadius)
    {
        active = false;
        particles.clear();
        return false;
    }

    ++currentRadius;
    stageEndTimes.push_back(now + std::chrono::milliseconds(500));
    createStage();
    return true;
}

void Explosion::createStage()
{
    particles.clear();

    // рассматриваем каждую точку относительно центра
    for (int dy = -currentRadius; dy <= currentRadius; ++dy)
    {
        for (int dx = -currentRadius; dx <= currentRadius; ++dx)
        {
            double distance = std::sqrt(
                static_cast<double>(dx * dx + dy * dy));

            if (std::abs(distance - currentRadius) <= 0.55) // проверяем находится ли точка на окружности 
            {
                // каждая частица получает свои координаты 
                particles.push_back({
                    centerX + dx,
                    centerY + dy,
                    Character(randomSymbol(), randomColor())
                });
            }
        }
    }

    // Для радиуса 1 гарантируем четыре основные стороны.
    if (currentRadius == 1 && particles.size() < 4)
    {
        particles.push_back({ centerX - 1, centerY,
                              Character(randomSymbol(), randomColor()) });
        particles.push_back({ centerX + 1, centerY,
                              Character(randomSymbol(), randomColor()) });
        particles.push_back({ centerX, centerY - 1,
                              Character(randomSymbol(), randomColor()) });
        particles.push_back({ centerX, centerY + 1,
                              Character(randomSymbol(), randomColor()) });
    }
}

// отрисовка
void Explosion::draw() const
{
    for (const Particle& particle : particles)
    {
        // находится ли на экране
        if (particle.x >= 0 && particle.x < Console::getWidth() &&
            particle.y >= 0 && particle.y < Console::getHeight())
        {
            Console::setCursorPosition(particle.x, particle.y);
            Console::writeCharacter(particle.character);
        }
    }
}

void Explosion::clear() const
{
    for (const Particle& particle : particles)
    {
        if (particle.x >= 0 && particle.x < Console::getWidth() &&
            particle.y >= 0 && particle.y < Console::getHeight())
            Console::clearCharacter(particle.x, particle.y);
    }
}
