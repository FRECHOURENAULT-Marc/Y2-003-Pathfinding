#pragma once

#include <SFML/Graphics.hpp>

struct RenderShape
{
	sf::RectangleShape* shape;
	bool isRender = true;

	RenderShape();
};
