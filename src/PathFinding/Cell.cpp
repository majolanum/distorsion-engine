#include "Cell.h"

bool Cell::Is(Vector2i coordinate) const
{
    return (coordinate == m_CellCoordinate);
}
