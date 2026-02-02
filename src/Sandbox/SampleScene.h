#pragma once

#include "Scene.h"

class AgentManager;
struct Grid;
struct GridConfig;
class GridManager;

class SampleScene : public Scene
{
private:

	Grid* m_pGrid = nullptr;
	AgentManager* m_pAgents = nullptr;

	GridManager* m_pGridManager = nullptr;

	std::vector<GridConfig*> m_aGrids;

public:

	Grid* GetGrid();

	GameManager* m_pGm = nullptr;

	void OnInitialize() override;
	void OnEvent() override;
	void OnUpdate() override;

	friend class GridManager;
};
