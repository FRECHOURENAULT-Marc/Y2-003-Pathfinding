#pragma once

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>
#include <vector>

struct GridCoord;
struct Tile;
class Agent;
class Grid;

class AgentManager
{
protected:
	std::vector<Agent*> m_aAgents;
	Agent* m_pSelectedAgent = nullptr;

	bool m_PreviewMode = false;

public:
	AgentManager() = default;

	Agent* CreateAgent(float radius = 40.0f, sf::Color color = sf::Color::Red);
	void DeleteAgent(Agent* agent);
	void DeleteAgent(Tile* tile);
	
	void ChangePreviewMode() { m_PreviewMode = !m_PreviewMode; };
	void AddWayPoint(Tile* pTile);
	void HideAgents();
	void ShowAgents();

	void TryToSelectAgent(sf::Vector2f& pos);
	void GoToSelectedTile(Tile* pTile);
	void StartPatrol();

	void FindPath(Tile* pDestTile);
	void RecalculatePaths();
	void UpdateTileOccupied();
};

