#ifndef MAPGRAPH
#define MAPGRAPH
#include "Graph.h"

class ListGraph : public Graph {
private:
	map<int, map<int, int>> list;	//<vertex, adjacentEdges>
	map<int, int> dist, prev;	//for Dijkstra
	map<int, bool> visited;			//for Dijkstra

public:
	ListGraph();	//MapGraph(int inpSize);
	virtual ~ListGraph();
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