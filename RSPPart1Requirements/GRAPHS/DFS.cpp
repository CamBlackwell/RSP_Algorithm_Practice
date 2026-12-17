#include <iostream>
#include <unordered_set>
#include <vector>
using namespace std;

void recursiveDFS(vector<vector<int>> &adj, unordered_set<int> &visited,
                  int position) {
  visited.insert(position);
  cout << "currently viewing: " << position << endl;

  for (int i : adj[position]) {
    if (visited.find(i) == visited.end()) {
      cout << "Going to node" << i << endl;
      recursiveDFS(adj, visited, i);
    } else {
      cout << "vertex already visited" << endl;
    }
  }
}

int main() {
  unordered_set<int> visited;
  vector<vector<int>> adjacencyList = {{1, 2}, {2}, {1, 0}};

  recursiveDFS(adjacencyList, visited, 0);
  return 0;
}
