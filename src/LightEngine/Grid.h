#pragma once

#include <vector>
#include <SFML/System/Vector2.hpp>

namespace sf {
	class RenderWindow;
}
struct GridCoord;
struct Tile;
struct GridConfig;
class Agent;
class AgentManager;

struct Grid
{
	float m_gridRatio = 1.0f;
	float m_tileSize = 0.0f;
	std::vector<std::vector<Tile*>> m_aTiles;
	Tile* m_pTileSelected = nullptr;

	bool m_waitEdited = true;
	bool m_isEdited = false;

	Grid() = default;

	void InitGrid(AgentManager* pAgentManager, GridConfig* gridInit);
	void CreateRects(GridConfig* gridInit);

	Tile* GetTile(int line, int col) { return m_aTiles[line][col]; };
	Tile* GetTile(GridCoord gridCoord);
	Tile* GetTileByWorldPos(sf::Vector2f pos);

	void ShowRects();
	void HideRects();
	void ClearPath();

	void TryToSelectTile(sf::Vector2f& pos);

	void Update(float dt);
};


