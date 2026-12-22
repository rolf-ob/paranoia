#pragma once

#include "hex_grid.h"

class Player
{
public:
    Player(unsigned int id, HexCoord position) : m_id(id), m_position(position) {}

    unsigned int get_id() const {return m_id;}
    HexCoord get_position() const {return m_position;}

    unsigned int get_coins() const {return m_coins;}
    unsigned int get_health_limit() const {return m_health_limit;}
    unsigned int get_health_points() const {return m_health_points;}

    void set_position(HexCoord coord) {
        m_position = coord;
    }

    void add_coins(int amount) {
        m_coins += amount;
    }

private:
    unsigned int m_id;
    HexCoord m_position;

    unsigned int m_coins = 0;
    unsigned int m_health_limit  = 3;
    unsigned int m_health_points = 3;
};