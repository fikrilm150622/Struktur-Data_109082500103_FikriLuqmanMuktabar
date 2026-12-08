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