#pragma once
#include "GCSR.h"
#include <vector>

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

	Grid() = default;

	void CreateRects(GridConfig* gridInit);
	void InitGrid(AgentManager* pAgentManager, GridConfig* gridInit);

	//Get a Tile* of the grid at the line and column index
	Tile* GetTile(int line, int col) { return m_aTiles[line][col]; };
	Tile* GetTile(GridCoord gridCoord);
	//Get a Tile* of the grid by its position in the world
	Tile* GetTileByWorldPos(gce::Vector3f32 pos);

	//Try to select a Tile of the grid at this position
	void TryToSelectTile(gce::Vector3f32& pos);
	void Update(float dt);
};


