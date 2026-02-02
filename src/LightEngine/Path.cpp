#include "Path.h"
#include "SampleScene.h"
#include "GameManager.h"
#include "Tile.h"
#include "NodeTile.h"
#include "Grid.h"
#include "Utils.h"
#include "RenderShape.h"
#include "Agent.h"

#include <iostream>

/// <summary>
/// PRIVATE
/// </summary>

void Path::CreateGraph(bool dodgeAgent)
{
	ClearNodes();
	if (m_pGrid == nullptr)
		m_pGrid = static_cast<SampleScene*>(GameManager::Get()->GetScene())->GetGrid();

	std::vector<std::vector<Tile*>>& aTiles = m_pGrid->m_aTiles;
	float tileSize = m_pGrid->m_tileSize;

	for (std::vector<Tile*> vecTile : aTiles) {
		for (Tile* tile : vecTile) {

			bool isVisited = false;
			bool isWalkable = (tile->m_isHole == false);
			if(dodgeAgent)
				isWalkable = isWalkable && (tile->m_pAgent == nullptr || tile->m_pAgent == m_pAgent);

			Node<Tile>* pNode = new Node<Tile>(isVisited, isWalkable);
			pNode->data = tile;

			m_aNodes.push_back(pNode);
		}
	}

	for (int i = 0; i < m_aNodes.size(); i++)
	{
		Node<Tile>* pNode = m_aNodes[i];
		Tile* pTile = pNode->data;
		GridCoord tileGridCoord = pTile->m_coord;

		sf::Vector2i allDir[4]{
			{1, 0},
			{-1, 0},
			{0, 1},
			{0, -1}
		};

		for (int j = 0; j < 4; j++)
		{
			GridCoord nextTileGridCoord(tileGridCoord.col + allDir[j].x, tileGridCoord.line + allDir[j].y);
			sf::Vector2f nextTileCoord = GridCoord::ToWorldCoord(nextTileGridCoord, tileSize);

			if (Utils::IsInWindow(nextTileCoord) == false)
				continue;
			if (Utils::IsInGrid(m_pGrid, nextTileGridCoord) == false)
				continue;

			Tile* pNextTile = aTiles[nextTileGridCoord.line][nextTileGridCoord.col];
			Node<Tile>* pNextNode = Utils::GetNode(m_aNodes, pNextTile);

			if (pNextNode->isWalkable == false)
				continue;
			if (abs(pNextNode->data->m_elevation - pNode->data->m_elevation) > 1)
				continue;

			pNode->neighbors.push_back(pNextNode);
		}
	}
}
void Path::ConstructPath()
{
	Node<Tile>* node = m_pLastNode;
	bool searchingPath = true;
	m_aPath.clear();
	while (searchingPath) {

		m_aPath.push_back(node->data);

		if (node->cameFrom == nullptr)
			searchingPath = false;

		node->isPath = true;
		node->isVisited = false;

		if (searchingPath)
			node = node->cameFrom;
	}
	m_actualPath = m_aPath.size() - 1;
}
void Path::ClearNodes() {
	if (m_aNodes.size() == 0)
		return;

	if (m_pAgent->IsSelected())
		m_pGrid->ClearPath();

	m_pLastNode = nullptr;
	for (Node<Tile>* node : m_aNodes)
		delete(node);
	m_aNodes.clear();
}
void Path::ClearNodeAndPath() {
	ClearNodes();
	m_actualPath = -1;
	m_aPath.clear();
}

bool Path::CalculatePath(Tile* origin, Tile* dest, bool dodgeAgent)
{
	CreateGraph(dodgeAgent);
	std::vector<std::vector<Tile*>>& aTiles = m_pGrid->m_aTiles;
	int tileSize = m_pGrid->m_tileSize;

	Node<Tile>* pNodeStart = Utils::GetNode(m_aNodes, origin);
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

		if (pCurrentTile->m_coord.col == dest->m_coord.col && pCurrentTile->m_coord.line == dest->m_coord.line) {

			m_pLastNode = pCurrentNode;
			return true; //Path found
		}

		pCurrentNode->isVisited = true;
		if (m_pAgent->IsSelected() && PATH_VISITED) {
			sf::RectangleShape* pCurrentRect = pCurrentNode->data->m_pRenderShape->shape;
			pCurrentRect->setFillColor(pCurrentRect->getFillColor() + TILE_COLOR::VISITED);
		}

		for (Node<Tile>* neighborNode : pCurrentNode->neighbors) {

			Tile* pNeighborTile = neighborNode->data;

			if (neighborNode->isVisited)
				continue;

			float diffElevation = std::abs(pCurrentTile->m_elevation - pNeighborTile->m_elevation);
			float distToStart = pCurrentNode->distToStart + 1 + diffElevation;

			if (neighborNode->distToStart < distToStart)
				continue;

			bool inContainer = neighborNode->cameFrom;

			if (neighborNode->distToTarget == 0)
				neighborNode->distToTarget = abs(pNeighborTile->m_coord.col - dest->m_coord.col) + abs(pNeighborTile->m_coord.line - dest->m_coord.line);

			neighborNode->distToStart = distToStart;
			neighborNode->totalCost = neighborNode->distToStart + neighborNode->distToTarget;
			neighborNode->cameFrom = pCurrentNode;

			if (inContainer)
				continue;

			aQueue.push_back(neighborNode);
		}
	}
	return false;
}
void Path::ReverseVector()
{
	std::reverse(m_aPath.begin(), m_aPath.end());
}
void Path::GoToNextTile()
{
	if (HasPath() == false)
		return;
	if (m_pAgent->IsPatrolling() == false && m_actualPath == 0)
		return;

	if (m_pAgent->IsPatrolling() && m_actualPath == 0) {

		if (m_isPathDirty) {
			FindPath(m_pOrigin, m_pDest, true);
			m_isPathDirty = false;
		}

		std::swap(m_pOrigin, m_pDest);
		int toAdd = 0;
		if (m_aPath.size() >= 2)
			toAdd = -2;
		ReverseVector();

		FindPath(m_pOrigin, m_pDest, true);
		if (m_pAgent->IsSelected())
			ShowPath();
		m_actualPath = m_aPath.size() + toAdd;
		return;
	}

	m_actualPath--;
	return;
}
void Path::GoToNextTileWayPoint()
{
	Tile* actualTile = GetActualTile();
	int tileIndex = -1;
	for (int i = 0; i < m_aWayPoints.size(); i++) {
		if (m_aWayPoints[i] != actualTile)
			continue;
		tileIndex = i;
	}

	if (tileIndex == m_aWayPoints.size() - 1) {
		FindPath(m_aWayPoints[m_actualWayPoint], m_pDest, true);
		AddWayPoint(m_aWayPoints[m_actualWayPoint]);
		if(m_pAgent->IsSelected())
			ShowPath();
		return;
	}

	FindPath(m_aWayPoints[m_actualWayPoint], m_aWayPoints[m_actualWayPoint + 1], true);
	AddWayPoint(m_aWayPoints[m_actualWayPoint]);
	if (m_pAgent->IsSelected())
		ShowPath();
	return;
}
Tile* Path::GetNextTileWayPoint()
{
	Tile* actualTile = GetActualTile();
	int tileIndex = -1;
	for (int i = 0; i < m_aWayPoints.size(); i++) {
		if (m_aWayPoints[i] != actualTile)
			continue;
		tileIndex = i;
	}

	//Si la tile de destination n'est pas le wayPoint ciblé, alors meme logique que GetNextTile()
	if (tileIndex == -1 || tileIndex != m_actualWayPoint)
		return nullptr;

	//Si la tile de destination est le wayPoint ciblé, alors on recalcule le chemin de cette Tile au wayPoint d'après
	GoToNextTileWayPoint();
	return m_aPath[m_actualPath];
}

/// <summary>
/// PUBLIC
/// </summary>

Tile* Path::GetNextTile(bool goToNextTile)
{
	if(HasPath() == false)
		return nullptr;

	if (m_actualPath == -1) {
		m_actualPath = m_aPath.size() - 1;
		return m_aPath[m_actualPath];
	}

	//Specific logic for wayPoint
	if (HasWayPoints()) {
		Tile* nextTile = GetNextTileWayPoint();
		if(nextTile != nullptr)
			return nextTile;
	}

	if (goToNextTile) {
		//Modification de m_actualIndex dans GoToNextTile()
		GoToNextTile();
		if (HasPath() == false)
			return nullptr;
		
		return m_aPath[m_actualPath];
	}

	if (m_pAgent->IsPatrolling() == false && m_actualPath == 0)
		return m_aPath[0];

	if (m_pAgent->IsPatrolling() && m_actualPath == 0) {
		if (m_aPath.size() < 2)
			return m_aPath[0];
		return m_aPath[1];
	}

	return m_aPath[m_actualPath - 1];
}
Tile* Path::GetActualTile()
{
	if (HasPath() == false)
		return nullptr;

	if (m_actualPath == -1)
		m_actualPath = m_aPath.size() - 1;

	return m_aPath[m_actualPath];
}
Tile* Path::GetPrevTile()
{
	if (HasPath() == false)
		return nullptr;

	if (m_actualPath == -1) {
		m_actualPath = m_aPath.size() - 1;
		return m_aPath[m_actualPath];
	}

	if (m_actualPath == 0)
		return m_aPath[0];

	if (m_actualPath == GetPathMaxIndex())
		return m_aPath[m_actualPath-1];

	return m_aPath[m_actualPath+1];
}
int Path::GetPathMaxIndex()
{
	if (HasPath() == false)
		return 0;
	return m_aPath.size() - 1;
}
bool Path::HasPath() {
	if (m_aPath.size() == 0)
		return false;
	return true;
}
bool Path::HasWayPoints()
{
	if (m_aWayPoints.size() == 0)
		return false;
	return true;
}

void Path::FindPath(Tile* origin, Tile* dest, bool dodgeAgent)
{
	if (dest == nullptr)
		dest = m_pDest;

	if (CalculatePath(origin, dest, dodgeAgent) == false) {
		Utils::Print<Path>("No Path found", this);
		ClearNodeAndPath();
		return;
	}
	ConstructPath();
}
void Path::AddWayPoint(Tile* wayPoint)
{
	if (m_aWayPoints.size() == 0) {
		m_actualWayPoint = 0;
		m_aWayPoints.push_back(wayPoint);
		FindPath(GetActualTile(), m_aWayPoints[m_actualWayPoint], true);
		ShowPath();
		return;
	}

	for (auto it = m_aWayPoints.begin(); it != m_aWayPoints.end();) {
		Tile* tile = *it;
		if (tile != wayPoint) {
			it++;
			continue;
		}
			
		m_aWayPoints.erase(it);
		Utils::SetTileColor(tile);
		return;
	}

	m_aWayPoints.push_back(wayPoint);
	Utils::SetTileColor(wayPoint, TILE_COLOR::WAYPOINT);
}

void Path::ShowPath()
{
	if (PATH_VISITED) {
		for (Node<Tile>* node : m_aNodes) {

			Tile* tile = node->data;
			if (tile->m_isHole)
				continue;

			sf::Color toAdd;
			if (node->isVisited)
				toAdd = TILE_COLOR::VISITED;
			Utils::SetTileColor(tile, toAdd);
		}
	}

	for (Tile* tile : m_aWayPoints) {
		sf::RectangleShape* tileShape = tile->m_pRenderShape->shape;
		tileShape->setFillColor(tileShape->getFillColor() + TILE_COLOR::WAYPOINT);
	}

	for (Tile* tile : m_aPath) {
		sf::RectangleShape* tileShape = tile->m_pRenderShape->shape;
		tileShape->setFillColor(tileShape->getFillColor() + TILE_COLOR::PATH);
	}
}
void Path::ResetPath()
{
	m_isPathDirty = false;
	m_pDest = nullptr;
	m_pOrigin = nullptr;
	ClearNodeAndPath();
}



