#include <iostream>
#include <vector>
using namespace std;

class Graph {
    vector<int> adj[8];
    bool visited[8] = {};

    void dfs(int u) {
        visited[u] = true;
        cout << u << " ";
        for (int v : adj[u]) {
            if (!visited[v])
                dfs(v);
        }
    }

public:
    void addFriendship(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void components() {
        int count = 0;
        for (int i = 0; i < 8; i++) {
            if (!visited[i]) {
                count++;
                cout << "Group " << count << ": ";
                dfs(i);
                cout << endl;
            }
        }
        cout << "Total Groups: " << count;
    }
};

int main() {
    Graph g;
    g.addFriendship(0, 1);
    g.addFriendship(1, 2);
    g.addFriendship(3, 4);
    g.addFriendship(5, 6);
    g.components();
    return 0;
}
