#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<int> adj[6];
    bool visited[6] = {};

    void dfs(int u) {
        visited[u] = true;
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

    void check() {
        dfs(0);
        for (int i = 0; i < 6; i++) {
            if (!visited[i]) {
                cout << "Network is Disconnected";
                return;
            }
        }
        cout << "All Routers are Connected";
    }
};

int main() {
    Graph g;
    g.addConnection(0, 1);
    g.addConnection(1, 2);
    g.addConnection(2, 3);
    g.addConnection(3, 4);
    g.addConnection(4, 5);
    g.check();
    return 0;
}
