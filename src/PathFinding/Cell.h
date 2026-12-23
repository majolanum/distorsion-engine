#pragma once
#include "Vector2i.h"

struct Cell
{
	Vector2i m_CellCoordinate;
	bool containWall = false;

	Cell() = default;
	Cell(Vector2i coordinate, bool isWall) { m_CellCoordinate = coordinate;  containWall = isWall; }

	bool Is(Vector2i coordinate) const;
};

