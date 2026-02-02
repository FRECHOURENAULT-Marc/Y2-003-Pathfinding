#pragma once

#include "Scene.h"

class AgentManager;
struct Grid;
struct GridConfig;
class GridManager;

class SampleScene : public Scene
{
private:
	GameManager* m_pGm = nullptr;
	Grid* m_pGrid = nullptr;
	AgentManager* m_pAgents = nullptr;

	GridManager* m_pGridManager = nullptr;

	std::vector<GridConfig*> m_aGrids;

public:

	Grid* GetGrid() { return m_pGrid; };
	AgentManager* GetAgentManager() { return m_pAgents; };
	GameManager* GetGM() { return m_pGm; };

	void OnInitialize() override;
	void OnEvent(const sf::Event& event) override;
	void OnUpdate() override;

	friend class GridManager;
};
