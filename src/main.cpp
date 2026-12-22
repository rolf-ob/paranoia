#include <iostream>
#include <exception>

#include "client/game_client.h"

int main()
{
    try {
        GameClient game_client;
        game_client.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
}