#pragma once

#include <optional>

#include "hex_grid.h"

struct SelectTileAction {
    std::optional<HexCoord> coord;
};

struct MovePlayerAction {
    HexCoord prev_coord;
    HexCoord new_coord;
};