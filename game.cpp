#include "Game.h"

Game::~Game() {
    if (currentLevel)
    {
        delete currentLevel;
    }
}

Game::Game() : currentLevel(nullptr), currentLevelNum(0){}

Level* Game::startLevel(int levelNumber) {
    if (currentLevel) {
        delete currentLevel;
        currentLevel = nullptr;
    }

    currentLevelNum = levelNumber;
    currentLevel = new Level(currentLevelNum);
    return currentLevel;
}

Level* Game::restartLevel() {
    return startLevel(currentLevelNum);
}
