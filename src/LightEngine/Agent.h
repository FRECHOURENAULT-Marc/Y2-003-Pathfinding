#pragma once
#include "Entity.h"

class SampleScene;
class Path;
struct Grid;
struct Tile;

template <typename T>
struct Node;

class Agent : public Entity
{
protected:

	SampleScene* m_pScene = nullptr;

	Path* m_pPath = nullptr;

	float m_TimeBeforeDodge = 2.0f;
	float m_ClockBeforeDodge = 0.0f;

	bool m_isSelected = false;
	bool m_isPreviewMode = false;
	bool m_isPatrolling = false;
	bool m_isContactWithAgent = false;
	
	void OnUpdate() override;
	void OnInitialize() override;

	void TryToDodge();
	
public:

	Agent() {};

	// Set the position of the agent on a grid tile
	void SetPositionWithGrid(int line, int col);
	void SetIsSelected(bool isSelected);
	void SetPatrol(bool isPatrolling = true);
	void SetPathDirty(bool pathIsDirty);

	bool HasPath();
	Path* GetPath() { return m_pPath; };
	bool IsPatrolling() { return m_isPatrolling; };
	bool IsSelected() { return m_isSelected; };

	void AddWayPoint(Tile* pTile);
	void NewPathDestination(bool dodgeAgent = false);
	void FindNewPath(Tile* pOriginTile, Tile* pDestTile, bool dodgeAgent = false);
	void FindNewPathShowOnly(Tile* pOriginTile, Tile* pDestTile, bool dodgeAgent = false);
	void FollowPath();
};