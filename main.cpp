#include <iostream>
#include <vector>
#include "Manager.h"

using namespace std;

int main()
{
	Manager manager;
	string cmdfull = "";
	vector<string> cmd;
	size_t startpos = 0, endpos = 0;	//the position of str.find()
	int errorcode = 0;

	cout << "Graph Search" << endl;
	cout << "============================\n" << endl;
	cout << ">> ";

	while (getline(cin, cmdfull)) {
		endpos = cmdfull.find(' ');
		cmd.push_back(cmdfull.substr(0, endpos));
		startpos = endpos + 1;

		while (endpos != string::npos) {
			endpos = cmdfull.find(' ', startpos);

			cmd.push_back(cmdfull.substr(startpos, endpos - startpos));
			startpos = endpos + 1;
		}

		if (cmd[0] == "load") {
			if (cmd.size() < 2) {
				cout << "This command needs the path of file.\n"
					<< "load <filepath>\n"
					<< "ex) load graph.txt" << endl;
			}
			else {
				errorcode = -manager.load(cmd[1]);

				switch (errorcode) {
				case 101:
					cout << "Error" << errorcode << '\n'
						<< "Cannot read file." << endl;
					break;
				case 102:
					cout << "Error" << errorcode << '\n'
						<< "Wrong graph type.\n"
						<< "Correct type: \"L\" for adjacent list, or \"M\" for adjacent matrix" << endl;
					break;
				case 103:
					cout << "Error" << errorcode << '\n'
						<< "Wrong text." << endl;
					break;
				default:
					cout << "load succeed" << endl;
					break;
				}
			}
		}
		else if (cmd[0] == "print") {
			manager.print();
		}
		else if (cmd[0] == "shortestPath") {
			if (cmd.size() < 3) {
				cout << "This command needs more arguments.\n"
					<< "shortestPath <start vertex> <destination vertex>\n"
					<< "ex) shortestPath 0 1" << endl;
			}
			else {
				manager.shortestPath(stoi(cmd[1]), stoi(cmd[2]));
			}
		}
		else if (cmd[0] == "exit") {
			break;
		}
		else {
			cout << "Command \"" << cmd[0] << "\" does not exist." << endl;
		}

		cmd.clear();
		cout << ">> ";
	}

	return 0;
}