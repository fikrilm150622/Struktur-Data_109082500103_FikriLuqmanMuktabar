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