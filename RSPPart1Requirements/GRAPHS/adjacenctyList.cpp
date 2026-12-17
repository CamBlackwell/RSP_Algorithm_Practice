#include <iostream>
#include <vector>
using namespace std;

struct Edge {
  int weight;
  int destination;
  Edge(int d, int w) : destination(d), weight(w) {};
};

struct Vertex {
  string info;
  vector<Edge> connectedEdges;

  Vertex(string i) : info(i) {};
};

struct Graph {
  vector<Vertex> vertexList;
  bool isDirected;

  Graph(bool directed = false) : isDirected(directed) {};

  int addVertex(string info) {
    vertexList.emplace_back(Vertex(info));
    return vertexList.size() - 1;
  }

  void addEdge(int from, int to, int weight) {
    vertexList[from].connectedEdges.emplace_back(to, weight);
  }

  void printVertexConnections(Vertex &v) {
    int counter = 0;
    for (Edge &e : v.connectedEdges) {
      cout << "Edge: " << counter << ": Connected to vertex: " << e.destination
           << endl;
      counter++;
    }
  }

  void printGraph() {
    cout << "there are " << vertexList.size() << " vertices" << endl;
    for (Vertex &v : vertexList) {
      cout << "vertex with info: " << v.info << endl;
      printVertexConnections(v);
    }
  }
};

int main() {
  Graph graph;
  bool loop = true;
  string yn;
  int a = graph.addVertex("A");
  int b = graph.addVertex("B");
  int c = graph.addVertex("C");
  int d = graph.addVertex("Something different");

  graph.addEdge(a, b, 1);
  graph.addEdge(a, c, 1);
  graph.addEdge(b, d, 1);
  graph.addEdge(c, d, 1);

  graph.printGraph();

  return 0;
}
