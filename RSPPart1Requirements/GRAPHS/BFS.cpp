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

int main() {
  int vectorCount = 5;
  vector<vector<int>> adjacencyList = {{1, 2}, {2}, {1, 0}};

  BFS(adjacencyList, 0);

  return 0;
}
