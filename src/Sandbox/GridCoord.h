#pragma once

#include "GCSR.h"

struct GridCoord
{
	int col;
	int line;
	int height;

	GridCoord() = default;
	GridCoord(int _col, int _line, int _height);

	static GridCoord ToGridCoord(gce::Vector3f32 worldPos, int size);
	static gce::Vector3f32 ToWorldCoord(GridCoord gridPos, int size);

	bool operator==(GridCoord gridPos);

};

