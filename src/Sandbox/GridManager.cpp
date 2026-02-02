#include "GridManager.h"
#include "Grid.h"
#include "AgentManager.h"
#include "SampleScene.h"

#include <iostream>

void GridManager::LoadGrid(GridConfig* gridConfig)
{
	Grid* nGrid = new Grid();
	AgentManager* nAgents = new AgentManager();
	SampleScene* pScene = static_cast<SampleScene*>(GameManager::Get()->GetScene());

	std::reverse(gridConfig->grid.begin(), gridConfig->grid.end());
	m_aGridConfig.push_back(gridConfig);
	nGrid->InitGrid(nAgents, m_aGridConfig.back());
	m_aAgentManagers.push_back(nAgents);
	m_aGrids.push_back(nGrid);

	pScene->m_pGrid = m_aGrids[0];
	pScene->m_pAgents = m_aAgentManagers[0];
}

GridManager::GridManager()
{
}