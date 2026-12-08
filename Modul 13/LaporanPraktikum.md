# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>

<p align="center">Fikri Luqman Muktabar - 109082500103</p>

## Dasar Teori
Linked list adalah struktur data dinamis yang terdiri dari node-node yang saling terhubung. Node berupa struct, dan penghubungnya (link) adalah komponen bertipe pointer yang terletak di dalam node tersebut[1]. Berbeda dengan array yang berukuran tetap, linked list dapat menambah atau menghapus elemen tanpa memindahkan elemen lain dan tanpa menentukan ukuran awal[1]. Multi linked list adalah pengembangan dari konsep ini, yaitu beberapa list berbeda yang saling berhubungan dan dikelola sebagai satu kesatuan.

### A. Multi Linked List<br/>
Multi linked list adalah sekumpulan list yang berbeda tetapi memiliki keterhubungan satu sama lain, dan setiap elemennya dapat membentuk list sendiri. Pada praktikum ini, list yang menjadi pusat disebut list induk, sedangkan list yang dimiliki oleh elemen induk disebut list anak.

#### 1. Konsep List Induk dan List Anak
Hubungan induk dan anak pada multi linked list mirip dengan struktur hierarki, yaitu setiap elemen hanya memiliki satu induk tetapi dapat memiliki banyak anak, dan elemen tanpa anak disebut leaf[2]. Pada contoh modul, list pegawai berperan sebagai list induk dan list anak berisi data yang menempel pada tiap pegawai. Setiap elemen pegawai menunjuk ke satu list anak miliknya sendiri, sehingga pegawai yang berbeda dapat memiliki jumlah anak yang berbeda pula. List induk dikelola dengan penunjuk awal dan akhir (head dan last).

#### 2. Representasi Struktur Multi Linked List
Representasi multi linked list pada modul menggunakan pointer. Elemen anak (elemen_list_anak) menyimpan info serta pointer next dan prev ke elemen tetangganya, dan list anak (listanak) menyimpan alamat first dan last. Elemen induk (elemen_list_induk) menyimpan info, sebuah list anak (lanak), serta pointer next dan prev. Dengan begitu, setiap elemen induk membawa list anaknya sendiri. List induk (listinduk) sendiri menyimpan alamat first dan last. Memori untuk elemen induk maupun anak dialokasikan dan dikembalikan ke sistem lewat prosedur alokasi dan dealokasi masing-masing.

#### 3. Pencarian dan Pemrosesan Elemen
Pencarian dilakukan dengan menelusuri list dari elemen pertama sampai ditemukan elemen yang info-nya sama dengan data yang dicari. Fungsi findElm mengembalikan alamat elemen jika ditemukan dan Nil jika tidak. Fungsi serupa tersedia untuk list induk dan list anak. Selain itu, ada fungsi untuk menampilkan seluruh info (printInfo), menghitung jumlah elemen (nbList), dan menghapus semua elemen beserta dealokasinya (delAll).

### B. Operasi pada Multi Linked List<br/>
Operasi dasar pada multi linked list adalah penambahan (insert) dan penghapusan (delete). Operasi ini dapat dikenakan pada list induk maupun list anak. Karena elemen anak selalu menempel pada induknya, operasi pada anak memerlukan penanganan khusus.

#### 1. Insert
Penambahan elemen anak harus diawali dengan mencari elemen induknya. Setelah induk ditemukan, elemen anak baru dialokasikan, lalu disisipkan ke list anak milik induk tersebut. Pada ilustrasi modul dengan konsep insert last, anak baru diletakkan pada posisi terakhir list anak induk yang dipilih, misalnya peg 1. Caranya dengan menelusuri list anak sampai elemen terakhir, lalu menyambungkan elemen baru melalui pointer next dan prev. Penambahan elemen induk sama dengan konsep insert pada singly, doubly, dan circular linked list.

#### 2. Delete
Seperti insert, penghapusan elemen anak juga mensyaratkan induknya diketahui lebih dahulu. Elemen anak yang dipilih, misalnya anak terakhir milik peg 1, dilepas dari list anak dan memorinya dikembalikan. Penghapusan elemen induk berbeda, karena saat sebuah induk dihapus, seluruh anak yang dimilikinya juga harus ikut dihapus. Dengan cara ini tidak ada elemen anak yang tersisa tanpa induk. Karena node dihubungkan lewat pointer, penghapusan cukup mengatur ulang pointer dan tidak perlu menggeser elemen lain[1].

#### 3. Pencarian dan Penelusuran
Penelusuran list dilakukan dengan mengikuti link next mulai dari head. Pada modul, pencarian memakai findElm, yang mengembalikan alamat elemen jika ditemukan dan Nil jika tidak. Fungsi ini tersedia untuk list induk dan list anak. Fungsi lain adalah printInfo untuk menampilkan isi list, nbList untuk menghitung elemen, dan delAll untuk menghapus seluruh elemen beserta dealokasinya.

### C. Implementasi sebagai ADT<br/>
Pada modul, multi linked list diimplementasikan sebagai ADT. Deklarasi struktur dan prototipe fungsi ditulis di multilist.h, sedangkan isi fungsinya ditulis di multilist.cpp.

#### 1. Pengelolaan Memori
Setiap elemen induk dan anak dialokasikan lewat alokasi dan alokasiAnak, yang mengembalikan alamat elemen atau Nil jika gagal. Memori dikembalikan ke sistem lewat dealokasi dan dealokasiAnak.

#### 2. Pendekatan Berorientasi Objek sebagai Pembanding
Multi linked list dapat diperlakukan sebagai satu objek yang struktur internalnya tersembunyi dan hanya diakses lewat interface, dengan konstruktor yang mengatur head menjadi NULL dan destruktor yang menghapus semua node. Modul ini memakai pendekatan prosedural lewat file header, tetapi tujuannya sama, yaitu memisahkan antarmuka dari implementasi.

## Guided  

### mll.h
```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

//operasi hapus list
void hapusListinduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

### Penjelasan Singkat 
mll.h digunakan untuk mendeklarasikan struktur data Multi Linked List berbasis linked list ganda, dengan list induk berisi kategori makanan dan list anak berisi data makanan. Struktur KategoriMakanan menyimpan idKategori dan namaKategori, sedangkan DataMakanan menyimpan idMakanan, namaMakanan, dan harga. nodeChild berisi isidata serta pointer next dan prev, dan listAnak menyimpan first dan last. nodeParent berisi isidata, pointer next dan prev, serta L_Anak sehingga setiap kategori memiliki list makanannya sendiri, sedangkan listInduk menyimpan first dan last dari list induk. Di mll.h juga berisi deklarasi prosedur dan fungsi yang akan diimplementasikan. isEmpty dan create digunakan untuk memeriksa dan membuat list kosong, alokasi dan dealokasi untuk mengelola memori node, serta insert, delete, find, dan update untuk mengelola data pada list induk maupun list anak. Prosedur printStrukturMLL(), printListInduk(), dan printListAnak() digunakan untuk menampilkan isi list, sedangkan hapusListinduk() dan hapusListAnak() untuk menghapus seluruh isi list.

### mll.cpp
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

### Penjelasan Singkat 
mll.cpp digunakan untuk mengimplementasikan fungsi dan prosedur yang telah dideklarasikan pada file mll.h. isEmptyInduk() dan isEmptyAnak() memeriksa apakah list kosong, createListInduk() dan createListAnak() membuat list kosong dengan mengisi first dan last dengan NULL, serta alokasiNodeParent() dan alokasiNodeChild() membuat node baru, sedangkan dealokasiNodeParent() dan dealokasiNodeChild() menghapus node dari memori. Prosedur insertFirst, insertLast, dan insertAfter menambahkan node di awal, akhir, atau setelah node tertentu, sedangkan deleteFirst, deleteLast, dan deleteAfter menghapus node dengan menangani kasus satu elemen. Pada list induk, penghapusan node juga menghapus seluruh anaknya lewat hapusListAnak(). findParentByID() dan updateDataParentByID() mencari dan mengubah data induk berdasarkan ID, sedangkan findChildByID() dan updateDataChildByID() menelusuri semua list anak untuk mencari dan mengubah data makanan. Prosedur printStrukturMLL(), printListInduk(), dan printListAnak() menampilkan seluruh struktur, isi list induk, dan isi list anak dari satu induk. Terakhir, hapusListInduk() menghapus seluruh induk beserta anaknya, sedangkan hapusListAnak() menghapus seluruh node pada satu list anak.

### main.cpp
```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

### Penjelasan Singkat 
main.cpp digunakan untuk menjalankan program utama yang menguji operasi pada Multi Linked List berupa menu restoran, dimulai dengan membuat list induk kosong menggunakan createListInduk(). Program kemudian membuat tiga kategori makanan menggunakan alokasiNodeParent() dan memasukkannya dengan insertFirstParent(), insertAfterParent(), dan insertLastParent(). Menu makanan dibuat menggunakan alokasiNodeChild() dan dimasukkan ke list anak tiap kategori dengan insertFirstChild() dan insertLastChild(), lalu ditampilkan dengan printStrukturMLL(). Program juga menguji pencarian menggunakan findParentByID() dan findChildByID(), serta pembaruan data menggunakan updateDataParentByID() dan updateDataChildByID(). Terakhir, program menguji penghapusan menggunakan deleteFirstChild() dan deleteLastParent(), lalu menampilkan struktur akhir menu.

## Unguided

### 1. Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat juga main.cpp untuk pemanggilan fungsi-fungsi tersebut.

### multilist.h
```C++
#ifndef MULTILIST_H
#define MULTILIST_H

#include <iostream>
using namespace std;

#define Nil NULL
typedef bool boolean;

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

boolean listEmpty(listinduk L);
boolean listEmptyAnak(listanak L);
void createList(listinduk &L);
void createListAnak(listanak &L);
address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);
address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean findElm(listinduk L, address P);
boolean findElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);
void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);
void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP (listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak (listanak &L, infotypeanak X);
void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);
void delAll(listinduk &L);

#endif
```

### multilist.cpp
```C++
#include "multilist.h"

boolean listEmpty(listinduk L){
    return (L.first == Nil);
}

boolean listEmptyAnak(listanak L){
    return (L.first == Nil);
}

void createList(listinduk &L){
    L.first = Nil;
    L.last = Nil;
}

void createListAnak(listanak &L){
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P){
    address Q = new elemen_list_induk;
    if (Q != Nil){
        Q->info = P;
        createListAnak(Q->lanak);
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

address_anak alokasiAnak(infotypeanak P){
    address_anak Q = new elemen_list_anak;
    if (Q != Nil){
        Q->info = P;
        Q->next = Nil;
        Q->prev = Nil;
    }
    return Q;
}

void dealokasi(address P){
    delete P;
}

void dealokasiAnak(address_anak P){
    delete P;
}

address findElm(listinduk L, infotypeinduk X){
    address P = L.first;
    while (P != Nil){
        if (P->info == X){
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X){
    address_anak P = Lanak.first;
    while (P != Nil){
        if (P->info == X){
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean findElm(listinduk L, address P){
    address Q = L.first;
    while (Q != Nil){
        if (Q == P){
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean findElmanak(listanak Lanak, address_anak P){
    address_anak Q = Lanak.first;
    while (Q != Nil){
        if (Q == P){
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P){
    if (P == Nil || P == L.first || !findElm(L, P)){
        return Nil;
    }
    return P->prev;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P){
    if (P == Nil || P->info != X || P == Lanak.first || !findElmanak(Lanak, P)){
        return Nil;
    }
    return P->prev;
}

void insertFirst(listinduk &L, address P){
    if (listEmpty(L)){
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec){
    P->next = Prec->next;
    P->prev = Prec;
    if (Prec->next != Nil){
        Prec->next->prev = P;
    } else {
        L.last = P;
    }
    Prec->next = P;
}

void insertLast(listinduk &L, address P){
    if (listEmpty(L)){
        insertFirst(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P){
    if (listEmptyAnak(L)){
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec){
    P->next = Prec->next;
    P->prev = Prec;
    if (Prec->next != Nil){
        Prec->next->prev = P;
    } else {
        L.last = P;
    }
    Prec->next = P;
}

void insertLastAnak(listanak &L, address_anak P){
    if (listEmptyAnak(L)){
        insertFirstAnak(L, P);
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P){
    P = L.first;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLast(listinduk &L, address &P){
    P = L.last;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec){
    P = Prec->next;
    if (P != Nil){
        Prec->next = P->next;
        if (P->next != Nil){
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X){
    address P = findElm(L, X);
    if (P != Nil){
        address Q;
        if (P == L.first){
            delFirst(L, Q);
        } else if (P == L.last){
            delLast(L, Q);
        } else {
            delAfter(L, Q, P->prev);
        }
        address_anak A;
        while (!listEmptyAnak(Q->lanak)){
            delFirstAnak(Q->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(Q);
    }
}

void delFirstAnak(listanak &L, address_anak &P){
    P = L.first;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.first = P->next;
        L.first->prev = Nil;
        P->next = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P){
    P = L.last;
    if (L.first == L.last){
        L.first = Nil;
        L.last = Nil;
    } else {
        L.last = P->prev;
        L.last->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec){
    P = Prec->next;
    if (P != Nil){
        Prec->next = P->next;
        if (P->next != Nil){
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X){
    address_anak P = findElm(L, X);
    if (P != Nil){
        address_anak Q;
        if (P == L.first){
            delFirstAnak(L, Q);
        } else if (P == L.last){
            delLastAnak(L, Q);
        } else {
            delAfterAnak(L, Q, P->prev);
        }
        dealokasiAnak(Q);
    }
}

void printInfo(listinduk L){
    address P = L.first;
    if (P == Nil){
        cout << "List induk kosong" << endl;
    }
    while (P != Nil){
        cout << "Induk : " << P->info << endl;
        printInfoAnak(P->lanak);
        P = P->next;
    }
}

int nbList(listinduk L){
    int n = 0;
    address P = L.first;
    while (P != Nil){
        n++;
        P = P->next;
    }
    return n;
}

void printInfoAnak(listanak Lanak){
    address_anak P = Lanak.first;
    if (P == Nil){
        cout << "    (tidak punya anak)" << endl;
    }
    while (P != Nil){
        cout << "    Anak : " << P->info << endl;
        P = P->next;
    }
}

int nbListAnak(listanak Lanak){
    int n = 0;
    address_anak P = Lanak.first;
    while (P != Nil){
        n++;
        P = P->next;
    }
    return n;
}

void delAll(listinduk &L){
    address P;
    address_anak A;
    while (!listEmpty(L)){
        delFirst(L, P);
        while (!listEmptyAnak(P->lanak)){
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(P);
    }
}
```

### main.cpp
```C++
#include "multilist.h"

int main()
{
    listinduk L;
    createList(L);

    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));

    address P = findElm(L, 1);
    insertLastAnak(P->lanak, alokasiAnak(11));
    insertLastAnak(P->lanak, alokasiAnak(12));
    insertLastAnak(P->lanak, alokasiAnak(13));

    P = findElm(L, 3);
    insertLastAnak(P->lanak, alokasiAnak(31));
    insertFirstAnak(P->lanak, alokasiAnak(30));
    insertAfterAnak(P->lanak, alokasiAnak(32), findElm(P->lanak, 31));

    cout << "=== Setelah insert ===" << endl;
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;
    cout << "Jumlah anak peg 1 : " << nbListAnak(findElm(L, 1)->lanak) << endl;

    address_anak A;
    P = findElm(L, 1);
    delLastAnak(P->lanak, A);
    cout << "\nAnak yang dihapus dari peg 1 : " << A->info << endl;
    dealokasiAnak(A);

    delPAnak(findElm(L, 3)->lanak, 31);

    cout << "\n=== Setelah delete anak ===" << endl;
    printInfo(L);

    delP(L, 1);
    cout << "\n=== Setelah delete induk peg 1 ===" << endl;
    printInfo(L);

    delAll(L);
    cout << "\n=== Setelah delAll ===" << endl;
    printInfo(L);

    return 0;
}
```

### Output 1

![Screenshot Output Unguided 1_1](Output/Unguided_1.1.png) 

### Penjelasan  
multilist.h digunakan untuk menyimpan deklarasi struktur data Multi Linked List berbasis pointer yang terdiri dari list induk dan list anak, yang keduanya berbentuk doubly linked list. Struct elemen_list_anak memiliki field info, next, dan prev, sedangkan struct elemen_list_induk memiliki field info, lanak sebagai list anak milik induk tersebut, serta next dan prev. File ini juga berisi tipe address dan address_anak sebagai pointer, tipe boolean, konstanta Nil sebagai NULL, serta deklarasi fungsi dan prosedur untuk membuat list, alokasi, dealokasi, mencari elemen, insert, delete, menampilkan isi list, menghitung jumlah elemen, dan menghapus seluruh list.

Kemudian, multilist.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada multilist.h. alokasi dan alokasiAnak membuat elemen baru dengan next dan prev bernilai Nil, dan alokasi untuk induk juga membuat list anak yang kosong. Prosedur insert dan delete (First, After, Last) pada induk dan anak bekerja dengan cara yang sama, yaitu menyambungkan atau melepas elemen sambil memperbarui next, prev, first, dan last. findElm digunakan untuk mencari elemen berdasarkan info dari awal list, dan mengembalikan alamat elemen jika ditemukan atau Nil jika tidak. delP menghapus induk dengan info tertentu beserta seluruh anaknya, sedangkan delPAnak hanya menghapus satu anak dengan info tertentu. printInfo menampilkan setiap induk beserta anak-anaknya, nbList dan nbListAnak menghitung jumlah elemen, dan delAll menghapus semua induk beserta anaknya dari memori.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu membuat list induk kosong lalu memasukkan induk 1, 2, dan 3 dengan insertLast. Setelah itu, program mencari induk 1 dan 3 dengan findElm untuk menambahkan anak menggunakan insertLastAnak, insertFirstAnak, dan insertAfterAnak, kemudian menampilkan isi list beserta jumlah induk dan jumlah anak induk 1. Program lalu menghapus anak terakhir induk 1 dengan delLastAnak dan anak 31 dengan delPAnak, menghapus induk 1 beserta anaknya dengan delP, dan terakhir menghapus seluruh list dengan delAll sehingga list menjadi kosong.

### 2. Buatlah ADT Multi Linked list di dalam file circularlist.h, kemudian buat implementasi ADT Doubly Linked list pada file circularlist.cpp, lalu coba hasil implementasi ADT pada file main.cpp

### circularlist.h
```C++
#ifndef CIRCULARLIST_H
#define CIRCULARLIST_H

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

### circularlist.cpp
```C++
#include "circularlist.h"

void createList(List &L){
    L.First = Nil;
}

address alokasi(infotype x){
    address P = new ElmList;
    if (P != Nil){
        P->info = x;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address &P){
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P){
    if (L.First == Nil){
        L.First = P;
        P->next = P;
    } else {
        address Q = L.First;
        while (Q->next != L.First){
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P){
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P){
    if (L.First == Nil){
        insertFirst(L, P);
    } else {
        address Q = L.First;
        while (Q->next != L.First){
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P){
    if (L.First == Nil){
        P = Nil;
    } else if (L.First->next == L.First){
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Q = L.First;
        while (Q->next != L.First){
            Q = Q->next;
        }
        P = L.First;
        L.First = P->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P){
    P = Prec->next;
    if (P == Prec){            
        L.First = Nil;
    } else {
        Prec->next = P->next;
        if (P == L.First){     
            L.First = P->next;
        }
    }
    P->next = Nil;
}

void deleteLast(List &L, address &P){
    if (L.First == Nil){
        P = Nil;
    } else if (L.First->next == L.First){
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Q = L.First;
        while (Q->next->next != L.First){
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x){
    if (L.First == Nil){
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim){
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L){
    if (L.First != Nil){
        address P = L.First;
        do {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl;
            P = P->next;
            if (P != L.First){      
                cout << endl;
            }
        } while (P != L.First);
    }
}
```

### main.cpp
```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout<<"coba insert first, last, dan after"<<endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L,P1);

    P1 = createData("Fahmi", "06", 'l',3.45);
    insertLast(L,P1);
    P1 = createData("Bobi", "02", 'l',3.71);
    insertFirst(L,P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L,P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L,P1);

    x.nim = "02";
    P1 = findElm(L,x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "07";
    P1 = findElm(L,x);
    P2 = createData("Hilmi", "08", 'l', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L,x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);
    return 0;
}
```

### Output 2

![Screenshot Output Unguided 1_2](Output/Unguided_1.2.png) 

### Penjelasan  
circularlist.h digunakan untuk menyimpan deklarasi struktur data Circular Linked List yang menyimpan data mahasiswa, dengan struct mahasiswa berisi nama, nim, jenis_kelamin, dan ipk. File ini juga berisi tipe address sebagai pointer ke ElmList yang memiliki field info dan next, struct List dengan field First, konstanta Nil sebagai NULL, serta deklarasi fungsi dan prosedur untuk membuat list, alokasi, dealokasi, insert, delete, mencari elemen, dan menampilkan isi list.

Kemudian, circularlist.cpp digunakan untuk menuliskan implementasi fungsi dan prosedur pada circularlist.h. insertFirst dan insertLast menambahkan elemen di awal dan akhir list, dengan elemen terakhir selalu menunjuk kembali ke First. insertAfter menyisipkan elemen setelah Prec. deleteFirst, deleteAfter, dan deleteLast melepas elemen di awal, setelah Prec, dan di akhir list, sambil menjaga sifat circular. findElm mencari elemen berdasarkan nim dari First sampai kembali ke First, lalu mengembalikan alamat elemen jika ditemukan atau Nil jika tidak. printInfo menampilkan nama, NIM, L/P, dan IPK setiap mahasiswa, dengan baris kosong hanya di antara dua mahasiswa.

Lalu, main.cpp digunakan untuk menjalankan program utama, yaitu membuat list kosong, lalu memasukkan data dengan createData, insertFirst, dan insertLast. Setelah itu, Cindi, Hilmi, dan Eli disisipkan dengan insertAfter setelah elemen yang dicari menggunakan findElm. Terakhir, isi list ditampilkan dengan printInfo. Output yang dihasilkan sesuai dengan Gambar 13-11, yaitu data delapan mahasiswa dengan urutan Ali, Bobi, Cindi, Danu, Eli, Fahmi, Gita, dan Hilmi.

## Kesimpulan 
Berdasarkan praktikum yang telah dilakukan, dapat disimpulkan bahwa Multi Linked List merupakan struktur data yang terdiri dari beberapa list yang saling berhubungan, dengan setiap elemen list induk memiliki list anak sendiri. Pada operasi insert dan delete elemen anak, induknya harus dicari terlebih dahulu, sedangkan saat elemen induk dihapus, seluruh anaknya juga harus ikut dihapus. Pada bagian guided, dibuat ADT Multi Linked List untuk menu restoran dengan operasi insert, delete, find, update, dan print. Pada bagian unguided, dibuat ADT Multi Linked List berbasis doubly linked list serta ADT Circular Linked List untuk data mahasiswa, dengan elemen terakhir yang selalu menunjuk kembali ke First. Dari hasil program, data mahasiswa yang ditambahkan dengan insertFirst, insertLast, dan insertAfter tampil berurutan sesuai NIM 01 sampai 08.

## Referensi
[1] Fitra, Muhammad Rizki Andrian., Effendi, Ali Afrrahman S., Ramadhani, Fanny. (2025). "Implementasi Python dalam Pengolahan Data Pribadi Mahasiswa Ilmu Komputer Angkatan 23 pada Universitas Negeri Medan Menggunakan Struktur Data Linked List". JATI (Jurnal Mahasiswa Teknik Informatika), 9(1), 51–58. Diakses pada 8 Desember 2026 melalui https://doi.org/10.36040/jati.v9i1.12164.
<br>[2] Yunus, Mahmud. (2008). "Implementasi Algoritma Adjacency List Model pada Hierarchical Data Structure untuk Dinamisasi Layanan STIMATA M-Academic". Jurnal Ilmiah Teknologi dan Informasi ASIA, 2(2), 51–64. Diakses pada 8 Desember 2026 melalui https://jurnal.asia.ac.id/index.php/jitika/article/download/38/29/103.