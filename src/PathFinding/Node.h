#pragma once

#include <vector>

template <typename T>
struct Node
{
	T info;
	int m_Cost = 0;
	bool isAccessible = true;

	std::vector<Node<T>*> m_Neighbors;
};

