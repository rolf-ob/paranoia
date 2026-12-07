#include <iostream>

#include "game.h"
#include "hex_grid.h"

template<typename Action>
void handle_action(const Action& action)
{
    return;
}

template<>
void Game::handle_action<SelectTileAction>(const SelectTileAction& action)
{
    if (m_selected_tile == action.coord) {
        m_selected_tile.reset();
    } else {
        m_selected_tile = action.coord;
    }
}

template<>
void Game::handle_action<MovePlayerAction>(const MovePlayerAction& action)
{
    auto iter = m_state.players.find(action.player_id);

    if (iter == m_state.players.end())
        return;

    Player& player = iter->second;

    if (get_distance(player.get_position(), action.destination) <= 2)
        player.set_position(action.destination);
}