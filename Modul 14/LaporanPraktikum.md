# <h1 align="center">Laporan Praktikum Modul 14 - Graph</h1>

<p align="center">Fikri Luqman Muktabar - 109082500103</p>

## Dasar Teori
Graph adalah salah satu struktur data non-linear yang terdiri dari himpunan node dan himpunan garis penghubung[1]. Struktur ini digunakan untuk memodelkan objek beserta hubungan di antara objek tersebut. Berdasarkan orientasi arahnya, graph dibedakan menjadi graph berarah dan graph tidak berarah, sedangkan edge pada graph juga dapat diberi bobot yang menyatakan nilai tertentu[1]. Dalam pemrograman, graph dapat direpresentasikan menggunakan matriks ketetanggaan maupun multi linked list, di mana multi linked list dipilih karena bersifat dinamis. Data di dalam graph dapat ditelusuri menggunakan algoritma Breadth First Search (BFS) dan Depth First Search (DFS)[2], sedangkan node pada graph berarah tanpa siklus dapat diurutkan secara linear menggunakan topological sort[3].

### A. Konsep Graph<br/>
Konsep dasar graph meliputi pengertian graph, unsur-unsur penyusunnya, serta jenis graph berdasarkan orientasi arah pada edge-nya.

#### 1. Pengertian Graph
Graph adalah struktur data yang terdiri dari himpunan node (vertex) yang tidak kosong dan himpunan garis penghubung (edge) yang menghubungkan pasangan node. Secara matematis, graph G dinyatakan sebagai G = (V, E), dengan V adalah himpunan vertex dan E adalah himpunan edge[1]. Node digunakan untuk mewakili objek, sedangkan edge menunjukkan hubungan antar objek tersebut. Dua buah node dikatakan bertetangga apabila keduanya dihubungkan langsung oleh sebuah edge[1]. Edge juga dapat diberi nilai atau bobot sehingga graph tersebut disebut graph berbobot[1].

#### 2. Graph Berarah (Directed Graph)
Graph berarah adalah graph yang setiap edge-nya memiliki orientasi arah[1]. Arah tersebut menunjukkan ke node mana suatu node dihubungkan. Oleh karena itu, apabila node A terhubung ke node B, belum tentu node B juga terhubung ke node A.

#### 3. Graph Tidak Berarah (Undirected Graph)
Graph tidak berarah adalah graph yang edge-nya menghubungkan antar node tanpa arah tertentu. Hubungan pada graph ini berlaku dua arah, sehingga apabila node A terhubung dengan node B, secara otomatis node B juga terhubung dengan node A.

### B. Representasi Graph dan Topological Sort<br/>
Graph umumnya direpresentasikan menggunakan matriks ketetanggaan (adjacency matrix) atau struktur berbasis linked list. Representasi yang dipilih memengaruhi cara program menyimpan node serta memeriksa hubungan antar node.

#### 1. Matriks Ketetanggaan (Adjacency Matrix)
Matriks ketetanggaan adalah matriks berukuran n x n yang menyatakan keterhubungan antar node, dengan n merupakan jumlah node di dalam graph. Matriks ini dapat diimplementasikan menggunakan array dua dimensi. Baris dan kolom mewakili node, sedangkan isinya menunjukkan ada atau tidaknya edge di antara dua node. Pada graph berbobot, isi matriks dapat digunakan untuk menyimpan bobot edge[1].

#### 2. Multi Linked List
Representasi multi linked list (multilist) menyimpan node dalam sebuah list, dan setiap node memiliki list tersendiri yang berisi edge menuju node lain. Representasi ini digunakan karena memiliki sifat list yang dinamis, sehingga jumlah data dapat bertambah maupun berkurang sesuai kebutuhan. Setiap elemen node menyimpan informasi node, penanda status kunjungan, penunjuk ke edge pertama, dan penunjuk ke node berikutnya. Sementara itu, setiap elemen edge menyimpan penunjuk ke node tujuan dan penunjuk ke edge berikutnya. Karena menggunakan multilist, operasi dasar pada graph pada prinsipnya sama dengan operasi dasar pada multilist.

#### 3. Topological Sort
Topological sort adalah pengurutan linear terhadap node pada graph berarah, sehingga untuk setiap edge dari node u ke node v, node u selalu berada sebelum node v. Pengurutan ini hanya dapat dilakukan pada graph berarah yang tidak memiliki siklus atau Directed Acyclic Graph (DAG)[3]. 

### C. Penelusuran Graph<br/>
Penelusuran graph (graph traversal) adalah proses mengunjungi node-node di dalam graph secara sistematis. Dua metode penelusuran yang dibahas adalah Breadth First Search (BFS) dan Depth First Search (DFS). Keduanya memiliki perbedaan pada cara menjelajahi node[4].

#### 1. Breadth First Search (BFS)
BFS menelusuri graph secara melebar, yaitu mengunjungi node awal terlebih dahulu, kemudian seluruh node pada tingkat berikutnya sebelum berpindah ke tingkat yang lebih dalam[2]. Algoritma ini menggunakan struktur data queue dengan prinsip First In First Out (FIFO), sehingga node yang lebih dahulu masuk antrean akan lebih dahulu diproses[2]. Setiap node yang telah dikunjungi diberi tanda agar tidak diproses berulang kali. Pada graph tidak berbobot, BFS dapat menemukan lintasan dengan jumlah edge paling sedikit menuju node tujuan[2].

#### 2. Depth First Search (DFS)
DFS menelusuri graph secara mendalam, yaitu mengikuti satu jalur sejauh mungkin sebelum kembali (backtracking) untuk menjelajahi jalur lainnya[4]. Algoritma ini dapat diimplementasikan menggunakan stack dengan prinsip Last In First Out (LIFO) atau menggunakan rekursi[2]. Sama seperti BFS, node yang telah dikunjungi perlu ditandai agar tidak terjadi kunjungan berulang. Berbeda dengan BFS, DFS tidak menjamin lintasan yang ditemukan merupakan lintasan terpendek[2].

## Guided  

### graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);

void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```

### Penjelasan Singkat 
graph.h digunakan untuk mendeklarasikan struktur data Graph tidak berarah berbasis Multi Linked List dengan infoGraph bertipe char. ElmNode menyimpan info, visited, firstEdge, dan Next, ElmEdge menyimpan pointer Node dan Next, sedangkan Graph menyimpan First sebagai penunjuk ke node pertama. Di graph.h juga berisi deklarasi prosedur dan fungsi untuk membuat graph, mengalokasikan node dan edge, menambah, mencari, dan menghapus node, menghubungkan dan memutus hubungan antar node, mereset status kunjungan, serta menampilkan isi graph dan hasil penelusuran BFS dan DFS.

### graph.cpp
```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus diawal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus ditengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}
    

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```

### Penjelasan Singkat 
graph.cpp digunakan untuk mengimplementasikan fungsi dan prosedur yang telah dideklarasikan pada file graph.h. CreateGraph() membuat graph kosong dengan mengisi First dengan NULL, sedangkan AlokasiNode() dan AlokasiEdge() membuat node dan edge baru. InsertNode() menambahkan node di akhir list, FindNode() mencari node berdasarkan info, dan ConnectNode() menghubungkan dua node secara dua arah dengan menambahkan edge di awal list masing-masing node. DisconnectNode() menghapus edge dari node pertama yang mengarah ke node kedua, sedangkan DeleteNode() menghapus sebuah node beserta seluruh edge yang berhubungan dengannya. PrintInfoGraph() menampilkan setiap node beserta node yang terhubung dengannya, dan ResetVisited() mengembalikan nilai visited seluruh node menjadi 0 sebelum penelusuran. Terakhir, PrintBFS() menelusuri graph secara melebar menggunakan queue, sedangkan PrintDFS() menelusuri graph secara mendalam menggunakan stack, keduanya dimulai dari node awal yang ditentukan.

### main.cpp
```C++
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```

### Penjelasan Singkat 
main.cpp digunakan untuk menjalankan program utama yang menguji operasi pada Graph tidak berarah berbasis Multi Linked List, dimulai dengan membuat graph kosong menggunakan CreateGraph(). Program kemudian menambahkan enam node, yaitu A, B, C, D, E, dan F, menggunakan InsertNode(), lalu menghubungkannya menggunakan ConnectNode() sehingga terbentuk edge A-B, A-D, B-C, D-C, B-E, C-E, C-F, dan E-F. Representasi adjacency list dari graph ditampilkan dengan PrintInfoGraph(), kemudian penelusuran dilakukan dari node A menggunakan PrintBFS() dan PrintDFS(). Program juga menguji penghapusan node E menggunakan DeleteNode() dan memeriksa keberhasilannya dengan FindNode(). Terakhir, program menampilkan kembali adjacency list serta hasil penelusuran BFS dan DFS setelah node E dihapus.

## Unguided

### 1. Buatlah ADT Graph tidak berarah di dalam file “graph.h”, kemudian buat implementasi ADT Graph pada file “graph.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”

### graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
adrNode FindNode(Graph G, infoGraph X);

// void PrintDFS(Graph G, adrNode N);

// void PrintBFS(Graph G, adrNode N);

#endif
```

### graph.cpp
```C++
#include "graph.h"
// #include <queue>  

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

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << "Node " << P->info << " terhubung ke: ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

// static void ResetVisited(Graph G) {
//     adrNode P = G.first;
//     while (P != NULL) {
//         P->visited = 0;
//         P = P->Next;
//     }
// }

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

// void PrintBFS(Graph G, adrNode N) {
//     if (N == NULL) return;
//     ResetVisited(G);

//     queue<adrNode> Q;
//     N->visited = 1;
//     Q.push(N);

//     while (!Q.empty()) {
//         adrNode P = Q.front();
//         Q.pop();
//         cout << P->info << " ";

//         adrEdge E = P->firstEdge;
//         while (E != NULL) {
//             if (E->Node->visited == 0) {
//                 E->Node->visited = 1;
//                 Q.push(E->Node);
//             }
//             E = E->Next;
//         }
//     }
//     cout << endl;
// }
```

### main.cpp
```C++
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

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    // cout << "=== HASIL TRAVERSAL ===" << endl;
    // PrintDFS(G, FindNode(G, 'A'));

    // cout << "=== HASIL TRAVERSAL ===" << endl;
    // PrintBFS(G, FindNode(G, 'A'));

    return 0;
}
```

### Output 1

![Screenshot Output Unguided 1_1](Output/Unguided_1.1.png) 

### Penjelasan  
graph.h digunakan untuk menyimpan deklarasi struktur data Graph tidak berarah berbasis multi linked list yang memiliki ElmNode dengan field info bertipe infoGraph (char), visited sebagai penanda kunjungan, firstEdge untuk menyimpan alamat edge pertama, dan Next untuk menyimpan alamat node berikutnya. File ini juga berisi ElmEdge dengan field Node untuk menyimpan alamat node tujuan dan Next untuk menyimpan alamat edge berikutnya, serta struct Graph dengan field first sebagai penunjuk node pertama. Selain itu, terdapat deklarasi tipe infoGraph, tipe adrNode sebagai pointer ke ElmNode, tipe adrEdge sebagai pointer ke ElmEdge, serta deklarasi prosedur dan fungsi untuk membuat graph kosong, menambahkan node, menghubungkan dua node, menampilkan isi graph, dan mencari node.

Kemudian, graph.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada graph.h. CreateGraph digunakan untuk membuat graph kosong dengan mengisi first dengan NULL. InsertNode digunakan untuk membuat node baru dengan mengisi info sesuai nilai yang diberikan, visited dengan 0, serta firstEdge dan Next dengan NULL, lalu menambahkannya di akhir list node. InsertEdge digunakan untuk membuat edge baru yang menunjuk ke node tujuan dan menambahkannya di akhir list edge milik node asal. ConnectNode digunakan untuk menghubungkan dua node dengan memanggil InsertEdge sebanyak dua kali, yaitu dari N1 ke N2 dan dari N2 ke N1, karena graph tidak berarah, dengan syarat kedua node tidak NULL. FindNode digunakan untuk mencari node dari first dengan berpindah ke node berikutnya, kemudian mengembalikan alamat node jika ditemukan atau NULL jika tidak ditemukan. PrintInfoGraph digunakan untuk menampilkan setiap node beserta seluruh node yang terhubung dengannya.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu membuat graph kosong, lalu memasukkan node A sampai H menggunakan InsertNode. Setelah itu, prosedur Hubungkan digunakan untuk mencari alamat dua node dengan FindNode dan menghubungkannya dengan ConnectNode, yaitu A-B, A-C, B-D, B-E, C-F, C-G, D-H, E-H, F-H, dan G-H. Kemudian, PrintInfoGraph dipanggil untuk menampilkan isi graph. Output yang dihasilkan yaitu judul REPRESENTASI ADJACENCY LIST, diikuti daftar keterhubungan A: B C, B: A D E, C: A F G, D: B H, E: B H, F: C H, G: C H, dan H: D E F G.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS.

### graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
// void PrintInfoGraph(Graph G);
adrNode FindNode(Graph G, infoGraph X);

void PrintDFS(Graph G, adrNode N);

// void PrintBFS(Graph G, adrNode N);

#endif
```

### graph.cpp
```C++
#include "graph.h"
// #include <queue>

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

static void DFS(adrNode N) {
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);
    DFS(N);
    cout << endl;
}

// void PrintBFS(Graph G, adrNode N) {
//     if (N == NULL) return;
//     ResetVisited(G);

//     queue<adrNode> Q;
//     N->visited = 1;
//     Q.push(N);

//     while (!Q.empty()) {
//         adrNode P = Q.front();
//         Q.pop();
//         cout << P->info << " ";

//         adrEdge E = P->firstEdge;
//         while (E != NULL) {
//             if (E->Node->visited == 0) {
//                 E->Node->visited = 1;
//                 Q.push(E->Node);
//             }
//             E = E->Next;
//         }
//     }
//     cout << endl;
// }
```

### main.cpp
```C++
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

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));

    // cout << "=== HASIL TRAVERSAL ===" << endl;
    // PrintBFS(G, FindNode(G, 'A'));

    return 0;
}
```

### Output 2

![Screenshot Output Unguided 1_2](Output/Unguided_1.2.png) 

### Penjelasan  
graph.h digunakan untuk menyimpan deklarasi struktur data Graph tidak berarah berbasis multi linked list yang memiliki ElmNode dengan field info bertipe infoGraph (char), visited sebagai penanda kunjungan, firstEdge untuk menyimpan alamat edge pertama, dan Next untuk menyimpan alamat node berikutnya. File ini juga berisi ElmEdge dengan field Node untuk menyimpan alamat node tujuan dan Next untuk menyimpan alamat edge berikutnya, serta struct Graph dengan field first sebagai penunjuk node pertama. Selain itu, terdapat deklarasi tipe infoGraph, tipe adrNode sebagai pointer ke ElmNode, tipe adrEdge sebagai pointer ke ElmEdge, serta deklarasi prosedur dan fungsi untuk membuat graph kosong, menambahkan node, menghubungkan dua node, mencari node, dan menampilkan hasil penelusuran DFS.

Kemudian, graph.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada graph.h. CreateGraph digunakan untuk membuat graph kosong dengan mengisi first dengan NULL. InsertNode digunakan untuk membuat node baru dengan mengisi info sesuai nilai yang diberikan, visited dengan 0, serta firstEdge dan Next dengan NULL, lalu menambahkannya di akhir list node. InsertEdge digunakan untuk membuat edge baru yang menunjuk ke node tujuan dan menambahkannya di akhir list edge milik node asal. ConnectNode digunakan untuk menghubungkan dua node yang tidak NULL dengan memanggil InsertEdge dari N1 ke N2 dan dari N2 ke N1, karena graph tidak berarah. FindNode digunakan untuk mencari node dari first dengan berpindah ke node berikutnya, kemudian mengembalikan alamat node jika ditemukan atau NULL jika tidak ditemukan. ResetVisited digunakan untuk mengubah visited pada seluruh node menjadi 0 sebelum penelusuran dimulai. DFS digunakan untuk menelusuri graph secara rekursif, yaitu menandai node sebagai sudah dikunjungi, menampilkan info node, lalu melanjutkan ke node tetangga yang belum dikunjungi. PrintDFS digunakan untuk menjalankan penelusuran DFS dari node awal, dengan memanggil ResetVisited dan DFS jika node awal tidak NULL.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu membuat graph kosong, lalu memasukkan node A sampai H menggunakan InsertNode. Setelah itu, prosedur Hubungkan digunakan untuk mencari alamat dua node dengan FindNode dan menghubungkannya dengan ConnectNode, yaitu A-B, A-C, B-D, B-E, C-F, C-G, D-H, E-H, F-H, dan G-H. Kemudian, PrintDFS dipanggil untuk menampilkan hasil penelusuran yang dimulai dari node A. Output yang dihasilkan yaitu judul HASIL TRAVERSAL dan urutan A B D H E F C G.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS.

### graph.h
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
// void PrintInfoGraph(Graph G);
adrNode FindNode(Graph G, infoGraph X);

// void PrintDFS(Graph G, adrNode N);

void PrintBFS(Graph G, adrNode N);

#endif
```

### graph.cpp
```C++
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
```

### main.cpp
```C++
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
```

### Output 3

![Screenshot Output Unguided 1_3](Output/Unguided_1.3.png) 

### Penjelasan  
graph.h digunakan untuk menyimpan deklarasi struktur data Graph tidak berarah berbasis multi linked list yang memiliki ElmNode dengan field info bertipe infoGraph (char), visited sebagai penanda kunjungan, firstEdge untuk menyimpan alamat edge pertama, dan Next untuk menyimpan alamat node berikutnya. File ini juga berisi ElmEdge dengan field Node untuk menyimpan alamat node tujuan dan Next untuk menyimpan alamat edge berikutnya, serta struct Graph dengan field first sebagai penunjuk node pertama. Selain itu, terdapat deklarasi tipe infoGraph, tipe adrNode sebagai pointer ke ElmNode, tipe adrEdge sebagai pointer ke ElmEdge, serta deklarasi prosedur dan fungsi untuk membuat graph kosong, menambahkan node, menghubungkan dua node, mencari node, dan menampilkan hasil penelusuran BFS.

Kemudian, graph.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada graph.h, dengan library queue sebagai antrean pada proses BFS. CreateGraph digunakan untuk membuat graph kosong dengan mengisi first dengan NULL. InsertNode digunakan untuk membuat node baru dengan mengisi info sesuai nilai yang diberikan, visited dengan 0, serta firstEdge dan Next dengan NULL, lalu menambahkannya di akhir list node. InsertEdge digunakan untuk membuat edge baru yang menunjuk ke node tujuan dan menambahkannya di akhir list edge milik node asal. ConnectNode digunakan untuk menghubungkan dua node yang tidak NULL dengan memanggil InsertEdge dari N1 ke N2 dan dari N2 ke N1, karena graph tidak berarah. FindNode digunakan untuk mencari node dari first dengan berpindah ke node berikutnya, kemudian mengembalikan alamat node jika ditemukan atau NULL jika tidak ditemukan. ResetVisited digunakan untuk mengubah visited pada seluruh node menjadi 0 sebelum penelusuran dimulai. PrintBFS digunakan untuk menelusuri graph secara melebar dari node awal yang tidak NULL, yaitu menandai node awal lalu memasukkannya ke queue, kemudian selama queue tidak kosong, node terdepan dikeluarkan dan ditampilkan, lalu setiap tetangganya yang belum dikunjungi ditandai dan dimasukkan ke queue.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu membuat graph kosong, lalu memasukkan node A sampai H menggunakan InsertNode. Setelah itu, prosedur Hubungkan digunakan untuk mencari alamat dua node dengan FindNode dan menghubungkannya dengan ConnectNode, yaitu A-B, A-C, B-D, B-E, C-F, C-G, D-H, E-H, F-H, dan G-H. Kemudian, PrintBFS dipanggil untuk menampilkan hasil penelusuran yang dimulai dari node A. Output yang dihasilkan yaitu judul HASIL TRAVERSAL dan urutan A B C D E F G H.

## Kesimpulan 
Berdasarkan praktikum yang telah dilakukan, dapat disimpulkan bahwa Graph merupakan struktur data non-linear yang terdiri dari himpunan node dan edge, serta dapat direpresentasikan menggunakan Multi Linked List yang bersifat dinamis. Pada Graph tidak berarah, hubungan antar node berlaku dua arah sehingga edge harus ditambahkan pada list kedua node, sedangkan saat sebuah node dihapus, seluruh edge yang berhubungan dengannya juga harus ikut dihapus. Pada bagian guided, dibuat ADT Graph tidak berarah dengan operasi insert, connect, disconnect, delete, find, print, serta penelusuran BFS menggunakan queue dan DFS menggunakan stack. Pada bagian unguided, dibuat ADT Graph tidak berarah dengan node A sampai H untuk menampilkan adjacency list, penelusuran DFS secara rekursif, dan penelusuran BFS menggunakan queue. Dari hasil program, penelusuran dari node A menghasilkan urutan A B D H E F C G pada DFS dan A B C D E F G H pada BFS, yang menunjukkan bahwa DFS menelusuri graph secara mendalam, sedangkan BFS menelusuri graph secara melebar.

## Referensi
[1] Ferima, C. A. (2022). "Rute Terpendek Penyebaran Brosur dan Pemasaran Bimbel Himalaya dengan Nearest Neighbour Algorithm". Buana Matematika: Jurnal Ilmiah Matematika dan Pendidikan Matematika, 12(1), 27-36. Diakses pada 22 Desember 2026 melalui https://jurnal.unipasby.ac.id/index.php/buana_matematika/article/download/6049/4320.
<br>[2] Prasetyo, T. B., Sintiari, N. L. D., & Telaumbanua, K. (2026). "Analisis Komparatif Pola Traversal BFS dan DFS pada Graf Jaringan Jalan Nyata untuk Sistem Distribusi Kurir". Jurnal Sifo Mikroskil, 27(1), 127-146. Diakses pada 22 Desember 2026 melalui https://doi.org/10.55601/jsm.v27i1.1941.
<br>[3] Fauzan, I., Hasbi, M. A., & Sukmono, F. A. (2026). "Topological Sorting Berbasis Decrease and Conquer: Implementasi Algoritma Kahn Menggunakan Java dan Analisis Kompleksitas Waktu". Jurnal Inovasi Informatika dan Bisnis Digital, 1(3), 90-96. Diakses pada 22 Desember 2026 melalui https://doi.org/10.59934/jiibd.v1i3.2531.
<br>[4] Muhardono, A. (2023). "Penerapan Algoritma Breadth First Search dan Depth First Search pada Game Angka". Jurnal Minfo Polgan, 12(1), 171-182. Diakses pada 22 Desember 2026 melalui https://doi.org/10.33395/jmp.v12i1.12340.