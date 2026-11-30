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