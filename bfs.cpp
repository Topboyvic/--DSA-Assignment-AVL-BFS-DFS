#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// Breadth-First Search visits nearby vertices before moving further away.
void BFS(const vector<vector<int>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    queue<int> waiting;

    visited[start] = true;
    waiting.push(start);

    cout << "BFS order: ";

    while (!waiting.empty()) {
        int current = waiting.front();
        waiting.pop();

        cout << current << " ";

        // Add every neighbour that has not been visited yet.
        for (int neighbour : graph[current]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                waiting.push(neighbour);
            }
        }
    }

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

    BFS(graph, start);
    return 0;
}
