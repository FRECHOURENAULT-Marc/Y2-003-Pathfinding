#include "GridCoord.h"

GridCoord::GridCoord(int _col, int _line, int _height)
{
	col = _col;
	line = _line;
	height = _height;
}

GridCoord GridCoord::ToGridCoord(gce::Vector3f32 worldPos, int size)
{
	return GridCoord(worldPos.x / size, worldPos.y / size, worldPos.z /size);
}

gce::Vector3f32 GridCoord::ToWorldCoord(GridCoord gridPos, int size)
{
	return gce::Vector3f32(gridPos.col * size + size / 2.0f, gridPos.line * size + size / 2.0f, gridPos.height * size + size / 2.0f);
}

bool GridCoord::operator==(GridCoord gridPos)
{
	if (col != gridPos.col || line != gridPos.line || height != gridPos.height)
		return false;

	return true;
}
