#pragma once

#include <vector>

#include "GCSR.h"

class AgentManager;
class SampleScene;
struct Grid;

struct GridConfig {
	std::vector<std::vector<char>> grid;
	int m_tileSize = 1;
};

class GridManager {
protected:
	std::vector<AgentManager*> m_aAgentManagers;
	std::vector<Grid*> m_aGrids;

	std::vector<GridConfig*> m_aGridConfig;

public:
	GridManager();

	//AgentManager* m_pActualAgents = nullptr;
	Grid* m_pActualGrid = nullptr;

	void LoadGrid(GridConfig* gridConfig);
};

