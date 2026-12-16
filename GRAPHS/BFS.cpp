#include <iostream>
#include <queue>
#include <unordered_set>
#include <vector>

using namespace std;

void BFS(vector<vector<int>> adj, int start) {
  queue<int> q;
  unordered_set<int> visited;

  visited.insert(start);
  q.push(start);

  while (!q.empty()) {
    int currentv = q.front();
    q.pop();
    cout << "visited vertex: " << currentv << endl;

    for (int neighbour : adj[currentv]) {
      if (visited.find(neighbour) == visited.end()) {
        visited.insert(neighbour);
        q.push(neighbour);
        cout << "Added " << neighbour << " to the queue" << endl;
      } else {
        cout << neighbour << " node already visited" << endl;
      }
    }
  }
}

void printAdjList(vector<vector<int>> adjacencyList) {
  for (int i = 0; i < adjacencyList.size(); i++) {
    cout << "Vertex :" << i << endl;
    for (int j = 0; j < adjacencyList[i].size(); j++) {
      cout << "   edge :" << adjacencyList[i][j] << endl;
    }
  }
}

int main() {
  int vectorCount = 5;
  vector<vector<int>> adjacencyList = {{1, 2}, {2}, {1, 0}};
  // printAdjList(adjacencyList);

  BFS(adjacencyList, 0);

  return 0;
}
