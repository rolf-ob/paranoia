#pragma once

#include <cmath>
#include <functional>

struct HexCoord {
    int q;
    int r;
};

struct HexCoordHash {
    std::size_t operator()(const HexCoord& coord) const {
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

inline HexCoord get_neighbor(HexCoord hex, HexDirection direction) {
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

inline int get_distance(HexCoord a, HexCoord b) {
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