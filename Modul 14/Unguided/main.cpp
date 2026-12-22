#include "graph.h"

static void Hubungkan(Graph G, infoGraph a, infoGraph b) {
    ConnectNode(FindNode(G, a), FindNode(G, b));
}

int main() {
    Graph G;
    CreateGraph(G);

    for (char c = 'A'; c <= 'H'; c++) {
        InsertNode(G, c);
    }

    Hubungkan(G, 'A', 'B');
    Hubungkan(G, 'A', 'C');
    Hubungkan(G, 'B', 'D');
    Hubungkan(G, 'B', 'E');
    Hubungkan(G, 'C', 'F');
    Hubungkan(G, 'C', 'G');
    Hubungkan(G, 'D', 'H');
    Hubungkan(G, 'E', 'H');
    Hubungkan(G, 'F', 'H');
    Hubungkan(G, 'G', 'H');

    // cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    // PrintInfoGraph(G);

    // cout << "=== HASIL TRAVERSAL ===" << endl;
    // PrintDFS(G, FindNode(G, 'A'));

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));

    return 0;
}