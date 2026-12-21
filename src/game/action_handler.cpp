#include "action_handler.h"

bool ActionHandler::handle_move_player_action(GameState& state, const MovePlayerAction& action)
{
    auto iter = state.players.find(action.player_id);

    if (iter == state.players.end())
        return false;

    Player& player = iter->second;

    if (!state.map.has_tile(action.destination))
        return false;

    if (get_distance(player.get_position(), action.destination) > 2)
        return false;

    player.set_position(action.destination);
    return true;
}