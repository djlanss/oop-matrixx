#pragma once

#include "Figure.h"
#include "Character.h"
#include <chrono>
#include "ArrayList.h"
#include "LinkedList.h"

class Explosion : public Figure  // наследует
{
public:
    Explosion(int centerX, int centerY, int maxRadius);

    // прошло ли достаточно времени для перехода на следующий этап
    bool update(std::chrono::steady_clock::time_point now); 

    void draw() const override; // переопределяем метод
    void clear() const override;

private:
// описывает один символ взрыва
    struct Particle
    {
        int x;
        int y;
        Character character;
    };

    void createStage(); // формирование новых частиц вокруг центра взрыва 

    int centerX;
    int centerY;
    int maxRadius;
    int currentRadius;
    bool active;

    ArrayList<std::chrono::steady_clock::time_point> stageEndTimes; //динамический массив, который хранит моменты окончания этапов взрыва
    LinkedList<Particle> particles; // связный список для хранения всех частиц текущего этапа взрыва
};
