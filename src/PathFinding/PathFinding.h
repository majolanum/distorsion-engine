#pragma once
#include <list>

template<typename T>
struct Node;

template<typename T>
struct Path
{
	bool found;
	std::list<Node<T>*> path;
};

template<typename T>
class PathFinding
{
	std::list<Node<T>*> remainingNode;
	static PathFinding<T>* instance;

	bool FindPath(std::list<Node<T>*> grid, Node<T>* start, Node<T>* end );
	void AddNewNode(Node<T>* currentNode, Node<T>* neighborNode);
	void ClearPath(std::list<Node<T>*> grid);

public:
	static PathFinding<T>* Get();
	Path<T> GetPath(std::list<Node<T>*> grid, Node<T>* start, Node<T>* end);
};

#include "PathFinding.inl"
