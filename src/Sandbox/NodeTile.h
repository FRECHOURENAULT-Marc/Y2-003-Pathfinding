#pragma once

#include <vector>

struct Tile;

template <typename T>
struct Node
{
	T* data = nullptr;

	bool isVisited = false;
	bool isWalkable = true;
	bool isPath = false;

	int distToStart = INT_MAX;
	int distToTarget = 0;
	int totalCost = 0;

	Node* cameFrom = nullptr;

	std::vector<Node*> neighbors;

	Node(bool _isVisited = false, bool _isWalkable = true);
};

template<typename T>
inline Node<T>::Node(bool _isVisited, bool _isWalkable)
{
	isVisited = _isVisited;
	isWalkable = _isWalkable;
};

