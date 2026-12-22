#include <iostream>

#include "game_controller.h"

GameController::GameController(GameState& state) : m_state(state)
{
    
}

void GameController::start_round()
{
    for (auto& [id, player] : m_state.players) {
        player.add_coins(1);
    }
}