#pragma once

#include <optional>

#include "hex_grid.h"

struct SelectTileAction {
    std::optional<HexCoord> coord;
};

struct MovePlayerAction {
    unsigned int player_id;
    HexCoord destination;
};