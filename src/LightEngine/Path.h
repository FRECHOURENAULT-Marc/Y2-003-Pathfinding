#pragma once

#include <vector>

struct Tile;
template <typename T>
struct Node;

class Grid;
class Agent;

class Path
{
	Grid* m_pGrid = nullptr;

	std::vector<Node<Tile>*> m_aNodes;
	Node<Tile>* m_pLastNode = nullptr;

	std::vector<Tile*> m_aPath;
	int m_actualPath = -1;

	std::vector<Tile*> m_aWayPoints;
	int m_actualWayPoint = -1;

	Tile* m_pDest = nullptr;
	Tile* m_pOrigin = nullptr;

	void CreateGraph(bool dodgeAgent);
	void ConstructPath();
	void ClearNodes();
	void ClearNodeAndPath();

	bool CalculatePath(Tile* origin, Tile* dest, bool dodgeAgent);
	void ReverseVector();
	void GoToNextTile();
	void GoToNextTileWayPoint();
	Tile* GetNextTileWayPoint();

public:
	Agent* m_pAgent = nullptr;
	bool m_isPathDirty = false;

	Path() = default;

	Tile* GetNextTile(bool goToNextTile = true);
	Tile* GetActualTile();
	Tile* GetPrevTile();
	int GetPathMaxIndex();
	bool HasPath();
	bool HasWayPoints();
	void SetOriginDest(Tile* origin, Tile* dest) { m_pOrigin = origin; m_pDest = dest; };
	void SetActualIndex(int index) { m_actualPath = index; };

	void FindPath(Tile* origin, Tile* dest, bool dodgeAgent = false);
	void AddWayPoint(Tile* wayPoint);

	void ShowPath();
	void ResetPath();
};

