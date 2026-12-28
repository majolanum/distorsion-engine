#pragma once

#include <vector>

template <typename T>
struct Node
{
	T info;
	int height = 0;
	bool isAccessible = true;

	Node<T>* preNode = nullptr;
	bool added = false;
	int cost = 0;
	

	std::vector<Node<T>*> m_Neighbors;
};

