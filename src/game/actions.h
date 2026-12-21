#pragma once

#include <optional>

#include "hex_grid.h"

struct MovePlayerAction {
    unsigned int player_id;
    HexCoord destination;
};