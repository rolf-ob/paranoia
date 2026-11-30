#pragma once

namespace consts {
    constexpr float WIDTH  = 1440.0f;
    constexpr float HEIGHT = 720.0f;
    constexpr const char* TITLE = "Paranoia";

    constexpr float MIN_ZOOM = 0.5f;
    constexpr float MAX_ZOOM = 5.0f;
    constexpr float CAMERA_SPEED = 20.0f;

    constexpr float TILE_QUAD = 100.0f;
    constexpr float HEX_WIDTH = TILE_QUAD * 764.0f / 1254.0f;
    constexpr float HEX_ROW   = TILE_QUAD * 699.0f / 1254.0f;
}