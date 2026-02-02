#include "SampleScene.h"
#include "Debug.h"
#include "Utils.h"
#include "Tile.h"
#include "Grid.h"
#include "Agent.h"
#include "AgentManager.h"
#include "GridManager.h"

#include <iostream>
#include <windows.h>

Grid* SampleScene::GetGrid()
{
	return m_pGrid;
}

void SampleScene::OnInitialize()
{
	m_pGrid = new Grid();
	m_pAgents = new AgentManager(); 
	m_pGridManager = new GridManager();
	m_pGm = GameManager::Get();

	GridConfig* grid2 = new GridConfig();
	grid2->grid = {	
		{ 'x', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '1', '1', '0', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '1', '2', '1', '0', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '1', '2', '1', '0', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '#', '0', '1', '0', '1', '2', '1', 'x', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '1', '1', '1', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '1', '1', '0', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' }
	};
	m_pGridManager->LoadGrid(grid2);
}

void SampleScene::OnEvent()
{
	//TO DO IN DIFFERENT SCENES
	if (GetKey(sr::Keyboard::F1)) {
		std::cout << "Passage sur la Grid 1" << std::endl;
		//m_pGridManager->GoOnGrid(0, this);
	}
	if (GetKey(sr::Keyboard::F2)) {
		std::cout << "Passage sur la Grid 2" << std::endl;
		//m_pGridManager->GoOnGrid(1, this);
	}
	if (GetKey(sr::Keyboard::F3)) {
		std::cout << "Passage sur la Grid 3" << std::endl;
		//m_pGridManager->GoOnGrid(2, this);
	}

	//MOUSE !!!!!!
	//Agent
	//if (event.mouseButton.button == sf::Mouse::Button::Left)
	//{
	//	sf::Vector2f pos(event.mouseButton.x, event.mouseButton.y);
	//	m_pAgents->TryToSelectAgent(pos);
	//}

	//if (event.mouseButton.button == sf::Mouse::Button::Right)
	//{
	//	sf::Vector2f pos(event.mouseButton.x, event.mouseButton.y);
	//	m_pGrid->TryToSelectTile(pos);
	//	m_pAgents->FindPath(m_pGrid->m_pTileSelected);
	//}

	if (GetKey(sr::Keyboard::Y))
	{
		//MOUSE !!!!!!
		//sf::Vector2i mousePosI = sf::Mouse::getPosition(*GameManager::Get()->GetWindow());
		//sf::Vector2f mousePosF((float)mousePosI.x, (float)mousePosI.y);

		//Tile* clickedTile = m_pGrid->GetTileByWorldPos(mousePosF);
		//if (clickedTile == nullptr)
		//	return;

		//Agent* agent = m_pAgents->CreateAgent(m_pGrid->m_tileSize/2.0f, sf::Color::Red);

		//gce::Vector3f32 tilePos = clickedTile->GetWorldPos();
		//agent->SetPosition(tilePos);
	}

	if (GetKey(sr::Keyboard::P))
	{
		//m_pAgents->StartPatrol();
	}

    // Quand on appuie sur E, on transforme la case sous le curseur en trou
    if (GetKey(sr::Keyboard::E))
    {
		//MOUSE !!!!!!
		//sf::Vector2i mousePosI = sf::Mouse::getPosition(*GameManager::Get()->GetWindow());
		//sf::Vector2f mousePosF((float)mousePosI.x, (float)mousePosI.y);

		Tile* clickedTile;//= m_pGrid->GetTileByWorldPos(mousePosF);
		//if (clickedTile == nullptr)
		//	return;

		//clickedTile->m_isHole = !clickedTile->m_isHole;

		//if(clickedTile->m_isHole)
		//	clickedTile->SetColor(TILE_COLOR::HOLE);
		//else
		//	switch (clickedTile->m_elevation)
		//	{
		//	case 0:
		//		clickedTile->SetColor(TILE_COLOR::FLOOR_0);
		//		break;
		//	case 1:
		//		clickedTile->SetColor(TILE_COLOR::FLOOR_1);
		//		break;
		//	case 2:
		//		clickedTile->SetColor(TILE_COLOR::FLOOR_2);
		//		break;
		//	default:
		//		break;
		//	}
    }

	// Quand on appuie sur A, on transforme la case sous le curseur en élévation
	if (GetKey(sr::Keyboard::A))
	{
		//MOUSE !!!!!!
		//sf::Vector2i mousePosI = sf::Mouse::getPosition(*GameManager::Get()->GetWindow());
		//sf::Vector2f mousePosF((float)mousePosI.x, (float)mousePosI.y);

		Tile* clickedTile;//= m_pGrid->GetTileByWorldPos(mousePosF);
		//if (clickedTile == nullptr)
		//	return;


		/*switch (clickedTile->m_elevation)
		{
		case 0:
		{
			clickedTile->SetColor(TILE_COLOR::FLOOR_1);
			clickedTile->m_elevation++;
			break;
		}
		case 1:
		{
			clickedTile->SetColor(TILE_COLOR::FLOOR_2);
			clickedTile->m_elevation++;
			break;
		}
		case 2:
		{
			clickedTile->SetColor(TILE_COLOR::FLOOR_0);
			clickedTile->m_elevation = 0;
			break;
		}
		default:
			break;
		}*/
	}
}

void SampleScene::OnUpdate()
{
	//m_pGrid->Update(GetDeltaTime());
	//m_pAgents->UpdateTileOccuped();
}