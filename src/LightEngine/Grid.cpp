#include "Grid.h"
#include "RenderShape.h"
#include "Scene.h"
#include "Tile.h"
#include "Debug.h"
#include "Agent.h"
#include "AgentManager.h"
#include "Utils.h"
#include "GridManager.h"
#include "SampleScene.h"

#include <SFML/Graphics.hpp>
#include <iostream>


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
			nTile->m_size = m_tileSize;

			char character = grid[i][j];
			switch (character)
			{
			//Agent
			case 'x': {
				Agent* agent = pAgentManager->CreateAgent(m_tileSize / 2);
				sf::Vector2f agentPos = GridCoord::ToWorldCoord(nTile->m_coord, m_tileSize);
				agent->SetPosition(agentPos.x, agentPos.y);
				agent->m_isShowed = false;
				break;
			}
			//Obstacle
			case '#': {
				nTile->m_isHole = true;
				break;
			}
			//Elevation + 1
			case '1': {
				nTile->m_elevation = 1;
				break;
			}
			//Elevation + 2
			case '2': {
				nTile->m_elevation = 2;
				break;
			}
			//Elevation + 3
			case '3': {
				nTile->m_elevation = 3;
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
void Grid::CreateRects(GridConfig* gridInit)
{
	Scene* scene = GameManager::Get()->GetScene();
	std::vector<std::vector<char>>& grid = gridInit->grid;

	for (int i = 0; i < m_aTiles.size(); i++) {
		for (int j = 0; j < m_aTiles[0].size(); j++) {

			Tile* tile = m_aTiles[i][j];

			tile->m_pRenderShape = scene->CreateShape();
			tile->m_pRenderShape->shape->setSize({ (float)m_tileSize, (float)m_tileSize });
			tile->m_pRenderShape->shape->setOrigin({ m_tileSize / 2, m_tileSize / 2 });
			tile->m_pRenderShape->shape->setPosition(GridCoord::ToWorldCoord(tile->m_coord, m_tileSize));
			tile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_0);
			tile->m_pRenderShape->shape->setOutlineThickness(1.0f * GRID_OUTLINE);
			tile->m_pRenderShape->shape->setOutlineColor(sf::Color::White);
			tile->m_pRenderShape->isRender = false;

			char character = grid[i][j];
			Utils::SetTileColor(tile, character);
		}
	}
}

Tile* Grid::GetTile(GridCoord gridCoord) {

	return m_aTiles[gridCoord.line][gridCoord.col];
}
Tile* Grid::GetTileByWorldPos(sf::Vector2f pos)
{
	for (std::vector<Tile*>& vecTile : m_aTiles) {
		for (Tile* tile : vecTile) {

			sf::Vector2f tilePos = tile->GetWorldPos();
			if (pos.x > tilePos.x + m_tileSize / 2 || pos.x < tilePos.x - m_tileSize / 2)
				continue;
			if (pos.y > tilePos.y + m_tileSize / 2 || pos.y < tilePos.y - m_tileSize / 2)
				continue;

			return tile;
		}
	}
	return nullptr;
}

void Grid::ShowRects()
{
	for (std::vector<Tile*>& vecTile : m_aTiles) {
		for (Tile* tile : vecTile)
			tile->m_pRenderShape->isRender = true;
	}
}
void Grid::HideRects()
{
	for (std::vector<Tile*>& vecTile : m_aTiles) {
		for (Tile* tile : vecTile)
			tile->m_pRenderShape->isRender = false;
	}
}
void Grid::ClearPath() {
	for (std::vector<Tile*> aTiles : m_aTiles) {
		for (Tile* tile : aTiles) {
			if (tile->m_isHole)
				continue;
			Utils::SetTileColor(tile);
		}
	}
}

void Grid::TryToSelectTile(sf::Vector2f& pos)
{
	Tile* tile = GetTileByWorldPos(pos);
	if (tile == nullptr)
		return;
	m_pTileSelected = tile;
}

void Grid::Update(float dt)
{
	static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetAgentManager()->UpdateTileOccupied();

	//Debug
	if (TILE_ISOCCUPIED) {
		for (std::vector<Tile*>& vecTile : m_aTiles) {
			for (Tile* tile : vecTile) {
				std::string boolIsOccupied(std::to_string(tile->m_pAgent != nullptr));
				sf::Vector2f tilePos = tile->GetWorldPos();
				tilePos.x -= tile->m_size / 2;
				tilePos.y -= tile->m_size / 2;
				Debug::DrawText(tilePos.x, tilePos.y, boolIsOccupied, sf::Color::White);
			}
		}
	}
	//

	if (m_pTileSelected != nullptr) {
		sf::Vector2f pos = m_pTileSelected->GetWorldPos();
		Debug::DrawCircle(pos.x, pos.y, m_tileSize/4, sf::Color::Blue);
	}

	//Quand la Grid est modifiée
	if (m_isEdited) {
		static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetAgentManager()->RecalculatePaths();
		m_isEdited = false;
	}
}


