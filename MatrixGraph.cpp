#include "MatrixGraph.h"

MatrixGraph::MatrixGraph(int inpSize): Graph() {
	size = inpSize;
	
	matrix = new int*[inpSize];
	for (int i = 0; i < inpSize; i++) {
		matrix[i] = new int[inpSize];
	}

	dist = new int[inpSize];
	prev = new int[inpSize];
	visited = new bool[inpSize];
	for (int i = 0; i < inpSize; i++) {
		dist[i] = MAX;
		prev[i] = -1;
		visited[i] = false;
	}
}

MatrixGraph::~MatrixGraph() {
	for (int i = 0; i < size; i++) {
		delete matrix[i];
	}
	delete[] matrix;

	delete[] dist;
	delete[] prev;
}

void MatrixGraph::getAdjacentEdges(int vertex, map<int, int>* m) {
	m->clear();

	if (vertex < size) {
		for (int i = 0; i < size; i++) {
			m->insert(pair<int, int>(i, matrix[vertex][i]));
		}
	}

	return;
}

void MatrixGraph::insertEdge(int from, int to, int weight) {
	matrix[from][to] = weight;
	return;
}

string MatrixGraph::printGraph() {
	string result="";

	result += "\t";

	for (int j = 0; j < size; j++) {
		result += "[" + to_string(j) + "]\t";
	}

	result += "\n";

	for (int i = 0; i < size; i++) {
		result += "[" + to_string(i) + "]\t";

		for (int j = 0; j < size; j++) {
			if (matrix[i][j] == MAX) {
				result += "0\t";
			}
			else {
				result += to_string(matrix[i][j]) + "\t";
			}
		}

		result += "\n";
	}

	return result;
}

void MatrixGraph::setDistance(int vertex, int weight) {
	dist[vertex] = weight;
	return;
}

int MatrixGraph::getDistance(int vertex) {
	return dist[vertex];
}

void MatrixGraph::setPrev(int vertex, int previous) {
	prev[vertex] = previous;
}

int MatrixGraph::getPrev(int vertex) {
	if (vertex < size) {
		return prev[vertex];
	}
	else {	//Wrong vertex
		return -1;
	}
}

void MatrixGraph::setVisited(int vertex, bool isVisited) {
	visited[vertex] = isVisited;
}

bool MatrixGraph::getVisited(int vertex) {
	return visited[vertex];
}

void MatrixGraph::arraysInit() {
	for (int i = 0; i < size; i++) {
		dist[i] = MAX;
		prev[i] = -1;
		visited[i] = false;
	}
}

int MatrixGraph::choose() {
	int nearIdx = -1;
	
	for (int i = 0; i < size; i++) {
		if (visited[i] == false) {
			if (nearIdx == -1 || dist[nearIdx] > dist[i]) {
				nearIdx = i;
			}
		}
	}

	return nearIdx;
}