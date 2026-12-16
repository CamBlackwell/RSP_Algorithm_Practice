#include <iostream>
#include <vector>
using namespace std;

#define MAXV 100 // max number of vertices

struct Edge {
  int weight;
  int destination;
  Edge(int w, int d) : weight(w), destination(d) {};
};

struct Vertex {
  string info;
  vector<Edge> connectedEdges;

  Vertex(string i) : info(i) {};

  void addEdge(const vector<int> &destinations, int weight) {
    for (int d : destinations) {
      connectedEdges.push_back(Edge(weight, d));
    }
  }
};

string getVertexInfo() {
  string info;
  cout << "please input new vertex info: ";
  cin >> info;
  return info;
}

vector<int> getConnections() {
  bool loop = true;
  int inp;
  vector<int> connections;

  cout << "please input the connections this vertex has: " << endl;
  cout << "input integers input - 1 to quit " << endl;
  while (loop) {
    cout << "Connection: ";
    cin >> inp;
    if (inp == -1) {
      cout << "All Done!" << endl;
      loop = false;
    } else {
      connections.push_back(inp);
    }
  }
  return connections;
}

struct Graph {
  vector<Vertex> vertexList;
  int vertexCount;

  Graph() : vertexCount(0) {};

  void addVertex() {
    string info = getVertexInfo();
    vector<int> connections = getConnections();
    vertexList.push_back(Vertex(info));
    vertexList[vertexCount].addEdge(connections, 1);
    vertexCount++;
  }
  void printVertexConnections(Vertex v) {
    int counter = 0;
    for (Edge &e : v.connectedEdges) {
      cout << "Edge: " << counter << ": Connected to vertex: " << e.destination
           << endl;
      counter++;
    }
  }

  void printGraph() {
    cout << "there are " << vertexCount << " vertices" << endl;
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
  while (loop) {
    cout << "want to add another vertex? ";
    cin >> yn;
    if (yn == "y" || yn == "Y") {
      graph.addVertex();
    } else {
      cout << "No more vertices" << endl;
      loop = false;
    }
  }
  graph.printGraph();

  return 0;
}
