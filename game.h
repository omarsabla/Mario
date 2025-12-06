#ifndef GAME_H
#define GAME_H

#include "Level.h"

class Game {
public:
    Game();
    ~Game();
    Level* startLevel(int levelNumber);
    Level* getCurrentLevel() const { return currentLevel; }
    Level* restartLevel();

private:
    Level* currentLevel;
    int currentLevelNum;

};
#endif
