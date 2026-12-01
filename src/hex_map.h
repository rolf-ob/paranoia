#pragma once

#include <unordered_map>

#include "hex_grid.h"

struct HexTile {
    HexCoord coord;
};

class HexMap {
public:
    HexTile* get_tile(HexCoord coord);
    bool has_tile(HexCoord coord) const;
    void add_tile(HexCoord coord);
    std::size_t get_count() const;
    void generate(int radius);
    const std::unordered_map<HexCoord, HexTile, HexCoordHash>& get_tiles() const;

private:
    std::unordered_map<HexCoord, HexTile, HexCoordHash> m_tiles;
};