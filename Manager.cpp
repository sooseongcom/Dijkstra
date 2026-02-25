#include "Manager.h"

Manager::~Manager() {
	if (graph != nullptr) {
		delete graph;
	}
}

int Manager::load(string filepath) {
	string gType = "";			//the type of graph
	int size = 0;				//for MatrixGraph
	string temp = "";
	string dType = "";			//the type of data
	size_t startpos, endpos;	//the position of str.find()
	int from = 0, to = 0, weight = 0;

	ifstream fin;
	fin.open(filepath);
	if (!fin) {
		return -101;
	}

	if (graph != nullptr) {
		delete graph;
	}

	getline(fin, gType);

	if (gType == "L") {
		graph = new ListGraph;

		while (getline(fin, temp)) {
			endpos = temp.find(' ');
			dType = temp.substr(0, endpos);
			startpos = endpos + 1;

			if (dType == "v") {			//vertex
				from = stoi(temp.substr(startpos));
			}
			else if (dType == "e") {	//edge
				endpos = temp.find(' ', startpos);
				to = stoi(temp.substr(startpos, endpos - startpos));
				startpos = endpos;
				weight = stoi(temp.substr(startpos));

				graph->insertEdge(from, to, weight);
			}
			else {
				fin.close();
				return -103;
			}
		}
	}
	else if (gType == "M") {
		getline(fin, temp);
		size = stoi(temp);
		graph = new MatrixGraph(size);

		for (int i = 0; i < size; i++) {
			getline(fin, temp);
			endpos = temp.find(' ');
			weight = stoi(temp.substr(0, endpos));

			if (weight == 0) {
				graph->insertEdge(i, 0, MAX);
			}
			else {
				graph->insertEdge(i, 0, weight);
			}

			startpos = endpos + 1;

			for (int j = 1; j < size; j++) {
				endpos = temp.find(' ', startpos);
				weight = stoi(temp.substr(startpos, endpos - startpos));

				if (weight == 0) {
					graph->insertEdge(i, j, MAX);
				}
				else {
					graph->insertEdge(i, j, weight);
				}

				startpos = endpos + 1;
			}
		}
	}
	else {
		fin.close();
		return -102;
	}

	fin.close();
	return 0;
}

void Manager::print() {
	if (graph == nullptr) {
		cout << "Load graph first." << endl;
	}
	else {
		cout << graph->printGraph();
	}
}

int Manager::dijkstra(int vertex) {
	if (graph == nullptr) {
		return -201;
	}
	else {
		graph->dijkstra(vertex);
	}
	
	return 0;
}

void Manager::shortestPath(int start, int end) {
	vector<int> path;
	int dist = 0;	//distance

	if (graph == nullptr) {
		cout << "Load graph first." << endl;
	}
	else {
		graph->shortestPath(start, end, &path);

		if (path.empty() || graph->getDistance(end) >= MAX) {
			cout << "X" << endl;	//can't go from start to end
		}
		else {
			for (int i = 0; i < path.size(); i++) {
				cout << path[i] << ' ';
			}

			cout << "(" << graph->getDistance(end) << ")" << endl;
		}
	}
}