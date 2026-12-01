# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1>

<p align="center">Fikri Luqman Muktabar - 109082500103</p>

## Dasar Teori
Tree adalah struktur data non-linear yang menyimpan data secara hierarkis, berbeda dengan list, stack, dan queue yang bersifat linear. Pohon adalah graf terhubung yang tidak mengandung sirkuit, dan merupakan struktur data non-linier yang merepresentasikan hubungan hierarkis antar elemen [3].

### A. Rekursif<br/>
Rekursif adalah proses pengulangan dengan cara kesamaan-diri, yaitu proses yang memanggil dirinya sendiri. Rekursif adalah pendekatan pemrograman di mana sebuah fungsi memanggil dirinya sendiri sampai mencapai kondisi dasar [2]. 

#### 1. Pengertian dan Manfaat Sub Program
Prosedur dan fungsi adalah sub program yang bermanfaat terutama pada program besar. Penggunaan sub program meningkatkan keterbacaan (readability) sehingga program lebih mudah dibaca. Sub program juga meningkatkan modularitas (modularity) karena masalah besar dipecah menjadi modul-modul kecil yang lebih mudah diuji dan dilokalisasi kesalahannya. Selain itu, sub program meningkatkan kegunaan ulang (reusability) karena dapat dipakai berulang kali tanpa menulis ulang perintahnya. Sub program rekursif adalah sub program yang memanggil dirinya sendiri selama kondisi pemanggilan terpenuhi, dengan contoh umum berupa fungsi pangkat (x^y) dan faktorial (n!). Rekursif cocok untuk traversal pohon karena struktur pohon sendiri bersifat rekursif [2].

#### 2. Kriteria Rekursif
Sub program rekursif harus memiliki kondisi khusus (special condition) yang menghentikan pemanggilan diri, misalnya pada faktorial kondisi a = 0 atau a = 1 yang mengembalikan nilai 1. Sub program rekursif juga harus memiliki pemanggilan diri sendiri dengan parameter yang sesuai, yang dilakukan selama kondisi khusus belum terpenuhi. Bentuk umumnya berupa pernyataan kondisional: jika kondisi khusus tidak terpenuhi maka sub program memanggil dirinya sendiri, dan jika terpenuhi maka dilakukan instruksi penghentian.

#### 3. Kekurangan Rekursif
Rekursif membuat solusi lebih singkat dan mudah dipahami, tetapi memerlukan memori dan waktu lebih banyak untuk menyimpan dan menangani activation record beserta variabel lokalnya. Kode rekursif lebih singkat dan mudah dibaca, tetapi rentan terhadap stack overflow pada pohon yang besar atau dalam, dan konsumsi memorinya meningkat seiring bertambahnya node karena setiap pemanggilan menyimpan konteks di stack [2]. Pada algoritma linear search, metode iteratif terbukti lebih efektif dan efisien daripada rekursif dalam penggunaan memori dan waktu akses [1]. Oleh karena itu, rekursif sebaiknya dipakai hanya jika penyelesaian sulit dilakukan secara iteratif, efisiensi rekursif sudah memadai, atau kejelasan logika program lebih diutamakan daripada efisiensi.

### B. Tree<br/>
Tree digambarkan sebagai graf tak berarah, terhubung, dan tidak mengandung sirkuit. Tree juga dapat didefinisikan secara rekursif, karena setiap subtree sendiri merupakan sebuah tree.

#### 1. Karakteristik Tree
Sebuah tree T memiliki tiga karakteristik. Pertama, T yang kosong disebut empty tree. Kedua, hanya terdapat satu node tanpa pendahulu, yang disebut akar (root). Ketiga, semua node lainnya hanya memiliki satu node pendahulu.

#### 2. Terminologi Tree
Terminologi dasar pohon mencakup akar (root) sebagai simpul teratas, simpul (node) yang menyimpan informasi, daun (leaf) sebagai simpul tanpa anak, anak (child) dan subpohon, serta lintasan (path) dan tingkat (level) [3]. Pada modul, node yang berada di bawah node lain disebut anak (child), sedangkan node di atasnya disebut orang tua (parent). Lintasan (path) adalah urutan node dari satu node ke node lain, dan panjang lintasan dihitung dari jumlah sisi yang dilalui. Node yang memiliki parent yang sama disebut saudara kandung (sibling). Derajat (degree) adalah jumlah anak pada suatu node, dan derajat maksimum dari semua node menjadi derajat tree itu sendiri. Node berderajat nol atau tanpa anak disebut daun (leaf), sedangkan node yang memiliki anak disebut simpul dalam (internal node). Tinggi (height) atau kedalaman (depth) adalah jumlah maksimum node yang terdapat pada sebuah cabang tree.

#### 3. Jenis-jenis Tree
Jenis pertama adalah ordered tree, yaitu tree yang urutan anak-anaknya penting. Jenis kedua adalah binary tree, yaitu tree yang setiap node-nya memiliki maksimum 2 anak tanpa pengecualian. Pada binary tree, setiap simpul memiliki paling banyak dua anak, yaitu subpohon kiri dan kanan [4].
Binary tree memiliki beberapa varian. Complete binary tree adalah binary tree yang setiap levelnya terisi penuh kecuali kemungkinan level terakhir. Untuk node ke-K pada complete binary tree, anak kiri berada di 2K, anak kanan di 2K + 1, dan parent di ⌊K/2⌋. Extended binary tree atau 2-tree adalah binary tree yang setiap node-nya memiliki tepat 0 atau 2 anak, dengan node beranak 2 disebut internal node dan node tanpa anak disebut external node. Binary Search Tree (BST) adalah binary tree terurut yang semua left child-nya lebih kecil dari parent dan semua right child-nya lebih besar dari parent. AVL tree adalah BST dengan selisih tinggi maksimum antara subtree kiri dan kanan sebesar 1, dan digunakan untuk menyeimbangkan tinggi binary tree [4]. Heap tree adalah complete binary tree yang terbagi menjadi min heap, yaitu parent selalu lebih kecil dari kedua anaknya, dan max heap, yaitu parent selalu lebih besar dari kedua anaknya. Selain itu, terdapat skewed binary tree, yaitu pohon yang semua simpulnya kecuali daun hanya memiliki satu anak [3], bentuk yang penting karena memengaruhi kinerja operasi BST.

### C. Binary Search Tree dan Operasinya<br/>
BST adalah binary tree yang diurutkan, dengan anak kiri lebih kecil dari induknya dan anak kanan lebih besar dari induknya, sehingga pencarian menjadi lebih efisien [4]. Pada BST seimbang, tinggi pohon kira-kira log₂(n), sehingga pencarian, penyisipan, dan penghapusan rata-rata berkompleksitas O(log n) [5]. Jika data masuk secara berurutan dan pohon menjadi miring, tinggi pohon bisa mencapai n sehingga operasi menjadi O(n) [5].

#### 1. Insert
Pada operasi insert, node baru dibandingkan dengan node yang dikunjungi. Jika nilainya lebih kecil, node dimasukkan ke subtree kiri, dan jika lebih besar, node dimasukkan ke subtree kanan. Lokasi dicari dengan cara yang sama seperti pencarian, lalu data ditempatkan pada posisi kosong yang sesuai dengan aturan urutan [4].

#### 2. Update
Update adalah operasi yang dapat merusak urutan BST sehingga posisi simpul perlu disesuaikan [4]. Jika posisi node setelah diubah tidak sesuai ketentuan BST, dilakukan proses regenerasi agar kriteria BST tetap terpenuhi.

#### 3. Search
Pencarian dimulai dari root. Jika nilai yang dicari lebih kecil, pencarian dilanjutkan ke kiri, dan jika lebih besar, ke kanan [4]. Proses diulang sampai nilai ditemukan atau pointer menunjuk NULL.

#### 4. Delete
Penghapusan memiliki tiga kasus: simpul daun langsung dihapus, simpul dengan satu anak digantikan oleh anaknya, dan simpul dengan dua anak digantikan oleh nilai terbesar dari subpohon kiri atau nilai terkecil dari subpohon kanan [4].

#### 5. Most-Left dan Most-Right
Most-left adalah node yang berada paling kiri dalam tree, yaitu node bernilai terkecil pada BST, yang ditemukan dengan menelusuri anak kiri dari root sampai node yang tidak memiliki anak kiri lagi. Sebaliknya, most-right adalah node yang berada paling kanan, yaitu node bernilai terbesar, yang ditemukan dengan menelusuri anak kanan dari root sampai node yang tidak memiliki anak kanan lagi.

### D. Traversal pada Binary Tree<br/>
Traversal adalah proses mengunjungi setiap node pada tree tepat satu kali dalam urutan tertentu. Traversal selalu berkompleksitas O(n) karena setiap node dikunjungi sekali [5].

#### 1. Pre-order (R, T1, T2)
Pada pre-order, root dikunjungi terlebih dahulu, kemudian subtree kiri secara pre-order, lalu subtree kanan secara pre-order.

#### 2. In-order (T1, R, T2)
Pada in-order, subtree kiri dikunjungi secara in-order terlebih dahulu, kemudian root, lalu subtree kanan secara in-order. Hasil InOrder pada BST selalu terurut dari nilai terkecil ke terbesar [5].

#### 3. Post-order (T1, T2, R)
Pada post-order, subtree kiri dikunjungi secara post-order terlebih dahulu, kemudian subtree kanan secara post-order, dan root dikunjungi paling akhir. 

## Guided  

### bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

### Penjelasan Singkat 
bst.h digunakan untuk mendeklarasikan struktur data Binary Search Tree berbasis linked list. Struktur BST memiliki field angka untuk menyimpan data bertipe integer, serta left dan right untuk menyimpan alamat anak kiri dan anak kanan, sedangkan BinTree berfungsi sebagai penunjuk root dari tree. Di bst.h juga berisi deklarasi prosedur dan fungsi yang akan diimplementasikan. createTree() dan isEmpty() digunakan untuk membuat dan memeriksa tree kosong, alokasi() dan dealokasi() untuk mengelola memori node, serta insertNode() dan searchByData() untuk menambah dan mencari data. Prosedur preOrder(), inOrder(), dan postOrder() digunakan untuk menampilkan isi tree sesuai urutan traversal, deleteNode() dan deleteTree() untuk menghapus node atau seluruh tree, mostLeft() dan mostRight() untuk mendapatkan node paling kiri dan paling kanan, serta size() dan height() untuk menghitung jumlah node dan tinggi tree.

### bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

### Penjelasan Singkat 
bst.cpp digunakan untuk mengimplementasikan fungsi dan prosedur yang telah dideklarasikan pada file bst.h. createTree() membuat tree kosong dengan mengisi root dengan Nil, isEmpty() memeriksa apakah tree kosong, alokasi() membuat node baru, dan dealokasi() menghapus node dari memori. Prosedur insertNode() menambahkan node secara rekursif ke subtree kiri jika nilainya lebih kecil dan ke subtree kanan jika lebih besar, sedangkan data yang sama tidak ditambahkan. Prosedur searchByData() mencari data dari root dan, jika ditemukan, menampilkan parent, sibling, serta child kiri dan kanan dari node tersebut.Prosedur preOrder(), inOrder(), dan postOrder() menampilkan isi tree secara rekursif sesuai urutan traversalnya. Fungsi deleteNode() menghapus node untuk kasus leaf, satu anak, dan dua anak, dengan node dua anak digantikan oleh mostLeft() dari subtree kanan. Fungsi mostLeft() dan mostRight() mencari node paling kiri dan paling kanan, sedangkan deleteTree() menghapus seluruh node secara rekursif. Terakhir, size() menghitung jumlah node dan height() menghitung tinggi tree dengan nilai -1 untuk tree kosong.

### main.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

### Penjelasan Singkat 
main.cpp digunakan untuk menjalankan program utama berupa menu interaktif untuk mengelola Binary Search Tree, dimulai dengan membuat tree kosong menggunakan createTree(). Program kemudian menampilkan menu dalam perulangan do-while yang berhenti saat memilih 0, dengan setiap pilihan diproses menggunakan switch-case. Pilihan 1 menambahkan node menggunakan insertNode() dengan alokasi(), pilihan 2 menghapus node menggunakan deleteNode(), dan pilihan 3 mencari data menggunakan searchByData().
Pilihan 4, 5, dan 6 menampilkan isi tree secara preOrder(), inOrder(), dan postOrder(), sedangkan pilihan 7 dan 8 menampilkan jumlah node dan tinggi tree menggunakan size() dan height(). Pilihan 9 dan 10 menampilkan node paling kanan dan paling kiri menggunakan mostRight() dan mostLeft(), sedangkan pilihan 11 menghapus seluruh tree menggunakan deleteTree(). Pada sebagian besar pilihan, program memeriksa terlebih dahulu dengan isEmpty() dan menampilkan pesan jika tree kosong.

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list di dalam file “bstree.h”, kemudian buat implementasinya pada file “bstree.cpp dan cobalah hasil implementasinya pada file “main.cpp”.

### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// int hitungJumlahNode(address root);
// int hitungTotalInfo(address root, int start);
// int hitungKedalaman(address root, int start);

// void printPreorder(address root);
// void printPostorder(address root);

#endif
```

### bstree.cpp
```C++
#include "bstree.h"
#include <iostream>

using namespace std;

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    address bantu = root;
    while (bantu != Nil)
    {
        if (x < bantu->info)
        {
            bantu = bantu->left;
        }
        else if (x > bantu->info)
        {
            bantu = bantu->right;
        }
        else
        {
            return bantu;
        }
    }
    return Nil;
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

// int hitungJumlahNode(address root)
// {
//     if (root == Nil)
//     {
//         return 0;
//     }
//     return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
// }

// int hitungTotalInfo(address root, int start)
// {
//     if (root == Nil)
//     {
//         return start;
//     }
//     start = start + root->info;
//     start = hitungTotalInfo(root->left, start);
//     start = hitungTotalInfo(root->right, start);
//     return start;
// }

// int hitungKedalaman(address root, int start)
// {
//     if (root == Nil)
//     {
//         return start;
//     }
//     int kiri = hitungKedalaman(root->left, start + 1);
//     int kanan = hitungKedalaman(root->right, start + 1);
//     if (kiri > kanan)
//     {
//         return kiri;
//     }
//     return kanan;
// }

// void printPreorder(address root)
// {
//     if (root != Nil)
//     {
//         cout << root->info << " - ";
//         printPreorder(root->left);
//         printPreorder(root->right);
//     }
// }

// void printPostorder(address root)
// {
//     if (root != Nil)
//     {
//         printPostorder(root->left);
//         printPostorder(root->right);
//         cout << root->info << " - ";
//     }
// }
```

### main.cpp
```C++
#include "bstree.h"
#include <iostream>

using namespace std;

int main()
{
    cout << "Hello world!" << endl;
    address root1 = Nil;
    insertNode(root1, 1);
    insertNode(root1, 2);
    insertNode(root1, 6);
    insertNode(root1, 4);
    insertNode(root1, 5);
    insertNode(root1, 3);
    insertNode(root1, 6);
    insertNode(root1, 7);
    printInorder(root1);

    // cout << "Hello world!" << endl;
    // address root2 = Nil;
    // insertNode(root2, 1);
    // insertNode(root2, 2);
    // insertNode(root2, 6);
    // insertNode(root2, 4);
    // insertNode(root2, 5);
    // insertNode(root2, 3);
    // insertNode(root2, 6);
    // insertNode(root2, 7);
    // printInorder(root2);
    // cout << "\n";
    // cout << "kedalaman : " << hitungKedalaman(root2, 0) << endl;
    // cout << "jumlah node : " << hitungJumlahNode(root2) << endl;
    // cout << "total : " << hitungTotalInfo(root2, 0) << endl;

    // address root3 = Nil;
    // insertNode(root3, 6);
    // insertNode(root3, 4);
    // insertNode(root3, 7);
    // insertNode(root3, 2);
    // insertNode(root3, 5);
    // insertNode(root3, 1);
    // insertNode(root3, 3);
    // cout << "Pre-order  : ";
    // printPreorder(root3);
    // cout << endl;
    // cout << "Post-order : ";
    // printPostorder(root3);
    // cout << endl;

    return 0;
}
```

### Output 1

![Screenshot Output Unguided 1_1](Output/Unguided_1.1.png) 

### Penjelasan  
bstree.h digunakan untuk menyimpan deklarasi struktur data Binary Search Tree berbasis linked list yang memiliki field info bertipe infotype (integer), serta field left dan right untuk menyimpan alamat anak kiri dan anak kanan. File ini juga berisi deklarasi tipe infotype, tipe address sebagai pointer ke Node, konstanta Nil sebagai NULL, serta deklarasi fungsi dan prosedur untuk membuat node baru, menambahkan node, mencari node, dan menampilkan isi tree secara in-order.

Kemudian, bstree.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada bstree.h. alokasi digunakan untuk membuat node baru dengan mengisi info sesuai nilai yang diberikan serta mengisi left dan right dengan Nil. insertNode digunakan untuk menambahkan node secara rekursif, yaitu membuat node baru jika posisi kosong, menuju subtree kiri jika nilainya lebih kecil, dan menuju subtree kanan jika lebih besar, sedangkan nilai yang sama tidak dimasukkan lagi. findNode digunakan untuk mencari nilai dari root dengan berpindah ke anak kiri atau kanan, kemudian mengembalikan alamat node jika ditemukan atau Nil jika tidak ditemukan. printInorder digunakan untuk menampilkan isi tree secara rekursif dengan urutan anak kiri, node, lalu anak kanan, sehingga nilai tampil terurut dari yang terkecil.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu menampilkan tulisan Hello world!, membuat tree kosong, lalu memasukkan angka 1, 2, 6, 4, 5, 3, 6, dan 7 menggunakan insertNode. Angka 6 yang kedua tidak ditambahkan karena sudah ada di dalam tree. Setelah itu, printInorder dipanggil untuk menampilkan isi tree. Output yang dihasilkan sesuai dengan Gambar 10-15, yaitu Hello world! dan 1 - 2 - 3 - 4 - 5 - 6 - 7 -.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan menggunakan fungsi hitungJumlahNode(root:address), fungsi hitungTotalInfo(root:address, start:integer), dan fungsi hitungKedalaman(root:address, start:integer).

### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

// void printPreorder(address root);
// void printPostorder(address root);

#endif
```

### bstree.cpp
```C++
#include "bstree.h"
#include <iostream>

using namespace std;

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    address bantu = root;
    while (bantu != Nil)
    {
        if (x < bantu->info)
        {
            bantu = bantu->left;
        }
        else if (x > bantu->info)
        {
            bantu = bantu->right;
        }
        else
        {
            return bantu;
        }
    }
    return Nil;
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan)
    {
        return kiri;
    }
    return kanan;
}

// void printPreorder(address root)
// {
//     if (root != Nil)
//     {
//         cout << root->info << " - ";
//         printPreorder(root->left);
//         printPreorder(root->right);
//     }
// }

// void printPostorder(address root)
// {
//     if (root != Nil)
//     {
//         printPostorder(root->left);
//         printPostorder(root->right);
//         cout << root->info << " - ";
//     }
// }
```

### main.cpp
```C++
#include "bstree.h"
#include <iostream>

using namespace std;

int main()
{
    // cout << "Hello world!" << endl;
    // address root1 = Nil;
    // insertNode(root1, 1);
    // insertNode(root1, 2);
    // insertNode(root1, 6);
    // insertNode(root1, 4);
    // insertNode(root1, 5);
    // insertNode(root1, 3);
    // insertNode(root1, 6);
    // insertNode(root1, 7);
    // printInorder(root1);

    cout << "Hello world!" << endl;
    address root2 = Nil;
    insertNode(root2, 1);
    insertNode(root2, 2);
    insertNode(root2, 6);
    insertNode(root2, 4);
    insertNode(root2, 5);
    insertNode(root2, 3);
    insertNode(root2, 6);
    insertNode(root2, 7);
    printInorder(root2);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root2, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root2) << endl;
    cout << "total : " << hitungTotalInfo(root2, 0) << endl;

    // address root3 = Nil;
    // insertNode(root3, 6);
    // insertNode(root3, 4);
    // insertNode(root3, 7);
    // insertNode(root3, 2);
    // insertNode(root3, 5);
    // insertNode(root3, 1);
    // insertNode(root3, 3);
    // cout << "Pre-order  : ";
    // printPreorder(root3);
    // cout << endl;
    // cout << "Post-order : ";
    // printPostorder(root3);
    // cout << endl;

    return 0;
}
```

### Output 2

![Screenshot Output Unguided 1_2](Output/Unguided_1.2.png) 

### Penjelasan  
bstree.h digunakan untuk menyimpan deklarasi struktur data Binary Search Tree berbasis linked list yang memiliki field info bertipe infotype (integer), serta field left dan right untuk menyimpan alamat anak kiri dan anak kanan. File ini juga berisi deklarasi tipe infotype, tipe address sebagai pointer ke Node, konstanta Nil sebagai NULL, serta deklarasi fungsi dan prosedur untuk membuat node baru, menambahkan node, mencari node, menampilkan isi tree secara in-order, menghitung jumlah node, menghitung total info, dan menghitung kedalaman tree.

Kemudian, bstree.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada bstree.h. alokasi digunakan untuk membuat node baru dengan mengisi info sesuai nilai yang diberikan serta mengisi left dan right dengan Nil. insertNode digunakan untuk menambahkan node secara rekursif ke subtree kiri jika nilainya lebih kecil atau ke subtree kanan jika lebih besar, sedangkan nilai yang sama tidak dimasukkan lagi. findNode digunakan untuk mencari nilai dari root dengan berpindah ke anak kiri atau kanan, kemudian mengembalikan alamat node jika ditemukan atau Nil jika tidak. printInorder digunakan untuk menampilkan isi tree dengan urutan anak kiri, node, lalu anak kanan. hitungJumlahNode digunakan untuk menghitung banyak node secara rekursif dengan mengembalikan 0 jika tree kosong, atau 1 ditambah jumlah node di subtree kiri dan kanan. hitungTotalInfo digunakan untuk menjumlahkan seluruh info pada tree, dengan parameter start sebagai penampung total yang ditambah nilai node saat ini, lalu diteruskan ke subtree kiri dan kanan. hitungKedalaman digunakan untuk menghitung kedalaman maksimal tree, dengan parameter start sebagai level yang dinaikkan satu setiap turun ke anak, kemudian mengembalikan nilai terbesar antara subtree kiri dan kanan.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu menampilkan tulisan Hello world!, membuat tree kosong, lalu memasukkan angka 1, 2, 6, 4, 5, 3, 6, dan 7 menggunakan insertNode, dengan angka 6 yang kedua tidak ditambahkan karena sudah ada. Setelah itu, program menampilkan isi tree dengan printInorder, lalu menampilkan kedalaman, jumlah node, dan total info menggunakan hitungKedalaman, hitungJumlahNode, dan hitungTotalInfo. Output yang dihasilkan sesuai dengan Gambar 10-17, yaitu 1 - 2 - 3 - 4 - 5 - 6 - 7 -, kedalaman : 5, jumlah node : 7, dan total : 28.

### 3. Print tree secara pre-order dan post-order. 

### bstree.h
```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <cstddef>
#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

void printPreorder(address root);
void printPostorder(address root);

#endif
```

### bstree.cpp
```C++
#include "bstree.h"
#include <iostream>

using namespace std;

address alokasi(infotype x)
{
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    address bantu = root;
    while (bantu != Nil)
    {
        if (x < bantu->info)
        {
            bantu = bantu->left;
        }
        else if (x > bantu->info)
        {
            bantu = bantu->right;
        }
        else
        {
            return bantu;
        }
    }
    return Nil;
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    start = hitungTotalInfo(root->right, start);
    return start;
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan)
    {
        return kiri;
    }
    return kanan;
}

void printPreorder(address root)
{
    if (root != Nil)
    {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root)
{
    if (root != Nil)
    {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

### main.cpp
```C++
#include "bstree.h"
#include <iostream>

using namespace std;

int main()
{
    // cout << "Hello world!" << endl;
    // address root1 = Nil;
    // insertNode(root1, 1);
    // insertNode(root1, 2);
    // insertNode(root1, 6);
    // insertNode(root1, 4);
    // insertNode(root1, 5);
    // insertNode(root1, 3);
    // insertNode(root1, 6);
    // insertNode(root1, 7);
    // printInorder(root1);

    // cout << "Hello world!" << endl;
    // address root2 = Nil;
    // insertNode(root2, 1);
    // insertNode(root2, 2);
    // insertNode(root2, 6);
    // insertNode(root2, 4);
    // insertNode(root2, 5);
    // insertNode(root2, 3);
    // insertNode(root2, 6);
    // insertNode(root2, 7);
    // printInorder(root2);
    // cout << "\n";
    // cout << "kedalaman : " << hitungKedalaman(root2, 0) << endl;
    // cout << "jumlah node : " << hitungJumlahNode(root2) << endl;
    // cout << "total : " << hitungTotalInfo(root2, 0) << endl;

    address root3 = Nil;
    insertNode(root3, 6);
    insertNode(root3, 4);
    insertNode(root3, 7);
    insertNode(root3, 2);
    insertNode(root3, 5);
    insertNode(root3, 1);
    insertNode(root3, 3);
    cout << "Pre-order  : ";
    printPreorder(root3);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(root3);
    cout << endl;

    return 0;
}
```

### Output 3

![Screenshot Output Unguided 1_3](Output/Unguided_1.3.png) 

### Penjelasan  
bstree.h digunakan untuk menyimpan deklarasi struktur data Binary Search Tree berbasis linked list yang memiliki field info bertipe infotype (integer), serta field left dan right untuk menyimpan alamat anak kiri dan anak kanan. File ini juga berisi deklarasi tipe infotype, tipe address sebagai pointer ke Node, konstanta Nil sebagai NULL, serta deklarasi fungsi dan prosedur untuk membuat node baru, menambahkan node, mencari node, menampilkan isi tree secara in-order, pre-order, dan post-order, serta menghitung jumlah node, total info, dan kedalaman tree.

Kemudian, bstree.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada bstree.h. alokasi digunakan untuk membuat node baru dengan mengisi info sesuai nilai yang diberikan serta mengisi left dan right dengan Nil. insertNode digunakan untuk menambahkan node secara rekursif ke subtree kiri jika nilainya lebih kecil atau ke subtree kanan jika lebih besar, sedangkan nilai yang sama tidak dimasukkan lagi. findNode digunakan untuk mencari nilai dari root dengan berpindah ke anak kiri atau kanan, kemudian mengembalikan alamat node jika ditemukan atau Nil jika tidak. printInorder digunakan untuk menampilkan isi tree dengan urutan anak kiri, node, lalu anak kanan. hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman digunakan untuk menghitung banyak node, jumlah seluruh info, dan kedalaman maksimal tree secara rekursif. printPreorder digunakan untuk menampilkan isi tree secara rekursif dengan urutan node, anak kiri, lalu anak kanan, sedangkan printPostorder digunakan untuk menampilkan isi tree dengan urutan anak kiri, anak kanan, lalu node.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu membuat tree kosong, lalu memasukkan angka 6, 4, 7, 2, 5, 1, dan 3 menggunakan insertNode sehingga terbentuk tree seperti pada Gambar 10-18. Setelah itu, program menampilkan isi tree menggunakan printPreorder dan printPostorder. Output yang dihasilkan adalah Pre-order : 6 - 4 - 2 - 1 - 3 - 5 - 7 - dan Post-order : 1 - 3 - 2 - 5 - 4 - 7 - 6 -, yang sesuai dengan urutan kunjungan pada tree di Gambar 10-18.

## Kesimpulan 
Berdasarkan praktikum yang telah dilakukan, dapat disimpulkan bahwa Tree merupakan struktur data non-linear yang menyimpan data secara hierarkis, dengan satu node sebagai akar (root) dan setiap node lainnya hanya memiliki satu parent. Salah satu bentuk khususnya adalah Binary Search Tree (BST), yaitu binary tree terurut dengan anak kiri yang lebih kecil dan anak kanan yang lebih besar dari parent-nya. Pada praktikum ini, dipelajari fungsi rekursif yang sangat cocok digunakan pada tree karena setiap subtree juga merupakan sebuah tree. Pada bagian guided, ADT BST berbasis linked list dibuat dengan operasi insert, search, delete, mostLeft, mostRight, size, height, dan traversal. Pada bagian unguided, dibuat ADT BST dengan operasi insertNode, findNode, dan printInorder, serta fungsi rekursif hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman. Selain itu, traversal secara pre-order, in-order, dan post-order menghasilkan urutan data yang berbeda dari tree yang sama. Dari hasil program, terlihat bahwa nilai yang sama tidak ditambahkan kembali ke dalam BST.

## Referensi
[1] Lutfina, Erba., Inayati, Nur., Saraswati, Galuh Wilujeng. (2022). "Analisis Perbandingan Kinerja Metode Rekursif dan Metode Iteratif dalam Algoritma Linear Search". Komputika: Jurnal Sistem Komputer, 11(2), 143–150. Diakses pada 1 Desember 2026 melalui https://doi.org/10.34010/komputika.v11i2.5493.
<br>[2] Febriansyah, Muhamad Faqih., Gunawan., Rhamadani, Muhammad., Sutabri, Tata. (2025). "Perbandingan Pemanfaatan Algoritma Rekursif dan Iteratif dalam Penyelesaian Struktur Data Pohon". MIFORTEKH (Jurnal Manajemen Informatika & Teknologi), 5(1), 46–56. Diakses pada 1 Desember 2026 melalui https://journal.stiestekom.ac.id/index.php/mifortekh/article/download/742/558.
<br>[3] Latifah, Fitri. (2016). "Penerapan Algorithma Pohon untuk Operasi Pengolahan dan Penyimpanan Data dalam Teknik Pemrograman". Jurnal Techno Nusa Mandiri, XIII(2), 23–32. Diakses pada 1 Desember 2026 melalui https://media.neliti.com/media/publications/227384-penerapan-algorithma-pohon-untuk-operasi-cfabe76a.pdf.
<br>[4] Suwanty., Pribadi, Octara. (2015). "Metode AVL Tree untuk Penyeimbangan Tinggi Binary Tree". Jurnal TIMES, IV(2), 61–65. Diakses pada 1 Desember 2026 melalui https://ejournal.stmik-time.ac.id/index.php/jurnalTIMES/article/download/240/104/548.
<br>[5] Badriya, Siti., Azzahra, Hilyatul Aulia., Kusuma, Bima Azis. (2026). "Optimasi Pencarian Data Santri Menggunakan Algoritma Binary Search Tree di PPM Al-Islam". DNS – Digital Nexus Systematic Journal, 2(1), 32–38. Diakses pada 1 Desember 2026 melalui https://jurnal.unimugo.ac.id/index.php/DNS/article/download/11/1/43.