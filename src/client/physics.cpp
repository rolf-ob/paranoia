#include <iostream>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "game_client.h"
#include "constants.h"

void GameClient::update()
{
    glm::vec2 mouse_world = get_mouse_world_position();
    HexCoord coord = world_to_hex(mouse_world, consts::TILE_SIZE);

    if (m_state.map.has_tile(coord)) {
        m_hovered_tile = coord;
    } else {
        m_hovered_tile.reset();
    }
}