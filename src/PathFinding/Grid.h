#pragma once
#include <vector>
#include "Vector2i.h"

struct Cell;

template<typename T>
struct Node;

class Grid
{
	std::vector<Node<Cell*>*> m_Grid;

	Vector2i m_GridSize;

	void Init(Vector2i gridSize);
	void SetNeighbors();

};

