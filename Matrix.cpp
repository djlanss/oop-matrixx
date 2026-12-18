#include <iostream>
#include <sstream>
#include <string>
#include "AppManager.h"

namespace
{
    bool parseInt(const std::string& value, int& result) // принимает строку и результат
    {
        std::stringstream stream(value);
        std::string extra;

        return (stream >> result) && !(stream >> extra);
    }

    int readInt(const std::string& prompt, int minValue, int maxValue,
                const std::string& errorMessage) // проверяет попало ли число в заданный диапазон
    {
        std::string input;
        int value = 0;

        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, input);

            if (parseInt(input, value) &&
                value >= minValue && value <= maxValue)
                return value;

            std::cout << errorMessage << '\n';
        }
    }

    bool isModeValid(const std::string& mode)
    {
        return mode.length() == 1 &&
            (mode[0] == 'Y' || mode[0] == 'y' ||
             mode[0] == 'N' || mode[0] == 'n');
    }
}

int main(int argc, char* argv[])
{
    int frequency = 0;
    int speed = 0;
    int length = 0;
    char epilepsyMode = 'N';
    int explosionProbability = 0;
    int minExplosionRadius = 0;
    int maxExplosionRadius = 0;

    if (argc == 2 &&
        (std::string(argv[1]) == "--help" || std::string(argv[1]) == "/?"))
    {
        std::cout << "Usage: Matrix.exe [frequency] [speed] [length] "
                     "[epilepsy mode] [explosion probability] "
                     "[min explosion radius] [max explosion radius]\n";
        std::cout << "Frequency: 1-30 lines per second\n";
        std::cout << "Speed: 1-30 characters per second\n";
        std::cout << "Line length: 1-30 characters\n";
        std::cout << "Epilepsy mode: Y/N\n";
        std::cout << "Explosion probability: 1-1000 (1000 = 100%)\n";
        std::cout << "Minimum explosion radius: 1-10\n";
        std::cout << "Maximum explosion radius: min radius-10\n";
        return 0;
    }

    if (argc == 8)
    {
        std::string mode = argv[4];

        if (!parseInt(argv[1], frequency) || frequency < 1 || frequency > 30)
        {
            std::cout << "Invalid frequency. Use a value from 1 to 30.\n";
            return 1;
        }

        if (!parseInt(argv[2], speed) || speed < 1 || speed > 30)
        {
            std::cout << "Invalid speed. Use a value from 1 to 30.\n";
            return 1;
        }

        if (!parseInt(argv[3], length) || length < 1 || length > 30)
        {
            std::cout << "Invalid length. Use a value from 1 to 30.\n";
            return 1;
        }

        if (!isModeValid(mode))
        {
            std::cout << "Invalid epilepsy mode. Use Y or N.\n";
            return 1;
        }
        epilepsyMode = mode[0];

        if (!parseInt(argv[5], explosionProbability) ||
            explosionProbability < 1 || explosionProbability > 1000)
        {
            std::cout << "Invalid explosion probability. Use 1-1000.\n";
            return 1;
        }

        if (!parseInt(argv[6], minExplosionRadius) ||
            minExplosionRadius < 1 || minExplosionRadius > 10)
        {
            std::cout << "Invalid minimum explosion radius. Use 1-10.\n";
            return 1;
        }

        if (!parseInt(argv[7], maxExplosionRadius) ||
            maxExplosionRadius < minExplosionRadius ||
            maxExplosionRadius > 10)
        {
            std::cout << "Invalid maximum explosion radius. It must be "
                         "at least the minimum radius and no more than 10.\n";
            return 1;
        }
    }
    else if (argc == 1)
    {
        frequency = readInt("Enter frequency (1-30): ", 1, 30,
                            "Invalid frequency.");
        speed = readInt("Enter speed (1-30): ", 1, 30,
                        "Invalid speed.");
        length = readInt("Enter line length (1-30): ", 1, 30,
                         "Invalid length.");

        std::string input;
        while (true)
        {
            std::cout << "Epilepsy mode (Y/N): ";
            std::getline(std::cin, input);

            if (isModeValid(input))
            {
                epilepsyMode = input[0];
                break;
            }
            std::cout << "Invalid mode. Use Y or N.\n";
        }

        explosionProbability = readInt(
            "Enter explosion probability (1-1000): ", 1, 1000,
            "Invalid probability.");
        minExplosionRadius = readInt(
            "Enter minimum explosion radius (1-10): ", 1, 10,
            "Invalid minimum radius.");
        maxExplosionRadius = readInt(
            "Enter maximum explosion radius (" +
            std::to_string(minExplosionRadius) + "-10): ",
            minExplosionRadius, 10, "Invalid maximum radius.");
    }
    else
    {
        std::cout << "Invalid number of parameters.\n";
        std::cout << "Use Matrix.exe --help for usage information.\n";
        return 1;
    }

    ApplicationManager applicationManager(
        frequency, speed, length, epilepsyMode,
        explosionProbability, minExplosionRadius, maxExplosionRadius);

    applicationManager.run();
    return 0;
}
