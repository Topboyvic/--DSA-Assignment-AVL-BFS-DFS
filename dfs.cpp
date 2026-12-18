#include <iostream>
#include <vector>
using namespace std;

// DFS follows one path as far as it can before going back.
void DFSVisit(const vector<vector<int>>& graph, int current,
              vector<bool>& visited) {
    visited[current] = true;
    cout << current << " ";

    // Visit each neighbour that has not been visited.
    for (int neighbour : graph[current]) {
        if (!visited[neighbour]) {
            DFSVisit(graph, neighbour, visited);
        }
    }
}

void DFS(const vector<vector<int>>& graph, int start) {
    vector<bool> visited(graph.size(), false);

    cout << "DFS order: ";
    DFSVisit(graph, start, visited);
    cout << endl;
}

int main() {
    int vertices, edges;

    cout << "Enter the number of vertices and edges: ";
    cin >> vertices >> edges;

    if (vertices <= 0) {
        cout << "The graph must have at least one vertex." << endl;
        return 1;
    }

    vector<vector<int>> graph(vertices);

    cout << "Enter each edge (for example, 0 1):" << endl;
    for (int i = 0; i < edges; i++) {
        int first, second;
        cin >> first >> second;

        if (first < 0 || first >= vertices || second < 0 || second >= vertices) {
            cout << "Invalid edge. Use vertices from 0 to " << vertices - 1 << "." << endl;
            return 1;
        }

        graph[first].push_back(second);
        graph[second].push_back(first); // This makes the graph undirected.
    }

    int start;
    cout << "Enter the starting vertex: ";
    cin >> start;

    if (start < 0 || start >= vertices) {
        cout << "Invalid starting vertex." << endl;
        return 1;
    }

    DFS(graph, start);
    return 0;
}
