#pragma once

struct Vector2f { float x, y; };

struct Vector2i
{
	union 
	{
		int row;
		int y;
	};
	union 
	{
		int col;
		int x;
	};

	Vector2i() = default;
	/// <param name="_x">col</param>
	/// <param name="_y">row</param>
	Vector2i(int _x, int _y) { x = _x; y = _y; }


	Vector2i& operator= (const Vector2f& other);
	bool operator== (const Vector2i& other) const;

};

