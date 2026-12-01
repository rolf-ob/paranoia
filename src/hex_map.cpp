#include <iostream>

#include "game.h"
#include "hex_map.h"

HexTile* HexMap::get_tile(HexCoord coord) {
    auto iter = m_tiles.find(coord);

    if (iter == m_tiles.end())
        return nullptr;
    
    return &iter->second;
}

bool HexMap::has_tile(HexCoord coord) const {
    return m_tiles.find(coord) != m_tiles.end();
}

void HexMap::add_tile(HexCoord coord) {
    m_tiles.emplace(coord, HexTile{coord});
}

std::size_t HexMap::get_count() const {
    return m_tiles.size();
}

void HexMap::generate(int radius) {
    m_tiles.clear();

    for (int q = -radius; q <= radius; q++) {
        for (int r = -radius; r <= radius; r++)
        {
            if (std::abs(-q - r) <= radius)
                add_tile(HexCoord{q, r});
        }
    }
}

const std::unordered_map<HexCoord, HexTile, HexCoordHash>& HexMap::get_tiles() const {
    return m_tiles;
}