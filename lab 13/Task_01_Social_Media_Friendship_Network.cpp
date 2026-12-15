#include <iostream>
#include <string>
using namespace std;

class Graph {
    string users[5];
    int adj[5][5] = {};

public:
    Graph() {
        users[0] = "Ali";
        users[1] = "Ahmed";
        users[2] = "Sara";
        users[3] = "Usman";
        users[4] = "Ayesha";
    }

    void addFriendship(int u, int v) {
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    void display() {
        for (int i = 0; i < 5; i++) {
            cout << users[i] << ": ";
            for (int j = 0; j < 5; j++) {
                if (adj[i][j])
                    cout << users[j] << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g;
    g.addFriendship(0, 1);
    g.addFriendship(0, 2);
    g.addFriendship(1, 3);
    g.addFriendship(2, 4);
    g.display();
    return 0;
}
