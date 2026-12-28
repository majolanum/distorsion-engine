#pragma once
#include <list>
#include <vector>
#include "Vector2i.h"

struct Cell;

template<typename T>
struct Node;

class Grid
{
	std::vector<Node<Cell*>*> m_Grid;

	Vector2i m_GridSize;
	void SetNeighbors();

public:
	Node<Cell*>* GetNode(Vector2i nodeCordinate);
	void Init(Vector2i gridSize);

	std::list<Node<Cell*>*>GetGridList();
	std::vector<Node<Cell*>*> GetGrid() { return m_Grid; }
};

