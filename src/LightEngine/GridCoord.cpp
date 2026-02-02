#include "GridCoord.h"

GridCoord::GridCoord(int _col, int _line)
{
	col = _col;
	line = _line;
}

GridCoord GridCoord::ToGridCoord(sf::Vector2i worldPos, int size)
{
	return GridCoord(worldPos.x / size, worldPos.y / size);
}
GridCoord GridCoord::ToGridCoord(sf::Vector2f worldPos, int size)
{
	return GridCoord::ToGridCoord(sf::Vector2i{ (int)worldPos.x, (int)worldPos.y}, size);
}
sf::Vector2f GridCoord::ToWorldCoord(GridCoord gridPos, int size)
{
	return sf::Vector2f(gridPos.col * size + size / 2.0f, gridPos.line * size + size / 2.0f);
}

bool GridCoord::operator==(GridCoord gridPos)
{
	if (col != gridPos.col || line != gridPos.line)
		return false;
	return true;
}
