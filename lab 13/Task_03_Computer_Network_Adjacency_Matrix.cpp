#include <iostream>
using namespace std;

class Graph {
    int adj[4][4] = {};

public:
    void addConnection(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void display() {
        cout << "  C0 C1 C2 C3" << endl;
        for (int i = 0; i < 4; i++) {
            cout << "C" << i << " ";
            for (int j = 0; j < 4; j++)
                cout << adj[i][j] << "  ";
            cout << endl;
        }
    }
};

int main() {
    Graph g;
    g.addConnection(0, 1);
    g.addConnection(0, 2);
    g.addConnection(1, 3);
    g.addConnection(2, 3);
    g.display();
    return 0;
}
