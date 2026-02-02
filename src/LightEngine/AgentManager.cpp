#include "AgentManager.h"
#include "Agent.h"
#include "Tile.h"
#include "NodeTile.h"
#include "Grid.h"
#include "Utils.h"
#include "SampleScene.h"
#include "Path.h"

#include <iostream>

Agent* AgentManager::CreateAgent(float radius, sf::Color color)
{
	Agent* agent = GameManager::Get()->GetScene()->CreateEntity<Agent>(radius, color);
	m_aAgents.push_back(agent);
	return agent;
}
void AgentManager::DeleteAgent(Agent* agent)
{
	for (auto it = m_aAgents.begin(); it != m_aAgents.end(); ++it) {

		Agent* entity = *it;
		if (entity != agent)
			continue;

		if (entity == m_pSelectedAgent)
			m_pSelectedAgent = nullptr;

		entity->Destroy();
		m_aAgents.erase(it);

		Grid* pGrid = static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetGrid();
		Tile* worldTile = pGrid->GetTile(GridCoord::ToGridCoord(entity->GetPosition(), pGrid->m_tileSize));
		if (worldTile != nullptr) {
			if (worldTile->m_pAgent == entity)
				worldTile->m_pAgent = nullptr;
		}

		if (entity->HasPath() == false)
			return;

		Tile* prevTile = entity->GetPath()->GetPrevTile();
		Tile* actualTile = entity->GetPath()->GetActualTile();
		Tile* nextTile = entity->GetPath()->GetNextTile(false);

		if (prevTile != nullptr) {
			if (prevTile->m_pAgent == entity)
				prevTile->m_pAgent = nullptr;
		}
		if (actualTile != nullptr) {
			if (actualTile->m_pAgent == entity)
				actualTile->m_pAgent = nullptr;
		}
		if (nextTile != nullptr) {
			if (nextTile->m_pAgent == entity)
				nextTile->m_pAgent = nullptr;
		}
		return;
	}
	Utils::Print<AgentManager>("Given Agent doesn't exist, no one has been deleted", this);
}
void AgentManager::DeleteAgent(Tile* tile)
{
	this->DeleteAgent(static_cast<Agent*>(tile->m_pAgent));
}

void AgentManager::AddWayPoint(Tile* pTile)
{
	if (m_pSelectedAgent == nullptr)
		return;
	m_pSelectedAgent->AddWayPoint(pTile);
}

void AgentManager::HideAgents()
{
	for (Agent* agent : m_aAgents)
		agent->m_isShowed = false;
}
void AgentManager::ShowAgents()
{
	for (Agent* agent : m_aAgents)
		agent->m_isShowed = true;
}

void AgentManager::TryToSelectAgent(sf::Vector2f& pos)
{
	for (Agent* agent : m_aAgents) {
		if (agent->IsInside(pos.x, pos.y) == false)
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

	sf::Vector2f tileToGo = pTile->GetWorldPos();
	m_pSelectedAgent->GoToPosition(tileToGo.x, tileToGo.y, 100.f);
}
void AgentManager::StartPatrol()
{
	if (m_pSelectedAgent == nullptr)
		return;
	if (m_pSelectedAgent->HasPath() == false)
		return;
	m_pSelectedAgent->SetPatrol(!m_pSelectedAgent->IsPatrolling());
}

void AgentManager::FindPath(Tile* pDestTile)
{
	if (m_pSelectedAgent == nullptr) {
		Utils::Print<AgentManager>("No Agent selected for path finding", this);
		return;
	}
	Grid* pGrid = static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetGrid();
	GridCoord originCoord = GridCoord::ToGridCoord(m_pSelectedAgent->GetPosition(), m_pSelectedAgent->GetRadius() * 2);
	Tile* originTile = pGrid->GetTile(originCoord);
	if (m_PreviewMode) {
		m_pSelectedAgent->FindNewPathShowOnly(originTile, pDestTile);
		return;
	}

	m_pSelectedAgent->FindNewPath(originTile, pDestTile, true);
}
void AgentManager::UpdateTileOccupied()
{
	Grid* pGrid = static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetGrid();
	//Immobile Agents
	for (Agent* agent : m_aAgents)
	{
		if (agent->HasPath())
			continue;

		GridCoord gridPos = GridCoord::ToGridCoord(agent->GetPosition(), agent->GetRadius() * 2);
		Tile* actualTile = pGrid->GetTile(gridPos);
		if (actualTile->m_pAgent == nullptr)
			actualTile->m_pAgent = agent;
	}
	//Mobile Agents
	for (Agent* agent : m_aAgents)
	{
		if (agent->HasPath() == false)
			continue;

		Tile* prevTile = agent->GetPath()->GetPrevTile();
		Tile* actualTile = agent->GetPath()->GetActualTile();
		Tile* nextTile = agent->GetPath()->GetNextTile(false);

		if (prevTile->m_pAgent == agent)
			prevTile->m_pAgent = nullptr;
		if (actualTile->m_pAgent == nullptr)
			actualTile->m_pAgent = agent;
		if (nextTile->m_pAgent == nullptr)
			nextTile->m_pAgent = agent;
	}
}
void AgentManager::RecalculatePaths() {
	for (Agent* agent : m_aAgents) {
		if (agent->HasPath() == false)
			continue;
		agent->SetPathDirty(true);
		agent->NewPathDestination(true);
		agent->FollowPath();
	}

	if (m_pSelectedAgent == nullptr)
		return;
	if (m_pSelectedAgent->HasPath() == false)
		return;
	m_pSelectedAgent->GetPath()->ShowPath();
}