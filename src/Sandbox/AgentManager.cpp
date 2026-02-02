#include "AgentManager.h"
#include "Agent.h"
#include "Tile.h"
#include "NodeTile.h"
#include "Grid.h"
#include "Utils.h"
#include "SampleScene.h"

#include <iostream>

Agent* AgentManager::CreateAgent(float size, gce::Vector3f32 color)
{
	Agent* agent = GameManager::Get()->GetScene()->CreateEntity<Agent>(size, color);
	m_aAgents.push_back(agent);
	return agent;
}

void AgentManager::TryToSelectAgent(gce::Vector3f32& pos)
{
	for (Agent* agent : m_aAgents) {

		if (agent->IsInside(pos) == false)
			continue;

		if (m_pSelectedAgent != nullptr)
			m_pSelectedAgent->SetIsSelected(false);

		m_pSelectedAgent = agent;
		m_pSelectedAgent->SetIsSelected(true);
	}
}

void AgentManager::GoToSelectedTile(Tile* pTile)
{
	if (pTile == nullptr)
		return;

	if (m_pSelectedAgent == nullptr)
		return;

	gce::Vector3f32 tileToGo = pTile->GetWorldPos();
	m_pSelectedAgent->GoToPosition(tileToGo, 100.f);

}

void AgentManager::FindPath(Tile* pDestTile)
{
	if (m_pSelectedAgent == nullptr) {
		std::cout << "No Agent selected for path finding" << std::endl;
		return;
	}

	Grid* pGrid = ((SampleScene*)GameManager::Get()->GetScene())->GetGrid();
	std::vector<std::vector<Tile*>>& aTiles = pGrid->m_aTiles;

	GridCoord originCoord = GridCoord::ToGridCoord(m_pSelectedAgent->GetPosition(), aTiles[0][0]->m_size);
	Tile* originTile = pGrid->GetTile(originCoord);

	bool pathFound = m_pSelectedAgent->SearchPath(originTile, pDestTile);

	if (pathFound == false) {
		std::cout << "No path found" << std::endl;
		return;
	}

	m_pSelectedAgent->ShowPath(pDestTile);
	return;
}

void AgentManager::UpdateTileOccuped()
{
	for (Agent* agent : m_aAgents)
	{
		GridCoord gridPos = GridCoord::ToGridCoord(agent->GetPosition(), agent->GetRadius() * 2);

		Grid* pGrid = ((SampleScene*)GameManager::Get()->GetScene())->GetGrid();
		Tile* tile = pGrid->GetTile(gridPos);

		tile->isOccuped = true;
	}
}

void AgentManager::StartPatrol()
{
	if (m_pSelectedAgent == nullptr)
		return;

	if (m_pSelectedAgent->HasPath() == false)
		return;

	m_pSelectedAgent->SetPatrol(!m_pSelectedAgent->IsPatrolling());
	//m_pSelectedAgent->FollowPath();

}
