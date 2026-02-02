#pragma once
#include "Entity.h"

#define AGENT_move_speed 10.0f

class SampleScene;
struct Grid;
struct Tile;

template <typename T>
struct Node;

class Agent : public Entity
{
protected:

	SampleScene* m_pScene = nullptr;
	bool m_isSelected = false;

	std::vector<Node<Tile>*>* m_pANodes = nullptr;
	Node<Tile>* m_pLastNode;
	std::vector<Tile*> m_aPath;

	int m_pathDir = -1;
	int m_pActualPath = 0;

	bool m_pathIsOccuped = false;
	
	void OnUpdate() override;
	void OnInitialize() override;
	Node<Tile>* GoToNextPath();
	void ChangePathDir();

	//Patrol
	bool m_isPatrolling = false;

public:

	Agent() {};

	// Set the position of the agent on a grid tile
	void SetPositionWithGrid(int line, int col);
	void SetIsSelected(bool isSelected) { m_isSelected = isSelected; };
	void SetPatrol(bool isPatrolling = true);

	bool IsPatrolling() { return m_isPatrolling; };
	bool HasPath() { return m_aPath.size() != 0; };

	void ClearNodes();
	void ResetPath();
	bool SearchPath(Tile* pOriginTile, Tile* pDestTile);
	void ShowPath(Tile* pDestTile);
	void FollowPath();
};