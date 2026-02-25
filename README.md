If you need Korean(한국어) explanation, go to <https://sooseongcom.com/post/dijkstra>.

# Dijkstra Algorithm
This is Dijkstra Algorithm implemented by C++ today I learned(TIL).

## 1\. How to Build
1.1. Clone this repository.\
1.2. Run ```make```.\
1.3. Run ```.\run```.

## 2\. Commands
* ```load <filepath>```: Load graph file(.txt).
* ```print```: Print the graph.
* ```shortestPath <start vertex> <destination vertex>```: Search the shortest Path from ```<start vertex>``` to ```<destination vertex>```.

## 3\. Files
* **.gitignore**: Ignore x64(folder), *.vcxproj, *.vcxproj.filters, *.vcxproj.user, *.txt, *.o, run
* **Graph.cpp**: the members of Graph
* **Graph.h**: the class for graph
* **ListGraph.cpp**: the members of ListGraph
* **ListGraph.h**: the class for list graph
* **main.cpp**: main function taking charge of console
* **makefile**: the file for compilation using make
* **Manager.cpp**: the members of Manager
* **Manager.h**: the class for running functions
* **MatrixGraph.cpp**: the members of MatrixGraph
* **MatrixGraph.h**: the class for matrix graph

## 4\. Input File
Make your graph file with **.txt**.

### 4.1. List Graph
```txt
L
v 0
e 1 6
e 2 2
v 1
e 3 5
v 2
e 1 7
e 4 3
e 5 8
v 3
e 6 3
v 4
e 3 4
v 5
e 6 1
v 6
e 4 10
```
[Line 1]\
**L** means List Graph.

[Line 2~]\
* ```v <from>```: Make vertex and select it.
* ```e <to> <weight>```: Make edge from selected vertex(```<from>```) to ```<to>```. Distance is ```<weight>```.

### 4.2. Matrix Graph
```txt
M
7
0 6 2 0 0 0 0
0 0 0 5 0 0 0
0 7 0 0 3 8 0
0 0 0 0 0 0 3
0 0 0 4 0 0 0
0 0 0 0 0 0 1
0 0 0 0 10 0 0
```
[Line 1]\
**M** means Matrix Graph.

[Line 2]\
Write the number of vertexes.

[Line 3~]\
Write the matrix graph.

## 5\. About Dijkstra Algorithm
4.1. Init the distance of start vertex 0.\
4.2. Choose the nearest vertex not visited.\
4.3. Using the information of adjacent edges, update distances and paths.\
4.4. Repeat 4.2~4.3 until all vertexes are visited.

## 6\. Reference
1\) KWiOS. 2022. "최단경로 - 다익스트라 알고리즘", KWiOS0101. (2026. 02. 25. 방문). https://kwios0101.tistory.com/71