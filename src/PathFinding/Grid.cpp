#include "Grid.h"
#include "Cell.h"
#include "Node.h"

void Grid::Init(Vector2i gridSize)
{
	m_GridSize = gridSize;
	Vector2i newCellCoordinates;

	int totalSize = m_GridSize.x * m_GridSize.y;

	for (int i = 0; i < totalSize; i++)
	{
		newCellCoordinates.x = i % gridSize.x;
		newCellCoordinates.y = i / gridSize.x;

		Cell* newCell = new Cell(newCellCoordinates, false);

		Node<Cell*>* newNode = new Node<Cell*>();
		newNode->info = newCell;
		newNode->cost = 1;

		m_Grid.push_back(newNode);
	}
	SetNeighbors();
}

std::list<Node<Cell*>*> Grid::GetGridList()
{
	std::list<Node<Cell*>*>temp;
	for (Node<Cell*>* node : m_Grid)
		temp.push_back(node);
	return temp;
}

void Grid::SetNeighbors()
{
	Vector2i topNeighborCellCoordinates;
	Vector2i leftNeighborCellCoordinates;

	for (int i = m_Grid.size() - 1; i >= 0; i--)
	{
		Vector2i cellCoordinates = m_Grid[i]->info->m_CellCoordinate;

		topNeighborCellCoordinates = cellCoordinates;
		topNeighborCellCoordinates.row -= 1;

		leftNeighborCellCoordinates = cellCoordinates;
		leftNeighborCellCoordinates.col -= 1;

		for (Node<Cell*>* node : m_Grid)
		{
			if (node->info->Is(topNeighborCellCoordinates))
			{
				node->m_Neighbors.push_back(m_Grid[i]);
				m_Grid[i]->m_Neighbors.push_back(node);
			}

			else if (node->info->Is(leftNeighborCellCoordinates))
			{
				node->m_Neighbors.push_back(m_Grid[i]);
				m_Grid[i]->m_Neighbors.push_back(node);
			}
		}
	}
}

Node<Cell*>* Grid::GetNode(Vector2i nodeCordinate)
{
	for (Node<Cell*>* node : m_Grid)
	{
		if (node->info->Is(nodeCordinate))
			return node;
	}
	return nullptr;
}
