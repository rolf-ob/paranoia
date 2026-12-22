#include <iostream>

#include "game/game_controller.h"

void test_player_initial_coins()
{
    GameState state;
    GameController controller(state);

    state.players.emplace(0, Player(0, HexCoord{0, 0}));

    auto iter = state.players.find(0);
    assert(iter != state.players.end());
    Player& player = iter->second;

    assert(player.get_coins() == 0);
}

void test_round_income()
{
    GameState state;
    GameController controller(state);

    state.players.emplace(0, Player(0, HexCoord{0, 0}));

    auto iter = state.players.find(0);
    assert(iter != state.players.end());
    Player& player = iter->second;
    
    controller.start_round();
    assert(player.get_coins() == 1);
}

int main()
{
    test_player_initial_coins();
    test_round_income();

    std::cout << "All tests passed!\n";
}