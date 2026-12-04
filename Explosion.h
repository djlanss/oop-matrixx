#pragma once

#include "Figure.h"
#include "Character.h"
#include <chrono>
#include <vector>

class Explosion : public Figure
{
public:
    Explosion(int centerX, int centerY, int maxRadius);

    // Возвращает false, когда все этапы взрыва завершены.
    bool update(std::chrono::steady_clock::time_point now);

    void draw() const override;
    void clear() const override;

private:
    struct Particle
    {
        int x;
        int y;
        Character character;
    };

    void createStage();

    int centerX;
    int centerY;
    int maxRadius;
    int currentRadius;
    bool active;

    std::chrono::steady_clock::time_point lastStageTime;
    std::vector<Particle> particles;
};
