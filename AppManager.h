#pragma once

#include <memory>
#include <vector>
#include "Line.h"
#include "Explosion.h"

class ApplicationManager
{
public:
    ApplicationManager(int frequency, int speed, int length, char epilepsyMode,
                       int explosionProbability, int minExplosionRadius,
                       int maxExplosionRadius);

    void run();

private:
    bool createLine();
    bool isLineFinished(const Line* line) const;
    void renderNewCharacter(Line* line);
    void clearRemovedCharacter(Line* line);
    void drawCell(int x, int y);
    void createExplosionFor(Line* line);

    int frequency;
    int speed;
    int length;
    char epilepsyMode;

    int explosionProbability;
    int minExplosionRadius;
    int maxExplosionRadius;

    std::vector<std::unique_ptr<Line>> lines;
    std::vector<std::unique_ptr<Explosion>> explosions;
};
