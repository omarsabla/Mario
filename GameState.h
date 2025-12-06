#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "player.h"

enum ControlScheme {
    ADW_Controls,
    ArrowKeys_Controls
};

class GameState {
public:
    static int coins;
    static int score;
    static int lives;
    static Player::MarioState marioState;
    static ControlScheme controlScheme;

    static void reset();
};

#endif
