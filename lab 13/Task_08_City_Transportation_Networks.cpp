#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<int> adj[7];
    bool visited[7] = {};

    void dfs(int u) {
        visited[u] = true;
        cout << u << " ";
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

    void displayComponents() {
        int count = 0;
        for (int i = 0; i < 7; i++) {
            if (!visited[i]) {
                count++;
                cout << "Network " << count << ": ";
                dfs(i);
                cout << endl;
            }
        }
        cout << "Total Networks: " << count;
    }
};

int main() {
    Graph g;
    g.addRoad(0, 1);
    g.addRoad(1, 2);
    g.addRoad(3, 4);
    g.addRoad(5, 6);
    g.displayComponents();
    return 0;
}
