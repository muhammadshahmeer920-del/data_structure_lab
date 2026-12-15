#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<int> adj[7];
    bool visited[7] = {};

    void dfs(int u) {
        visited[u] = true;
        cout << "Building " << u << endl;
        for (int v : adj[u]) {
            if (!visited[v])
                dfs(v);
        }
    }

public:
    void addConnection(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void displayDFS(int start) {
        dfs(start);
    }
};

int main() {
    Graph g;
    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(1, 4);
    g.addConnection(2, 5);
    g.addConnection(5, 6);
    g.displayDFS(0);
    return 0;
}
