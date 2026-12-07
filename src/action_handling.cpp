#include "game.h"

void Game::handle_action(const SelectTileAction& action) {
    if (m_selected_tile == action.coord) {
        m_selected_tile.reset();
    } else {
        m_selected_tile = action.coord;
    }
}