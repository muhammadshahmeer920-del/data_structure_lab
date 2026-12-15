#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
    vector<pair<int, int>> adj[6];

public:
    void addRoad(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    void dijkstra(int start, int end) {
        int dist[6];
        int parent[6];

        for (int i = 0; i < 6; i++) {
            dist[i] = INT_MAX;
            parent[i] = -1;
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u])
                continue;

            for (auto edge : adj[u]) {
                int v = edge.first;
                int w = edge.second;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == INT_MAX) {
            cout << "No Route Found";
            return;
        }

        vector<int> path;
        for (int i = end; i != -1; i = parent[i])
            path.push_back(i);

        reverse(path.begin(), path.end());

        cout << "Shortest Route: ";
        for (int v : path)
            cout << v << " ";

        cout << "\nTotal Distance: " << dist[end] << " km";
    }
};

int main() {
    Graph g;
    g.addRoad(0, 1, 5);
    g.addRoad(0, 2, 3);
    g.addRoad(1, 2, 2);
    g.addRoad(1, 3, 6);
    g.addRoad(2, 4, 4);
    g.addRoad(3, 4, 2);
    g.addRoad(3, 5, 5);
    g.addRoad(4, 5, 3);
    g.dijkstra(0, 5);
    return 0;
}
