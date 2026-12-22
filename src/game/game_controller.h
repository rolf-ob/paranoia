#pragma once

#include "game_state.h"

class GameController
{
public:
    explicit GameController(GameState& state);

    void start_round();

private:
    GameState& m_state;
};