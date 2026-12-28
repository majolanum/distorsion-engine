#include <iostream>
#include "PathFinding.h"
#include "Cell.h"
#include "Grid.h"
#include "Vector2i.h"

int main()
{
	Grid* grid = new Grid();
	Vector2i size = { 9,9 };
	grid->Init(size);

	Path path = PathFinding	<Cell*>::Get()->GetPath(grid->GetGridList(), grid->GetNode({ 1,1 }), grid->GetNode({ 3,3 }));
	if (path.found)
	{
		for (Node<Cell*>* node : path.path)
			std::cout << "x : " << node->info->m_CellCoordinate.x << " y : " << node->info->m_CellCoordinate.y << std::endl;
	}
		return 0;
}