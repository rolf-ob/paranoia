#include <iostream>

#include "game.h"

template<typename Action>
void handle_action(const Action& action) {
    std::cout << "nothing";
}

template<>
void Game::handle_action<SelectTileAction>(const SelectTileAction& action) {
    if (m_selected_tile == action.coord) {
        m_selected_tile.reset();
    } else {
        m_selected_tile = action.coord;
    }
}

template<>
void Game::handle_action<MovePlayerAction>(const MovePlayerAction& action) {
    return;
}