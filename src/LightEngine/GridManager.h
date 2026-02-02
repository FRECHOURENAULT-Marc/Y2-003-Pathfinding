#pragma once
#include <string>
#include <vector>

class AgentManager;
class SampleScene;
struct Grid;

struct GridConfig {
	std::vector<std::vector<char>> grid;
	int m_tileSize;
};

class GridManager {
protected:
	std::vector<AgentManager*> m_aAgentManagers;
	std::vector<Grid*> m_aGrids;

	std::vector<GridConfig*> m_aGridConfig;

public:
	GridManager();

	std::vector<std::vector<char>> LoadGridFromFile(const std::string& filename);

	void LoadGrid(GridConfig* gridConfig);
	void GoOnGrid(int id, SampleScene* pScene);
};