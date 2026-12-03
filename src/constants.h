#pragma once

namespace consts {
    constexpr float WIDTH  = 1440.0f;
    constexpr float HEIGHT = 720.0f;
    constexpr const char* TITLE = "Paranoia";

    constexpr unsigned int MAX_BATCH_TILES = 1000;
    constexpr unsigned int MAX_TEXTURE_SLOTS = 16;

    constexpr unsigned int FLOATS_PER_VERTEX = 5;
    constexpr unsigned int VERTICES_PER_TILE = 4;
    constexpr unsigned int INDICES_PER_TILE = 6;

    constexpr unsigned int VERTEX_BUFFER_CAPACITY =
        MAX_BATCH_TILES * VERTICES_PER_TILE *
        FLOATS_PER_VERTEX * sizeof(float);

    constexpr unsigned int INDEX_BUFFER_CAPACITY =
        MAX_BATCH_TILES * INDICES_PER_TILE;

    constexpr float MIN_ZOOM = 0.2f;
    constexpr float MAX_ZOOM = 5.0f;
    constexpr float CAMERA_SPEED = 2000.0f;

    constexpr float TILE_SIZE = 40.0f;
}