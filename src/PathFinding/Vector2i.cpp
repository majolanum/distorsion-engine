#include "Vector2i.h"

Vector2i& Vector2i::operator=(const Vector2f& other)
{
	Vector2i temp;
	temp.x = other.x; temp.y = other.y;
	return temp;
}

bool Vector2i::operator==(const Vector2i& other) const
{
	return { x == other.x && y == other.y };
}
