#include <iostream>
#include <algorithm>
#include "Agent.h"
#include "SampleScene.h"
#include "Grid.h"
#include "Tile.h"
#include "NodeTile.h"
#include "Utils.h"
#include "Debug.h"

void Agent::OnUpdate()
{
	if (m_pathIsOccuped == true)
	{
		m_pathIsOccuped = false;
		FollowPath();
	}

	if (m_isSelected == false)
		return;

	gce::Vector3f32 pos = GetPosition();
	//Debug::DrawCircle(pos.x + GetRadius(), pos.y + GetRadius(), GetRadius()/2, sf::Color::Blue);
}

void Agent::OnInitialize()
{
	m_pANodes = new std::vector<Node<Tile>*>;
	m_pScene = (SampleScene*)GameManager::Get()->GetScene();

	SetPosition(gce::Vector3f32(0.0f, 0.0f, 0.0f));
	SetRigidBody(true);
}

Node<Tile>* Agent::GoToNextPath()
{
	Grid* grid = m_pScene->GetGrid();

	GridCoord allDir[4]{
		{1,  0,  0},
		{-1, 0,  0},
		{0,  1,  0},
		{0, -1,  0}
	};

	for (int i = 0; i < 4; i++) {

		GridCoord gridPos = GridCoord::ToGridCoord(GetPosition(), GetRadius());
		gridPos.col += allDir[i].col;
		gridPos.line += allDir[i].line;

		if (Utils::IsInGrid(grid, gridPos) == false)
			continue;

		Tile* tile = grid->GetTile(gridPos);
		Node<Tile>* node = Utils::GetNode(*m_pANodes, tile);

		if (node->isPath == false)
				continue;

		gce::Vector3f32 tilePos = GridCoord::ToWorldCoord(tile->m_coord, GetRadius());
		SetPosition(tilePos);
		return node;
	}

	return nullptr;
}

void Agent::ChangePathDir()
{
	std::reverse(m_aPath.begin(), m_aPath.end());
	m_pActualPath = m_aPath.size() - 1;
}

void Agent::SetPositionWithGrid(int line, int col)
{
	Tile* tile = m_pScene->GetGrid()->GetTile(line, col);
	gce::Vector3f32 pos = tile->GetWorldPos();
	SetPosition(pos);
}

void Agent::SetPatrol(bool isPatrolling)
{
	m_isPatrolling = isPatrolling;

	FollowPath();
}

void Agent::ClearNodes()
{
	if (m_pANodes->size() == 0)
		return;

	for (Node<Tile>* node : *m_pANodes) {
		delete(node);
	}
	m_pANodes->clear();
}

void Agent::ResetPath()
{
	m_pActualPath = 0;
	m_aPath.clear();
	ClearNodes();
	m_pLastNode = nullptr;
	for (std::vector<Tile*>& vecTiles : m_pScene->GetGrid()->m_aTiles) {
		for (Tile* tile : vecTiles) {
			if (tile->m_isHole == true)
				continue;

			switch (tile->m_coord.height)
			{
			case 0:
				tile->SetColor(TILE_COLOR::FLOOR_0);
				break;
			case 1:
				tile->SetColor(TILE_COLOR::FLOOR_1);
				break;
			case 2:
				tile->SetColor(TILE_COLOR::FLOOR_2);
				break;
			default:
				break;
			}
		}
	}
}

bool Agent::SearchPath(Tile* pOriginTile, Tile* pDestTile)
{
	ResetPath();
	Utils::BuildNodeGraph(m_pScene->GetGrid(), *m_pANodes);

	std::vector<std::vector<Tile*>>& aTiles = m_pScene->GetGrid()->m_aTiles;

	int tileSize = pOriginTile->m_size;

	Node<Tile>* pNodeStart = Utils::GetNode(*m_pANodes, pOriginTile);
	pNodeStart->distToStart = 0;

	std::vector<Node<Tile>*> aQueue;
	aQueue.push_back(pNodeStart);

	while (aQueue.empty() == false) {

		std::sort(aQueue.begin(), aQueue.end(), Utils::ComparatorTotalCost);

		Node<Tile>* pCurrentNode = aQueue[0];
		Tile* pCurrentTile = pCurrentNode->data;

		aQueue.erase(aQueue.begin());

		if (pCurrentNode->isVisited)
			continue;

		if (pCurrentTile->m_coord.col == pDestTile->m_coord.col && pCurrentTile->m_coord.line == pDestTile->m_coord.line) {

			m_pLastNode = pCurrentNode;

			return true; //Path found
		}

		pCurrentNode->isVisited = true;
		pCurrentNode->data->SetColor(pCurrentNode->data->mColor + TILE_COLOR::VISITED);

		for (Node<Tile>* neighborNode : pCurrentNode->neighbors) {
			
			Tile* pNeighborTile = neighborNode->data;

			if (neighborNode->isVisited)
				continue;

			if (neighborNode->distToStart < pCurrentNode->distToStart + 1)
				continue;

			bool inContainer = neighborNode->cameFrom;

			if (neighborNode->distToTarget == 0)
				neighborNode->distToTarget = abs(pNeighborTile->m_coord.col - pDestTile->m_coord.col) + abs(pNeighborTile->m_coord.line - pDestTile->m_coord.line);

			neighborNode->distToStart = pCurrentNode->distToStart + 1;
			neighborNode->totalCost = neighborNode->distToStart + neighborNode->distToTarget;
			neighborNode->cameFrom = pCurrentNode;

			if (inContainer)
				continue;

			aQueue.push_back(neighborNode);
		}
	}

	return false;
}

void Agent::ShowPath(Tile* pDestTile)
{
	Node<Tile>* node = m_pLastNode;

	bool searchingPath = true;
	while (searchingPath) {

		m_aPath.push_back(node->data);
		if (node->cameFrom == nullptr) {
			m_pActualPath = m_aPath.size() - 1;
			node->isVisited = false;
			searchingPath = false;
			continue;
		}
		node->isPath = true;
		Tile* prevTile = node->data;
		node->data->SetColor(node->data->mColor + TILE_COLOR::PATH);
		node->isVisited = false;
		node = node->cameFrom;
	}
}

void Agent::FollowPath()
{
	if (HasPath() == false)
		return;

	if (m_pActualPath == 0) {
		if (m_aPath[m_pActualPath]->isOccuped)
		{
			m_pathIsOccuped = true;
			return;
		}
	}
	else
	{
		if (m_aPath[m_pActualPath - 1]->isOccuped)
		{
			m_pathIsOccuped = true;
			return;
		}
	}

	if (m_pActualPath == 0 && m_isPatrolling)
		ChangePathDir();

	if (m_pActualPath != 0)
		m_pActualPath--;

	if (m_pActualPath < 0 || m_pActualPath >= m_aPath.size())
		return;

	gce::Vector3f32 pos = m_aPath[m_pActualPath]->GetWorldPos();
	GoToPosition(
		pos,
		AGENT_move_speed * GetRadius(), 
		std::bind(&Agent::FollowPath, this)
	);
}
