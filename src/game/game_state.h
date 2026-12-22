#pragma once

#include <unordered_map>

#include "hex_map.h"
#include "player.h"

enum class GameMode
{
    TurnBased,
    RealTime
};

struct GameConfig
{
    GameMode mode = GameMode::TurnBased;
    unsigned int starting_coins;
    unsigned int coins_per_round;
    unsigned int round_interval;
    unsigned int turn_time_limit;
};

struct GameState
{
    std::unordered_map<unsigned int, Player> players;
    std::vector<unsigned int> player_order;
    HexMap map;
    GameConfig config;

    unsigned int current_round = 0;
    unsigned int current_player = 0;
};