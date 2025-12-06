#include "GameState.h"
#include "player.h"

int GameState::coins = 0;
int GameState::score = 0;
int GameState::lives = 3;
Player::MarioState GameState::marioState = Player::Small;
ControlScheme GameState::controlScheme = ADW_Controls;

void GameState::reset() {
    coins = 0;
    score = 0;
    lives = 3;
    marioState = Player::Small;
}
