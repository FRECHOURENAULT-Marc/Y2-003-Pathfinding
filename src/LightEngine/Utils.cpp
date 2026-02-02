#include <SFML/System/Vector2.hpp>
#include <cmath>

#include "Utils.h"
#include "Debug.h"
#include "NodeTile.h"
#include "Tile.h"
#include "Grid.h"
#include "RenderShape.h"
#include "SampleScene.h"

namespace Utils 
{
    bool Normalize(sf::Vector2f& vector)
    {
        float magnitude = std::sqrt(vector.x * vector.x + vector.y * vector.y);

		if (magnitude != 0)
		{
			vector.x /= magnitude;
			vector.y /= magnitude;
		
			return true;
		}

		return false;
    }
	float GetDistance(int x1, int y1, int x2, int y2)
	{
		int x = x2 - x1;
		int y = y2 - y1;

		return std::sqrt(x * x + y * y);
	}
	float GetAngleDegree(const sf::Vector2f& v1, const sf::Vector2f& v2)
	{
		float dot = v1.x * v2.x + v1.y * v2.y;
		float det = v1.x * v2.y - v1.y * v2.x;

		return std::atan2(det, dot) * 180 / 3.14159265;
	}

	bool IsInWindow(sf::Vector2f& vector)
	{
		if(vector.x > 1920 || vector.x < 0)
			return false;
		if (vector.y > 1080 || vector.y < 0)
			return false;

		return true;
	}
	bool IsInGrid(Grid* pGrid, GridCoord coord)
	{
		if(coord.col < 0 || coord.col >= pGrid->m_aTiles[0].size())
			return false;

		if (coord.line < 0 || coord.line >= pGrid->m_aTiles.size())
			return false;

		return true;
	}

	bool ComparatorTotalCost(Node<Tile>* n1, Node<Tile>* n2)
	{
		return n1->totalCost < n2->totalCost;
	}

	Node<Tile>* GetNode(std::vector<Node<Tile>*>& aNodes, Tile* pTile)
	{
		for (Node<Tile>* node : aNodes) {

			GridCoord nodeCoord = node->data->m_coord;

			if (nodeCoord.col == pTile->m_coord.col && nodeCoord.line == pTile->m_coord.line)
				return node;
		}

		return nullptr;
	}

	void SetTileColor(Tile* tile, sf::Color toAdd)
	{
		switch (tile->m_elevation)
		{
		case 0: {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_0 + toAdd);
			break;
		}
		case 1: {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_1 + toAdd);
			break;
		}
		case 2: {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_2 + toAdd);
			break;
		}
		case 3: {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_3 + toAdd);
			break;
		}
		default:
			break;
		}
	}
	void SetTileColor(Tile* tile, char symbol)
	{
		switch (symbol)
		{
		//Agent
		case 'x':
			break;
		//Obstacle
		case '#': {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::HOLE);
			break;
		}
		//Elevation + 1
		case '1': {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_1);
			break;
		}
		//Elevation + 2
		case '2': {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_2);
			break;
		}
		//Elevation + 3
		case '3': {
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_3);
			break;
		}
		default:
			break;
		}
	}
	Tile* GetMouseTile()
	{
		sf::Vector2i mousePosI = sf::Mouse::getPosition(*GameManager::Get()->GetWindow());
		sf::Vector2f mousePosF(static_cast<float>(mousePosI.x), static_cast<float>(mousePosI.y));
		Grid* pGrid = static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetGrid();
		Tile* clickedTile = pGrid->GetTileByWorldPos(mousePosF);
		return clickedTile;
	}
}