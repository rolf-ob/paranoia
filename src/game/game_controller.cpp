#include <algorithm>
#include <iterator>

#include "game_controller.h"

GameController::GameController(GameState& state) : m_state(state)
{
    
}

void GameController::start_game()
{
    m_state.player_order.clear();

    for (const auto& [id, player] : m_state.players)
        m_state.player_order.push_back(id);

    std::sort(
        m_state.player_order.begin(),
        m_state.player_order.end()
    );

    if (m_state.player_order.empty())
        return;
    
    m_state.current_round = 0;
    m_state.current_player = m_state.player_order.front();

    start_turn();
}

void GameController::start_turn()
{
    auto iter = m_state.players.find(m_state.current_player);

    if (iter == m_state.players.end())
        return;
    
    iter->second.add_coins(1);
}

void GameController::end_turn()
{
    auto iter = std::find(
        m_state.player_order.begin(),
        m_state.player_order.end(),
        m_state.current_player
    );

    if (iter == m_state.player_order.end())
        return;

    auto next = std::next(iter);

    if (next == m_state.player_order.end()) {
        m_state.current_player = m_state.player_order.front();
        ++m_state.current_round;
    } else {
        m_state.current_player = *next;
    }

    start_turn();
}
