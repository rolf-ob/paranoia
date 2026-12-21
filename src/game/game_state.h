#pragma once

#include <unordered_map>

#include "hex_map.h"
#include "player.h"

struct GameState {
    HexMap map;
    std::unordered_map<unsigned int, Player> players;
};