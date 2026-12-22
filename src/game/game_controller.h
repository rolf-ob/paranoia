#pragma once

#include "game_state.h"

class GameController
{
public:
    explicit GameController(GameState& state);

    void start_game();
    void start_turn();
    void end_turn();

private:
    GameState& m_state;
};