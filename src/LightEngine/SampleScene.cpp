#include "SampleScene.h"
#include "RenderShape.h"
#include "Debug.h"
#include "Utils.h"
#include "Tile.h"
#include "Grid.h"
#include "Agent.h"
#include "AgentManager.h"
#include "GridManager.h"

#include <iostream>
#include <windows.h>

void SampleScene::OnInitialize()
{
	m_pGrid = new Grid();
	m_pAgents = new AgentManager(); 
	m_pGridManager = new GridManager();
	m_pGm = GameManager::Get();

	GridConfig* grid2 = new GridConfig();
	grid2->grid = m_pGridManager->LoadGridFromFile("../../../src/LightEngine/grid2.txt");
	grid2->m_tileSize = 40;
	m_pGridManager->LoadGrid(grid2);

	GridConfig* grid3 = new GridConfig();
	grid3->grid = m_pGridManager->LoadGridFromFile("../../../src/LightEngine/grid3.txt");
	grid3->m_tileSize = 20;
	m_pGridManager->LoadGrid(grid3);
	
	m_pGridManager->GoOnGrid(1, this);
}

void SampleScene::OnEvent(const sf::Event& event)
{
	//Switch Grid
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F1) {
		Utils::Print<SampleScene>("Go to Grid 1", this);
		m_pGridManager->GoOnGrid(0, this);
	}
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F2) {
		Utils::Print<SampleScene>("Go to Grid 2", this);
		m_pGridManager->GoOnGrid(1, this);
	}
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::F3) {
		Utils::Print<SampleScene>("Go to Grid 3", this);
		m_pGridManager->GoOnGrid(2, this);
	}

	//Agent
	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Button::Left)
	{
		sf::Vector2f pos(event.mouseButton.x, event.mouseButton.y);
		m_pAgents->TryToSelectAgent(pos);
	}
	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Button::Right)
	{
		sf::Vector2f pos(event.mouseButton.x, event.mouseButton.y);
		m_pGrid->ClearPath();
		m_pAgents->FindPath(Utils::GetMouseTile());
	}
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Y)
	{
		Tile* hoveredTile = Utils::GetMouseTile();
		if (hoveredTile == nullptr)
			return;

		if (hoveredTile->m_pAgent != nullptr) {
			m_pAgents->DeleteAgent(Utils::GetMouseTile());
		}
		else {
			Agent* agent = m_pAgents->CreateAgent(m_pGrid->m_tileSize / 2.0f, sf::Color::Red);
			sf::Vector2f tilePos = hoveredTile->GetWorldPos();
			agent->SetPosition(tilePos.x, tilePos.y);
		}
	}
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::P) {
		Utils::Print<SampleScene>("Patrol mode changed", this);
		m_pAgents->StartPatrol();
	}
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::V) {
		Utils::Print<SampleScene>("View mode changed", this);
		m_pAgents->ChangePreviewMode();
	}
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::W) {
		Tile* hoveredTile = Utils::GetMouseTile();
		m_pAgents->AddWayPoint(hoveredTile);
	}
	
	//Tile
    // Quand on appuie sur E, on transforme la case sous le curseur en trou
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::E)
    {
		Tile* clickedTile = Utils::GetMouseTile();
		if (clickedTile == nullptr)
			return;

        clickedTile->m_isHole = !clickedTile->m_isHole;
		m_pGrid->m_isEdited = true;

		if(clickedTile->m_isHole)
			clickedTile->m_pRenderShape->shape->setFillColor(TILE_COLOR::HOLE);
		else
			Utils::SetTileColor(clickedTile);
    }
	// Quand on appuie sur A, on transforme la case sous le curseur en elevation
	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::A)
	{
		Tile* hoveredTile = Utils::GetMouseTile();
		if (hoveredTile == nullptr)
			return;

		m_pGrid->m_isEdited = true;
		switch (hoveredTile->m_elevation)
		{
		case 0: {
			hoveredTile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_1);
			hoveredTile->m_elevation++;
			break;
		}
		case 1: {
			hoveredTile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_2);
			hoveredTile->m_elevation++;
			break;
		}
		case 2: {
			hoveredTile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_3);
			hoveredTile->m_elevation++;
			break;
		}
		case 3: {
			hoveredTile->m_pRenderShape->shape->setFillColor(TILE_COLOR::FLOOR_0);
			hoveredTile->m_elevation = 0;
			break;
		}
		default:
			break;
		}
	}
}

void SampleScene::OnUpdate()
{
	m_pGrid->Update(GetDeltaTime());
}