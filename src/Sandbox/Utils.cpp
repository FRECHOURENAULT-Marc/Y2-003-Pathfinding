#include <cmath>
#include "Utils.h"
#include "Debug.h"
#include "NodeTile.h"
#include "Tile.h"
#include "Grid.h"


namespace Utils 
{
    bool Normalize(gce::Vector3f32& vector)
    {
        float magnitude = std::sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);

		if (magnitude != 0)
		{
			vector.x /= magnitude;
			vector.y /= magnitude;
			vector.z /= magnitude;
		
			return true;
		}

		return false;
    }
	float GetDistance(gce::Vector3f32 pos1, gce::Vector3f32 pos2)
	{
		int x = pos2.x - pos1.x;
		int y = pos2.y - pos1.y;
		int z = pos2.z - pos1.z;

		return std::sqrt(x * x + y * y + z * z);
	}
	/*float GetAngleDegree(const sf::Vector2f& v1, const sf::Vector2f& v2)
	{
		float dot = v1.x * v2.x + v1.y * v2.y;
		float det = v1.x * v2.y - v1.y * v2.x;

		return std::atan2(det, dot) * 180 / 3.14159265;
	}*/

	bool IsInWindow(gce::Vector2f32& vector)
	{
		if(vector.x > 1920 || vector.x < 0)
			return false;
		if (vector.y > 1080 || vector.y < 0)
			return false;

		return true;
	}
	bool IsInGrid(Grid* pGrid, GridCoord coord)
	{
		if(coord.col < 0 /* || coord.col >= pGrid->m_aTiles[0].size()*/)
			return false;

		if (coord.line < 0 /* || coord.line >= pGrid->m_aTiles.size()*/)
			return false;

		if (coord.height < 0)
			return false;

		return true;
	}

	bool ComparatorTotalCost(Node<Tile>* n1, Node<Tile>* n2)
	{
		return n1->totalCost < n2->totalCost;
	}

	Node<Tile>* GetNode(std::vector<Node<Tile>*>& aNodes, Tile* pTile)
	{
		for (int i = 0; i < aNodes.size(); i++) {

			Node<Tile>* node = aNodes.at(i);

			if (node->data == pTile)
				return node;
		}

		return nullptr;
	}
	void BuildNodeGraph(Grid* pGrid, std::vector<Node<Tile>*>& aNodes)
	{
		std::vector<std::vector<Tile*>>& aTiles = pGrid->m_aTiles;
		float tileSize = pGrid->m_tileSize;

		for (std::vector<Tile*> vecTile : aTiles) {
			for (Tile* tile : vecTile) {

				bool isVisited = false;
				bool isWalkable = tile->m_isHole == false;
				Node<Tile>* pNode = new Node<Tile>(isVisited, isWalkable);
				pNode->data = tile;

				aNodes.push_back(pNode);
			}
		}

		for (int i = 0; i < aNodes.size(); i++) 
		{
			Node<Tile>* pNode = aNodes.at(i);

			gce::Vector3f32 allDir[4]{
				{1,  0,  0},
				{-1, 0,  0},
				{0,  1,  0},
				{0, -1,  0}
			};

			Tile* pTile = pNode->data;
			int TileSize = pTile->m_size;

			GridCoord tileGridCoord = pTile->m_coord;

			if (tileGridCoord.col == 5 && tileGridCoord.line == 0) {
				int a = 5;
			}

			for (int j = 0; j < 4; j++) 
			{
				GridCoord nextTileGridCoord( tileGridCoord.col + allDir[j].x , tileGridCoord.line + allDir[j].y, 0);
				if (IsInGrid(pGrid, nextTileGridCoord) == false) {
					continue;
				}

				Tile* pNextTile = aTiles[nextTileGridCoord.line][nextTileGridCoord.col];
				Node<Tile>* pNextNode = GetNode(aNodes, pNextTile);
				if (pNextNode->isWalkable == false) {
					continue;
				}

				pNode->neighbors.push_back(pNextNode);
				return;
			}
		}
	}
}