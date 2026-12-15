#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Graph {
    string cities[5] = {"City A", "City B", "City C", "City D", "City E"};
    vector<int> adj[5];

public:
    void addRoad(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void display() {
        for (int i = 0; i < 5; i++) {
            cout << cities[i] << ": ";
            for (int v : adj[i])
                cout << cities[v] << " ";
            cout << endl;
        }
    }
};

int main() {
    Graph g;
    g.addRoad(0, 1);
    g.addRoad(0, 2);
    g.addRoad(1, 3);
    g.addRoad(2, 4);
    g.addRoad(3, 4);
    g.display();
    return 0;
}
