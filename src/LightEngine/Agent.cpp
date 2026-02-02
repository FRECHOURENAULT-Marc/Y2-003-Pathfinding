#include <iostream>

#include "RenderShape.h"
#include "Agent.h"
#include "SampleScene.h"
#include "Grid.h"
#include "Tile.h"
#include "NodeTile.h"
#include "Utils.h"
#include "Debug.h"
#include "Path.h"
#include "AgentManager.h"

/// <summary>
/// PRIVATE
/// </summary>

void Agent::OnUpdate()
{
	if (HasPath())
		TryToDodge();

	if (m_isContactWithAgent)
		m_ClockBeforeDodge += GameManager::Get()->GetDeltaTime();

	if (m_isSelected == false)
		return;
	if (m_isShowed == false)
		return;
	sf::Vector2f pos = mShape.getPosition();
	Debug::DrawCircle(pos.x + GetRadius(), pos.y + GetRadius(), GetRadius()/2, sf::Color::Blue);
}
void Agent::OnInitialize()
{
	m_pPath = new Path();
	m_pPath->m_pAgent = this;
	m_pScene = (SampleScene*)GameManager::Get()->GetScene();
	m_TimeBeforeDodge = (std::rand() % 30 + 10) * 0.1f;

	SetPosition(0, 0);
}

void Agent::TryToDodge()
{
	bool pathStopped = false;
	if (m_isContactWithAgent)
		pathStopped = true;

	m_isContactWithAgent = false;
	Tile* tile = m_pPath->GetActualTile();
	Tile* nextTile = m_pPath->GetNextTile(false);

	bool actualTileFree = tile->m_pAgent == this || tile->m_pAgent == nullptr;
	bool nextTileFree = nextTile->m_pAgent == this || nextTile->m_pAgent == nullptr;
	if (actualTileFree && nextTileFree && pathStopped) {
		m_ClockBeforeDodge = 0.0f;
		FollowPath();
		return;
	}
	if (actualTileFree && nextTileFree)
		return;

	m_isContactWithAgent = true;
	if (m_ClockBeforeDodge < m_TimeBeforeDodge)
		return;

	m_ClockBeforeDodge = 0.0f;
	m_isContactWithAgent = false;
	SetPathDirty(true);
	NewPathDestination(true);
	m_pPath->SetActualIndex(m_pPath->GetPathMaxIndex());
	FollowPath();
}

/// <summary>
/// PUBLIC
/// </summary>

void Agent::SetPositionWithGrid(int line, int col)
{
	sf::Vector2f tilePos = m_pScene->GetGrid()->GetTile(line, col)->GetWorldPos();
	SetPosition(tilePos.x, tilePos.y);
}
void Agent::SetIsSelected(bool isSelected)
{
	m_isSelected = isSelected;
	if (m_isSelected == false)
		return;
	m_pPath->ShowPath();
}
void Agent::SetPatrol(bool isPatrolling)
{
	m_isPatrolling = isPatrolling;
	FollowPath();
}
void Agent::SetPathDirty(bool pathIsDirty)
{
	m_pPath->m_isPathDirty = pathIsDirty;
}

bool Agent::HasPath() {
	return m_pPath->HasPath();
}

void Agent::AddWayPoint(Tile* pTile) {
	m_pPath->AddWayPoint(pTile);
}
void Agent::NewPathDestination(bool dodgeAgent)
{
	Tile* nTile = m_pScene->GetGrid()->GetTile(GridCoord::ToGridCoord(GetPosition(), GetRadius() * 2));
	//Tile* nTile = m_pPath->GetActualTile();
	m_pPath->FindPath(nTile, nullptr, dodgeAgent);
	if(m_isSelected)
		m_pPath->ShowPath();
	FollowPath();
}
void Agent::FindNewPath(Tile* pOriginTile, Tile* pDestTile, bool dodgeAgent)
{
	m_isPreviewMode = false;
	m_pPath->SetOriginDest(pOriginTile, pDestTile);
	m_pPath->FindPath(pOriginTile, pDestTile, dodgeAgent);
	if (m_isSelected)
		m_pPath->ShowPath();
	FollowPath();
}
void Agent::FindNewPathShowOnly(Tile* pOriginTile, Tile* pDestTile, bool dodgeAgent)
{
	m_isPreviewMode = true;
	m_pPath->ResetPath();
	m_pPath->SetOriginDest(pOriginTile, pDestTile);
	m_pPath->FindPath(pOriginTile, pDestTile, dodgeAgent);
	if(m_isSelected)
		m_pPath->ShowPath();
}
void Agent::FollowPath()
{
	if (m_isPreviewMode)
		return;
	if (m_pPath->HasPath() == false)
		return;
	if (m_isContactWithAgent) {
		Tile* prevTile = m_pPath->GetPrevTile();
		if (prevTile->m_pAgent == this)
			prevTile->m_pAgent = nullptr;
		return;
	}

	Tile* destTile = m_pPath->GetNextTile();
	if (destTile == nullptr)
		return;

	sf::Vector2f pos = destTile->GetWorldPos();
	GoToPosition(
		pos.x, pos.y,
		AGENT_MOVE_SPEED * mShape.getRadius() * 2, 
		std::bind(&Agent::FollowPath, this)
	);
}


