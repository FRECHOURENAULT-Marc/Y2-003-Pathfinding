#include "Grid.h"
#include "Scene.h"
#include "Tile.h"
#include "Debug.h"
#include "Agent.h"
#include "AgentManager.h"
#include "Utils.h"
#include "GridManager.h"

#include <iostream>

Tile* Grid::GetTile(GridCoord gridCoord) {

	return m_aTiles[gridCoord.line][gridCoord.col];
}

void Grid::CreateRects(GridConfig* gridInit)
{
	Scene* scene = GameManager::Get()->GetScene();
	std::vector<std::vector<char>>& grid = gridInit->grid;

	for (int i = 0; i < m_aTiles.size(); i++) {
		for (int j = 0; j < m_aTiles[0].size(); j++) {

			Tile* tile = m_aTiles[i][j];

			tile->m_pCube->SetScale({ (float)m_tileSize, (float)m_tileSize, (float)m_tileSize});
			tile->m_pCube->SetPosition(GridCoord::ToWorldCoord(tile->m_coord, m_tileSize));
			tile->SetColor(TILE_COLOR::FLOOR_0);

			char character = grid[i][j];
			switch (character)
			{
				//Agent
			case 'x':
			{
				break;
			}
			//Obstacle
			case '#':
			{
				GridCoord obstacleCoord = tile->m_coord;
				obstacleCoord.height--;
				gce::Vector3f32 tilePos = GridCoord::ToWorldCoord(obstacleCoord, m_tileSize);
				tile->m_pCube->SetPosition(tilePos);
				tile->SetColor(TILE_COLOR::HOLE);
				break;
			}
			//Elevation
			case '1':
			{
				tile->m_coord.height = -1;
				gce::Vector3f32 tilePos = GridCoord::ToWorldCoord(tile->m_coord, m_tileSize);
				tile->m_pCube->SetPosition(tilePos);
				tile->SetColor(TILE_COLOR::FLOOR_1);
				break;
			}
			//Elevation + 1
			case '2':
			{
				tile->m_coord.height = -2;
				gce::Vector3f32 tilePos = GridCoord::ToWorldCoord(tile->m_coord, m_tileSize);
				tile->m_pCube->SetPosition(tilePos);
				tile->SetColor(TILE_COLOR::FLOOR_2);
				break;
			}
			default:
				break;
			}

		}
	}
}

void Grid::InitGrid(AgentManager* pAgentManager, GridConfig* gridInit) {

	Scene* scene = GameManager::Get()->GetScene();

	m_tileSize = gridInit->m_tileSize;
	std::vector<std::vector<char>>& grid = gridInit->grid;

	for (int i = 0; i < grid.size(); i++) {
		std::vector<Tile*>* nVec = new std::vector<Tile*>();
		m_aTiles.push_back(*nVec);

		for (int j = 0; j < grid[0].size(); j++) {

			Tile* nTile = new Tile();
			nTile->m_coord.col = j;
			nTile->m_coord.line = i;
			nTile->m_coord.height = 0;
			nTile->m_size = m_tileSize;

			char character = grid[i][j];

			switch (character)
			{
			//Agent
			case 'x':
			{
				nTile->m_isAgent = true;
				Agent* agent = pAgentManager->CreateAgent(m_tileSize);

				GridCoord agentCoord = nTile->m_coord;
				agentCoord.height--;
				gce::Vector3f32 agentPos = GridCoord::ToWorldCoord(agentCoord, m_tileSize);
				agent->SetPosition(agentPos);
				break;
			}
			//Obstacle
			case '#':
			{
				nTile->m_isHole = true;
				break;
			}
			//Elevation + 1
			case '1':
			{
				break;
			}
			//Elevation + 1
			case '2':
			{
				break;
			}
			default:
				break;
			}

			m_aTiles[i].push_back(nTile);
		}
	}

	CreateRects(gridInit);
}

Tile* Grid::GetTileByWorldPos(gce::Vector3f32 pos)
{
	for (std::vector<Tile*>& vecTile : m_aTiles) {
		for (Tile* tile : vecTile) {
			gce::Vector3f32 tilePos = tile->GetWorldPos();

			if (pos.x > (tilePos.x + m_tileSize / 2) || pos.x < (tilePos.x - m_tileSize / 2))
				continue;
			if (pos.y > (tilePos.y + m_tileSize / 2) || pos.y < (tilePos.y - m_tileSize / 2))
				continue;

			return tile;
		}
	}
	return nullptr;
}

void Grid::TryToSelectTile(gce::Vector3f32& pos)
{
	Tile* tile = GetTileByWorldPos(pos);

	if (tile == nullptr)
		return;

	m_pTileSelected = tile;
}

void Grid::Update(float dt)
{
	for (std::vector<Tile*>& vecTile : m_aTiles) {
		for (Tile* tile : vecTile) {
			tile->isOccuped = false;
		}
	}

	if (m_pTileSelected != nullptr) {
		gce::Vector3f32 pos = m_pTileSelected->GetWorldPos();
		//Debug::DrawCircle(pos.x, pos.y, m_tileSize / 4, gce::Vector3f32(0.0f, 1.0f, 0.0f));
	}
}


