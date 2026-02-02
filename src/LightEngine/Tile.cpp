#include <iostream>

#include "Tile.h"
#include "Utils.h"

sf::Vector2f Tile::GetWorldPos()
{
	return GridCoord::ToWorldCoord(m_coord, m_size);
}
