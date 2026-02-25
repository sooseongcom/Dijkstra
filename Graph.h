#ifndef GRAPH
#define GRAPH
#include <map>
#include <string>
#include <stack>
#include <vector>

using namespace std;

#define MAX 0xfffffff

class Graph {
private:
	int size = 0;

public:
	Graph();
	virtual ~Graph();
	int getSize();
	virtual void getAdjacentEdges(int vertex, map<int, int>* m) = 0;
	virtual void insertEdge(int from, int to, int weight) = 0;
	virtual	string printGraph() = 0;
	virtual void setDistance(int vertex, int weight) = 0;
	virtual int getDistance(int vertex) = 0;
	virtual void setPrev(int vertex, int previous) = 0;
	virtual int getPrev(int vertex) = 0;
	virtual void setVisited(int vertex, bool visited) = 0;
	virtual bool getVisited(int vertex) = 0;
	int dijkstra(int vertex);
	virtual void arraysInit() = 0;	//Init dist, prev, visited
	virtual int choose() = 0;	//choose() returns a value u such that getDistance(u) = minimum getDistance(w) where visited[w]=false
	void shortestPath(int start, int dest, vector<int>* result);
};

#endif