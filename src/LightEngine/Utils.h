#pragma once

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>
#include <iostream>
#include <vector>
#include <typeinfo>

#define DEBUG_MODE false
#define GRID_OUTLINE false * DEBUG_MODE
#define TILE_ISOCCUPIED false * DEBUG_MODE
#define PATH_VISITED false * DEBUG_MODE
#define PATH_DIRECTION false * DEBUG_MODE

#define AGENT_MOVE_SPEED 2.0f

struct Tile;
struct Grid;
struct GridCoord;

template <typename T>
struct Node;

namespace TILE_COLOR {
	static sf::Color FLOOR_0 = sf::Color(0, 100, 0);
	static sf::Color FLOOR_1 = sf::Color(15, 150, 15);
	static sf::Color FLOOR_2 = sf::Color(30, 200, 30);
	static sf::Color FLOOR_3 = sf::Color(50, 255, 50);
	static sf::Color HOLE = sf::Color(150, 0, 150);
	static sf::Color VISITED = sf::Color(128, 0, 64);
	static sf::Color PATH = sf::Color(64, 64, 255);
	static sf::Color WAYPOINT = sf::Color(16, 16, 128);
}

namespace Utils
{
	bool Normalize(sf::Vector2f& vector);
	float GetDistance(int x1, int y1, int x2, int y2);
	float GetAngleDegree(const sf::Vector2f& v1, const sf::Vector2f& v2);

	/// <summary>
	/// Print text in console with addiotionnal information like class name and ptr value
	/// </summary>
	/// <typeparam name="T"></typeparam>
	/// <param name="textToPrint"></param>
	/// <param name="pObject"></param>
	/// <param name="printPtr"></param>
	template<typename T>
	void Print(const char* textToPrint, T* pObject, bool printPtr = false);
	template<typename T>
	void Print(std::string textToPrint, T* pObject, bool printPtr = false);

	bool IsInWindow(sf::Vector2f& vector);
	bool IsInGrid(Grid* pGrid, GridCoord coord);
	bool ComparatorTotalCost(Node<Tile>* n1, Node<Tile>* n2);

	Node<Tile>* GetNode(std::vector<Node<Tile>*>& aNodes, Tile* pTile);

	void SetTileColor(Tile* tile, sf::Color toAdd = sf::Color::Black);
	void SetTileColor(Tile* tile, char symbol);

	Tile* GetMouseTile();


	template<typename T>
	void Print(const char* textToPrint, T* pObject, bool printPtr)
	{
		if (DEBUG_MODE == false)
			return;

		if (printPtr) {
			std::cout << "[ " << typeid(*pObject).name() << " : " << pObject << " ] " << textToPrint << std::endl;
			return;
		}
		std::cout << "[ " << typeid(*pObject).name() << " ] " << textToPrint << std::endl;
	}
	template<typename T>
	void Print(std::string textToPrint, T* pObject, bool printPtr)
	{
		Print<T>(textToPrint.c_str(), pObject, printPtr);
	}
}