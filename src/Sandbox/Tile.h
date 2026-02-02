#pragma once
#include "Entity.h"
#include "GridCoord.h"

struct Tile
{
	GridCoord m_coord = { 0, 0, 0 };
	float m_size = 0.0f;
	
	bool m_isAgent = false;
	bool m_isHole = false;
	bool isOccuped = false;

	sr::Cube* m_pCube = nullptr;
	gce::Vector3f32 mColor = gce::Vector3f32(0.0f, 0.0f, 0.0f);

	Tile();

	//Convert line and column index into world positon
	gce::Vector3f32 GetWorldPos();
	void SetColor(gce::Vector3f32 color);
};

