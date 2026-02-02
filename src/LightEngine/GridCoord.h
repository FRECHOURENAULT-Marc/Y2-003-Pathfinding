#pragma once

#include <SFML/System/Vector2.hpp>

struct GridCoord
{
	int col;
	int line;

	GridCoord() = default;
	GridCoord(int _col, int _line);

	static GridCoord ToGridCoord(sf::Vector2i worldPos, int size);
	static GridCoord ToGridCoord(sf::Vector2f worldPos, int size);
	static sf::Vector2f ToWorldCoord(GridCoord gridPos, int size);

	bool operator==(GridCoord gridPos);
};

