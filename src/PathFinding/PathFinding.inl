#include "PathFinding.h"
#include "Node.h"

#include <xutility>

template<typename T>
inline PathFinding<T>* PathFinding<T>::instance = nullptr;

template<typename T>
inline PathFinding<T>* PathFinding<T>::Get()
{
	if (instance == nullptr)
		instance = new PathFinding<T>;
	return instance;
}

template<typename T>
inline void PathFinding<T>::AddNewNode(Node<T>* currentNode, Node<T>* neighborNode)
{
	int heightDifference = currentNode->height - neighborNode->height;

	int cost = currentNode->cost + heightDifference + 1;
	if (neighborNode->added && cost >= neighborNode->cost)
		return;

	if (neighborNode->added)
		remainingNode.erase(std::find(remainingNode.begin(), remainingNode.end(), neighborNode));
	else
		neighborNode->added = true;

	neighborNode->cost = cost;
	neighborNode->preNode = currentNode;

	auto it = remainingNode.begin();
	for (;it != remainingNode.end(); it++)
		if ((*it)->cost > cost)
			break;

	remainingNode.emplace(it, neighborNode);
}

template<typename T>
inline void PathFinding<T>::ClearPath(std::list<Node<T>*> grid)
{
	for (Node<T>* node : grid)
		if (node->added) node->added = false;

	remainingNode.clear();
}

template<typename T>
inline bool PathFinding<T>::FindPath(std::list<Node<T>*> grid, Node<T>* start, Node<T>* end)
{
	Node<T>* actualNode = start;
	actualNode->added = true;
	while (actualNode != end)
	{
		for (Node<T>* neighbor : actualNode->m_Neighbors)
			AddNewNode(actualNode, neighbor);
		remainingNode.pop_front();
		actualNode = remainingNode.front();
	}

	return true;
}

template<typename T>
inline Path<T> PathFinding<T>::GetPath(std::list<Node<T>*> grid, Node<T>* start, Node<T>* end)
{
	Path<T> path;
	path.found = false;

	if (FindPath(grid, start, end))
	{
		path.found = true;
		Node<T>* node = end;
		while (node->preNode != nullptr)
		{
			path.path.push_front(node);
			node = node->preNode;
		}
		ClearPath(grid);
	}

	return path;
}
