#pragma once

#include <vector>

#include "GCSR.h"

struct Tile;
class Agent;
class Grid;

class AgentManager
{
protected:
	std::vector<Agent*> m_aAgents;
	Agent* m_pSelectedAgent = nullptr;

public:
	AgentManager() = default;

	//Add a new Agent to the AgentManager (and also in GameManager)
	Agent* CreateAgent(float size = 40.0f, gce::Vector3f32 color = gce::Vector3f32(1.0f, 0.0f, 0.0f));

	//Try to select every Agent in AgentManager
	void TryToSelectAgent(gce::Vector3f32& pos);
	void GoToSelectedTile(Tile* pTile);

	void FindPath(Tile* pDestTile);

	void UpdateTileOccuped();

	void StartPatrol();
};

