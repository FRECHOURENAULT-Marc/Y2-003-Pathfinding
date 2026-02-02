#include <iostream>

#include "Tile.h"
#include "Utils.h"

Tile::Tile()
{
	m_pCube = new sr::Cube();
	GameManager::Get()->DrawGeometry(m_pCube);
}

gce::Vector3f32 Tile::GetWorldPos()
{
	return GridCoord::ToWorldCoord(m_coord, m_size);
}

void Tile::SetColor(gce::Vector3f32 color)
{
	m_pCube->SetColor(color);
	mColor = color;
}
