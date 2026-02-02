#pragma once
#include "Entity.h"
#include "GridCoord.h"
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>

struct RenderShape;

struct Tile
{
	GridCoord m_coord = { 0, 0 };
	float m_size = 0.0f;
	
	bool m_isHole = false;
	void* m_pAgent = nullptr;

	int m_elevation = 0;

	RenderShape* m_pRenderShape = nullptr;

	Tile() {};
	sf::Vector2f GetWorldPos();
};

