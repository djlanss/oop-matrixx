#pragma once

#include <memory>
#include "LinkedList.h"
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

    LinkedList<std::unique_ptr<Line>> lines; // Связный список, каждый узел которого хранит умный указатель на линию
    LinkedList<std::unique_ptr<Explosion>> explosions;
};
