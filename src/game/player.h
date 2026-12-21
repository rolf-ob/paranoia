#pragma once

#include "hex_grid.h"

class Player
{
public:
    Player(unsigned int id, HexCoord position) : m_id(id), m_position(position) {}

    unsigned int get_id() const {return m_id;}
    HexCoord get_position() const {return m_position;}

    void set_position(HexCoord coord) {
        m_position = coord;
    }

private:
    unsigned int m_id;
    HexCoord m_position;
};