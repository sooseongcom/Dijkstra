#ifndef MANAGER
#define MANAGER
#include <iostream>
#include <fstream>
#include <string>
#include "Graph.h"
#include "ListGraph.h"
#include "MatrixGraph.h"

using namespace std;

class Manager {
private:
	Graph* graph = 0;
public:
	Manager() {};
	~Manager();
	int load(string filepath);
	void print();
	int dijkstra(int vertex);
	void shortestPath(int start, int end);
};

#endif