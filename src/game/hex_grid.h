#pragma once

#include <cmath>
#include <functional>

#include "glm/glm.hpp"

struct HexCoord {
    int q;
    int r;
};

struct TileVertex {
    glm::vec2 position;
    glm::vec2 texCoord;
    float texture_id;
};

struct HexCoordHash {
    std::size_t operator()(const HexCoord& coord) const
    {
        std::size_t hash1 = std::hash<int>{}(coord.q);
        std::size_t hash2 = std::hash<int>{}(coord.r);

        return hash1 ^ (hash2 << 1);
    }
};

enum class HexDirection {
    West,
    SouthWest,
    SouthEast,
    East,
    NorthEast,
    NorthWest
};

inline HexCoord get_neighbor(HexCoord hex, HexDirection direction)
{
    switch (direction) {
        case HexDirection::East:
            return {hex.q + 1, hex.r};

        case HexDirection::West:
            return {hex.q - 1, hex.r};

        case HexDirection::NorthEast:
            return {hex.q + 1, hex.r - 1};

        case HexDirection::NorthWest:
            return {hex.q, hex.r - 1};

        case HexDirection::SouthEast:
            return {hex.q, hex.r + 1};

        case HexDirection::SouthWest:
            return {hex.q - 1, hex.r + 1};
    }
    return hex;
}

inline int get_distance(HexCoord a, HexCoord b)
{
    int aq = a.q;
    int ar = a.r;
    int as = -aq - ar;

    int bq = b.q;
    int br = b.r;
    int bs = -bq - br;

    return (
        std::abs(aq - bq) +
        std::abs(ar - br) +
        std::abs(as - bs)
    ) / 2;
}

inline bool operator==(const HexCoord& a, const HexCoord& b) {
    return a.q == b.q && a.r == b.r;
}

inline bool operator!=(const HexCoord& a, const HexCoord& b) {
    return !(a.q == b.q && a.r == b.r);
}

inline glm::vec2 hex_to_world(HexCoord coord, float size)
{
    glm::vec2 world;

    world.x = std::sqrt(3.0f) * size * (coord.q + coord.r / 2.0f);
    world.y = (3.0f / 2.0f) * size * coord.r;

    return world;
}

inline HexCoord world_to_hex(glm::vec2 world, float size)
{ //!
    float q = (sqrt(3.0f) / 3.0f * world.x - 1.0f / 3.0f * world.y) / size;
    float r = (2.0f / 3.0f * world.y) / size;
    float s = -q - r;

    int rounded_q = static_cast<int>(std::round(q));
    int rounded_r = static_cast<int>(std::round(r));
    int rounded_s = static_cast<int>(std::round(s));

    float q_diff = std::abs(rounded_q - q);
    float r_diff = std::abs(rounded_r - r);
    float s_diff = std::abs(rounded_s - s);

    if (q_diff > r_diff && q_diff > s_diff) {
        rounded_q = -rounded_r - rounded_s;
    }
    else if (r_diff > s_diff) {
        rounded_r = -rounded_q - rounded_s;
    }

    return {rounded_q, rounded_r};
}

inline std::array<glm::vec2, 4> get_hex_quad(glm::vec2 center, glm::vec2 size)
{
    float half_width  = sqrt(3.0f) * size.x / 2.0f;
    float half_height = size.y;

    return {
        glm::vec2(center.x - half_width, center.y - half_height),
        glm::vec2(center.x + half_width, center.y - half_height),
        glm::vec2(center.x + half_width, center.y + half_height),
        glm::vec2(center.x - half_width, center.y + half_height)
    };
}

inline std::array<TileVertex, 4> get_hex_quad_vertices(glm::vec2 center, glm::vec2 size, float texture_id)
{
    auto hex_quad = get_hex_quad(center, size);

    return {
        TileVertex{hex_quad[0], glm::vec2(0.0f, 0.0f), texture_id},
        TileVertex{hex_quad[1], glm::vec2(1.0f, 0.0f), texture_id},
        TileVertex{hex_quad[2], glm::vec2(1.0f, 1.0f), texture_id},
        TileVertex{hex_quad[3], glm::vec2(0.0f, 1.0f), texture_id}
    };
}