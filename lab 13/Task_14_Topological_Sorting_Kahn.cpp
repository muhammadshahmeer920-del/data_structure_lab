#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    vector<int> adj[6];
    int indegree[6] = {};

public:
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        indegree[v]++;
    }

    void topologicalSort() {
        queue<int> q;
        for (int i = 0; i < 6; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        int count = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            count++;

            for (int v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        if (count != 6)
            cout << "\nCycle Detected";
    }
};

int main() {
    Graph g;
    g.addEdge(0, 2);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(2, 4);
    g.addEdge(3, 5);
    cout << "Course Completion Order: ";
    g.topologicalSort();
    return 0;
}
