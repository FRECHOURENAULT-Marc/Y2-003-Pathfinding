#pragma once
#include "GCSR.h"
#include <vector>

struct Tile;
struct Grid;
struct GridCoord;

template <typename T>
struct Node;

namespace TILE_COLOR {
	static gce::Vector3f32 FLOOR_0 = gce::Vector3f32(0.0f, 100.0f / 255.0f, 0.0f);
	static gce::Vector3f32 FLOOR_1 = gce::Vector3f32(25.0f / 255.0f, 175.0f / 255.0f, 25.0f / 255.0f);
	static gce::Vector3f32 FLOOR_2 = gce::Vector3f32(50.0f / 255.0f, 255.0f / 255.0f, 50.0f / 255.0f);
	static gce::Vector3f32 HOLE = gce::Vector3f32(150.0f / 255.0f, 0.0f, 150.0f / 255.0f);
	static gce::Vector3f32 VISITED = gce::Vector3f32(0.0f, 0.0f, 128.0f / 255.0f);
	static gce::Vector3f32 PATH = gce::Vector3f32(0.0f, 128.0f / 255.0f, 0.0f);
}

namespace Utils
{
	bool Normalize(gce::Vector3f32& vector);
	float GetDistance(gce::Vector3f32 pos1, gce::Vector3f32 pos2);
	//float GetAngleDegree(const sf::Vector2f& v1, const sf::Vector2f& v2);

	//Test if the position is in the window
	bool IsInWindow(gce::Vector2f32& vector);
	bool IsInGrid(Grid* pGrid, GridCoord coord);

	bool ComparatorTotalCost(Node<Tile>* n1, Node<Tile>* n2);

	Node<Tile>* GetNode(std::vector<Node<Tile>*>& aNodes, Tile* pTile);
	void BuildNodeGraph(Grid* pGrid, std::vector<Node<Tile>*>& aNodes);
}