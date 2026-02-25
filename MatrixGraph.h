#ifndef MATRIXGRAPH
#define MATRIXGRAPH
#include "Graph.h"

class MatrixGraph : public Graph {
private:
	int size = 0;
	int** matrix = 0;
	int* dist = 0, * prev = 0;	//for Dijkstra
	bool* visited = 0;				//for Dijkstra

public:
	MatrixGraph(int inpSize);
	virtual ~MatrixGraph();
	void getAdjacentEdges(int vertex, map<int, int>* m);
	void insertEdge(int from, int to, int weight);
	string printGraph();
	void setDistance(int vertex, int weight);
	int getDistance(int vertex);
	void setPrev(int vertex, int previous);
	int getPrev(int vertex);
	void setVisited(int vertex, bool visited);
	bool getVisited(int vertex);
	void arraysInit();
	int choose();
};

#endif