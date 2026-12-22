#include "graph.h"
#include <queue>

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

static void InsertEdge(adrNode asal, adrNode tujuan) {
    adrEdge E = new ElmEdge;
    E->Node = tujuan;
    E->Next = NULL;

    if (asal->firstEdge == NULL) {
        asal->firstEdge = E;
    } else {
        adrEdge Q = asal->firstEdge;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = E;
    }
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 != NULL && N2 != NULL) {
        InsertEdge(N1, N2);
        InsertEdge(N2, N1);
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL && P->info != X) {
        P = P->Next;
    }
    return P;
}

// void PrintInfoGraph(Graph G) {
//     adrNode P = G.first;
//     while (P != NULL) {
//         cout << "Node " << P->info << " terhubung ke: ";
//         adrEdge E = P->firstEdge;
//         while (E != NULL) {
//             cout << E->Node->info << " ";
//             E = E->Next;
//         }
//         cout << endl;
//         P = P->Next;
//     }
// }

static void ResetVisited(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

// static void DFS(adrNode N) {
//     N->visited = 1;
//     cout << N->info << " ";

//     adrEdge E = N->firstEdge;
//     while (E != NULL) {
//         if (E->Node->visited == 0) {
//             DFS(E->Node);
//         }
//         E = E->Next;
//     }
// }

// void PrintDFS(Graph G, adrNode N) {
//     if (N == NULL) return;
//     ResetVisited(G);
//     DFS(N);
//     cout << endl;
// }

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);

    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}