#pragma once

#include "game_state.h"
#include "actions.h"
#include "hex_grid.h"

class ActionHandler
{
public:
    bool handle_move_player_action(GameState& state, const MovePlayerAction& action);
};