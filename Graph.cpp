#include "Graph.h"

Graph::Graph() {
}

Graph::~Graph() {}

int Graph::getSize() {	
	return size;
}

int Graph::dijkstra(int vertex) {
	arraysInit();

	map<int, int> adjacentEdges;
	int prevIdx = 0;

	getAdjacentEdges(vertex, &adjacentEdges);
	
	for (auto iter = adjacentEdges.begin(); iter != adjacentEdges.end(); iter++) {
		setVisited(iter->first, false);
		setDistance(iter->first, iter->second);
		setPrev(iter->first, vertex);
	}

	setVisited(vertex, true);
	setDistance(vertex, 0);
	prevIdx = vertex;
	
	while(1) {
		int u = choose();	//choose() returns a value u such that getDistance(u) = minimum getDistance(w) where visited[w]=false
		if (u == -1 || getVisited(u) == true) break;

		setVisited(u, true);
		getAdjacentEdges(u, &adjacentEdges);

		for (auto iter = adjacentEdges.begin(); iter != adjacentEdges.end(); iter++) {
			if (getVisited(iter->first) == false) {
				int u_dist = getDistance(u);
				if (getVisited(iter->first) == false && u_dist + iter->second < getDistance(iter->first)) {
					setDistance(iter->first, u_dist + iter->second);
					setPrev(iter->first, u);
				}
			}
		}

		prevIdx = u;
	}

	return 0;
}

void Graph::shortestPath(int start, int dest, vector<int>* result) {
	dijkstra(start);

	stack<int> path;
	int curr = dest;

	while (curr != start && curr != -1) {
		path.push(curr);
		curr = getPrev(curr);
	}

	if (curr == start) {
		path.push(curr);
	}
	else {	//No path
		result->clear();
		return;
	}

	while (!path.empty()) {
		result->push_back(path.top());
		path.pop();
	}

	return;
}