#include "GridManager.h"
#include "Grid.h"
#include "AgentManager.h"
#include "SampleScene.h"
#include "Utils.h"

#include <fstream>
#include <iostream>
#include <filesystem>

GridManager::GridManager()
{
	GridConfig* defaultGridConfig = new GridConfig();
	defaultGridConfig->grid = {
		{ '0', '0', '0', '0', 'x', '0', '0', '0', '0', '0', '0', '0', 'x', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '1', '1', '1', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '#', '0', '1', '2', '2', '1', '0', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '0', '#', '0', '1', '2', '2', '1', '0', '0', 'x', '0', '0', '0' },
		{ '0', '0', 'x', '#', '#', '0', '1', '2', '2', '1', '1', '0', '0', '0', '0', '0' },
		{ '0', '0', '0', '#', '0', '0', '0', '1', '1', '1', '0', '0', '0', 'x', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', 'x', '0', '1', '1', '0', '0', 'x', '0', '0', '0' },
		{ '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '#' },
		{ '0', '0', '0', '0', '0', 'x', '0', '0', '0', '0', '0', '0', '0', '#', '#', '#' }
	};

	defaultGridConfig->m_tileSize = 80;
	LoadGrid(defaultGridConfig);
	GoOnGrid(0, (SampleScene*)GameManager::Get()->GetScene());
}

std::vector<std::vector<char>> GridManager::LoadGridFromFile(const std::string& filename)
{
	std::vector<std::vector<char>> grid;
	std::ifstream file(filename);

	if (DEBUG_MODE) {

		Utils::Print<GridManager>("Working directory: " + std::filesystem::current_path().string(), this);
		Utils::Print<GridManager>("Trying to load: " + filename, this);
	}

	if (!file.is_open())
	{
		Utils::Print<GridManager>("Cannot open file : " + filename, this);
		return grid;
	}

	std::string line;
	while (std::getline(file, line))
	{
		std::vector<char> row;

		for (char c : line)
			row.push_back(c);

		grid.push_back(row);
	}

	return grid;
}


void GridManager::LoadGrid(GridConfig* gridConfig)
{
	Grid* nGrid = new Grid();
	AgentManager* nAgents = new AgentManager();

	m_aGridConfig.push_back(gridConfig);

	nGrid->InitGrid(nAgents, m_aGridConfig.back());
	nAgents->HideAgents();

	m_aAgentManagers.push_back(nAgents);
	m_aGrids.push_back(nGrid);
}

void GridManager::GoOnGrid(int id, SampleScene* pScene)
{
	if (id < 0) {
		Utils::Print<GridManager>("Wanted id for Grid under 0", this);
		return;
	}
	if (id >= m_aAgentManagers.size()|| id >= m_aGrids.size() || id >= m_aGridConfig.size()) {
		Utils::Print<GridManager>("Wanted id for Grid bigger than Grid capacity", this);
		return;
	}

	//Ancienne Grid et Agents
	pScene->m_pGrid->HideRects();
	pScene->m_pAgents->HideAgents();
	//Nouvelle Grid
	pScene->m_pGrid = m_aGrids[id];
	pScene->m_pGrid->ShowRects();
	//Nouveaux Agents
	pScene->m_pAgents = m_aAgentManagers[id];
	pScene->m_pAgents->ShowAgents();
}




