#include "ListGraph.h"

ListGraph::ListGraph(): Graph() {
}

ListGraph::~ListGraph() {
}

void ListGraph::getAdjacentEdges(int vertex, map<int, int>* m) {
	m->clear();

	for (auto iter = list[vertex].begin(); iter != list[vertex].end(); iter++){
		m->insert(pair<int, int>(iter->first, iter->second));
	}

	return;
}

void ListGraph::insertEdge(int from, int to, int weight) {
	list[from].insert(pair<int, int>(to, weight));
	return;
}

string ListGraph::printGraph() {
	string result = "";

	for (auto iter1 = list.begin(); iter1 != list.end(); iter1++) {
		result += "[" + to_string(iter1->first) + "]";

		for (auto iter2 = iter1->second.begin(); iter2 != iter1->second.end(); iter2++) {
			result += " -> (" + to_string(iter2->first) + ", " + to_string(iter2->second) + ")";
		}

		result += "\n";
	}

	return result;
}

void ListGraph::setDistance(int vertex, int weight) {
	dist[vertex] = weight;
}

int ListGraph::getDistance(int vertex) {
	if (dist.find(vertex)!=dist.end()) {
		return dist[vertex];
	}
	else {
		return -1;
	}
}

void ListGraph::setPrev(int vertex, int previous) {
	prev[vertex] = previous;
}

int ListGraph::getPrev(int vertex) {
	if (prev.find(vertex) != prev.end()) {
		return prev[vertex];
	}
	else {	//Wrong vertex
		return -1;
	}
}

void ListGraph::setVisited(int vertex, bool isVisited) {
	visited[vertex] = isVisited;
}

bool ListGraph::getVisited(int vertex) {
	if (visited.find(vertex) != visited.end()) {
		return visited[vertex];
	}
	else {
		return false;
	}	
}

void ListGraph::arraysInit() {
	for (auto iter = list.begin(); iter != list.end(); iter++) {
		dist[iter->first] = MAX;
		prev[iter->first] = -1;
		visited[iter->first] = false;
	}
}

int ListGraph::choose() {
	int nearIdx = -1;
	
	for (auto iter = list.begin(); iter != list.end(); iter++) {
		if (visited[iter->first] == false) {
			if (nearIdx == -1 || dist[nearIdx] > dist[iter->first]) {
				nearIdx = iter->first;
			}
		}
	}

	return nearIdx;
}