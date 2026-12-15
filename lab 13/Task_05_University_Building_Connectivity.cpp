#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<int> adj[5];
    bool visited[5] = {};

    void dfs(int u) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v])
                dfs(v);
        }
    }

public:
    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void check() {
        dfs(0);
        for (int i = 0; i < 5; i++) {
            if (!visited[i]) {
                cout << "Graph is Disconnected";
                return;
            }
        }
        cout << "Graph is Connected";
    }
};

int main() {
    Graph g;
    g.addRoad(0, 1);
    g.addRoad(1, 2);
    g.addRoad(2, 3);
    g.addRoad(3, 4);
    g.check();
    return 0;
}
