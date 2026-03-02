If you need Korean(한국어) explanation, go to <https://sooseongcom.com/post/dijkstra>.

# Dijkstra Algorithm
This is Dijkstra Algorithm implemented by C++ today I learned(TIL).

## How to Build
\1. Clone this repository.\
\2. Run ```make```.\
\3. Run ```.\run```.

## Commands
* ```load <filepath>```: Load graph file(.txt).
* ```print```: Print the graph.
* ```shortestPath <start vertex> <destination vertex>```: Search the shortest Path from ```<start vertex>``` to ```<destination vertex>```.

## Files
* **.gitignore**: Ignore x64(folder), *.vcxproj, *.vcxproj.filters, *.vcxproj.user, *.txt, *.o, run
* **Graph.cpp**: the members of Graph
* **Graph.h**: the class for graph
* **LICENSE**: MIT License
* **ListGraph.cpp**: the members of ListGraph
* **ListGraph.h**: the class for list graph
* **main.cpp**: main function taking charge of console
* **makefile**: the file for building using make
* **Manager.cpp**: the members of Manager
* **Manager.h**: the class for running functions
* **MatrixGraph.cpp**: the members of MatrixGraph
* **MatrixGraph.h**: the class for matrix graph

## Input File
Make your graph file with **.txt**.

### List Graph
```txt
L
v 0
e 1 2
e 2 5
e 3 1
v 1
e 2 3
e 3 3
v 2
e 1 3
e 5 2
v 3
e 2 4
e 4 1
v 4
e 2 2
e 5 1
v 5
e 5 0
```
[Line 1]\
**L** means List Graph.

[Line 2~]
* ```v <from>```: Make vertex and select it.
* ```e <to> <weight>```: Make edge from selected vertex(```<from>```) to ```<to>```. Distance is ```<weight>```.
* If a vertex has some edges, you can omit the edge whose length is 0. However, if a vertex has no edges, you have to write the edge starting at the vertex whose length is 0.

### Matrix Graph
```txt
M
6
0 2 5 1 0 0
0 0 3 3 0 0
0 3 0 0 2 0
0 0 4 0 1 0
0 0 2 0 0 1
0 0 0 0 0 0
```
[Line 1]\
**M** means Matrix Graph.

[Line 2]\
Write the number of vertexes.

[Line 3~]\
Write the matrix graph.

## About Dijkstra Algorithm
Dijkstra Algorithm is single source / all destinations algorithm. Edges have direction.

```cpp
//Graph.cpp Line 12~46
int Graph::dijkstra(int vertex) {
	arraysInit();	//Init dist, prev, visited

	map<int, int> adjacentEdges;
	getAdjacentEdges(vertex, &adjacentEdges);
	
	for (auto iter = adjacentEdges.begin(); iter != adjacentEdges.end(); iter++) {
		setVisited(iter->first, false);
		setDistance(iter->first, iter->second);
		setPrev(iter->first, vertex);
	}

	setVisited(vertex, true);
	setDistance(vertex, 0);
	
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
	}

	return 0;
}
```

[Line 3]\
![Dijkstra init](https://sooseongcom.com/assets/images/20260302/1.png)\
```dist``` and ```prev``` are int array while ```visited``` is bool array.

[Line 8~12]\
![Dijkstra-0](https://sooseongcom.com/assets/images/20260302/2.png)\
Init the distance of start vertex 0. Using the information of adjacent edges, update distances and paths.

[Line 17~33]\
![Dijkstra-3](https://sooseongcom.com/assets/images/20260302/3.png)\
Choose the nearest vertex not visited. It is 3.\
<span style="color: #ff00ff">visited[3]=true;</span>\
Adjacent edges are to go to vertex 2 and 4.\
2: 5==1+4 ⇒ dist[2] and prev[2] maintained\
4: MAX>1+1 ⇒ <span style="color: #00b050">dist[4]=2;</span> <span style="color: #0000ff">prev[4]=3;</span>

Repeat this until all vertexes are visited. Continuously,

![Dijkstra-1](https://sooseongcom.com/assets/images/20260302/4.png)\
The nearest vertex not visited is 1.\
<span style="color: #ff00ff">visited[1]=true;</span>\
Adjacent edge is to go to vertex 2.(To go to vertex 3 is already visited.)\
5==2+3, so dist[2] and prev[2] are maintained.

![Dijkstra-4](https://sooseongcom.com/assets/images/20260302/5.png)\
The nearest vertex not visited is 4.\
<span style="color: #ff00ff">visited[4]=true;</span>\
Adjacent edges are to go to vertex 2 and 5.\
2: 5>2+2 ⇒ <span style="color: #00b050">dist[2]=4;</span> <span style="color: #0000ff">prev[2]=4;</span>\
5: MAX>2+1 ⇒ <span style="color: #00b050">dist[5]=3;</span> <span style="color: #0000ff">prev[5]=4;</span>

![Dijkstra-5](https://sooseongcom.com/assets/images/20260302/6.png)\
The nearest vertex not visited is 5.\
<span style="color: #ff00ff">visited[5]=true;</span>\
There isn't adjacent edge.(To go to vertex 2 and 4 are reverse.)

![Dijkstra-2](https://sooseongcom.com/assets/images/20260302/7.png)\
The nearest vertex not visited is 2.\
<span style="color: #ff00ff">visited[2]=true;</span>\
There isn't vertex not visited anymore.

Then, choose() function returns -1 or visited vertex.\
Line 19, **if (u == -1 || getVisited(u) == true) break;**

## Reference
1\) KWiOS. 2022. "최단경로 - 다익스트라 알고리즘", KWiOS0101. (2026. 02. 25. 방문). <https://kwios0101.tistory.com/71>