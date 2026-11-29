#include "MLL.h"

void createList(MultiList &L) {
    L.peserta.first = nullptr;

    L.barang.first = nullptr;
    L.barang.last = nullptr;

    L.relasi.first = nullptr;
    L.relasi.last = nullptr;
}

bool isEmptyPeserta(ListPeserta L) {
    return L.first == nullptr;
}

bool isEmptyBarang(ListBarang L) {
    return L.first == nullptr;
}

bool isEmptyRelasi(ListRelasi L) {
    return L.first == nullptr;
}

adrPeserta createElemenPeserta(Peserta data) {
    adrPeserta P = new elmPeserta;

    P->info = data;
    P->next = nullptr;

    return P;
}

adrBarang createElemenBarang(Barang data) {
    adrBarang P = new elmBarang;

    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;

    return P;
}

adrRelasi createElemenRelasi(Bid data,adrPeserta P,adrBarang B) {
    adrRelasi R = new elmRelasi;

    R->info = data;

    R->peserta = P;
    R->barang = B;

    R->next = nullptr;
    R->prev = nullptr;

    return R;
}

adrPeserta searchPeserta(ListPeserta L, string ID) {
    adrPeserta P = L.first;
    adrPeserta hasil = nullptr;

    while (P != nullptr && hasil == nullptr) {
        if (P->info.ID == ID) {
            hasil = P;
        } else {
            P = P->next;
        }
    }

    return hasil;
}

adrBarang searchBarang(ListBarang L, string kode) {
    adrBarang P = L.first;
    adrBarang hasil = nullptr;

    while (P != nullptr && hasil == nullptr) {
        if (P->info.kode == kode) {
            hasil = P;
        } else {
            P = P->next;
        }
    }

    return hasil;
}

adrRelasi searchRelasi(ListRelasi L, string IDBid) {
    adrRelasi R = L.first;
    adrRelasi hasil = nullptr;

    while (R != nullptr && hasil == nullptr) {
        if (R->info.IDBid == IDBid) {
            hasil = R;
        } else {
            R = R->next;
        }
    }

    return hasil;
}

void addPeserta(ListPeserta &L, adrPeserta P) {
    if (P != nullptr) {
        P->next = L.first;
        L.first = P;
    }
}

void addBarang(ListBarang &L, adrBarang P) {
    if (P != nullptr) {
        P->next = nullptr;
        P->prev = nullptr;

        if (isEmptyBarang(L)) {
            L.first = P;
            L.last = P;
        } else {
            P->prev = L.last;
            L.last->next = P;
            L.last = P;
        }
    }
}

void addRelasi(ListRelasi &L, adrRelasi R) {
    if (R != nullptr) {
        R->prev = nullptr;
        R->next = L.first;

        if (isEmptyRelasi(L)) {
            L.first = R;
            L.last = R;
        } else {
            L.first->prev = R;
            L.first = R;
        }
    }
}

void deleteRelasi(ListRelasi &L, adrRelasi R) {
    if (R != nullptr) {
        if (R == L.first && R == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (R == L.first) {
            L.first = R->next;
            L.first->prev = nullptr;
        } else if (R == L.last) {
            L.last = R->prev;
            L.last->next = nullptr;
        } else {
            R->prev->next = R->next;
            R->next->prev = R->prev;
        }

        delete R;
    }
}

void deletePeserta(
    ListPeserta &LP,
    ListRelasi &LR,
    string ID
) {
    adrPeserta P = searchPeserta(LP, ID);

    if (P != nullptr) {
        adrRelasi R = LR.first;

        // Menghapus seluruh relasi peserta
        while (R != nullptr) {
            adrRelasi temp = R->next;

            if (R->peserta == P) {
                deleteRelasi(LR, R);
            }

            R = temp;
        }

        // Menghapus peserta dari SLL
        if (P == LP.first) {
            LP.first = P->next;
        } else {
            adrPeserta Q = LP.first;

            while (Q->next != P) {
                Q = Q->next;
            }

            Q->next = P->next;
        }

        delete P;
    }
}

void deleteBarang(
    ListBarang &LB,
    ListRelasi &LR,
    string kode
) {
    adrBarang P = searchBarang(LB, kode);

    if (P != nullptr) {
        adrRelasi R = LR.first;

        // Menghapus seluruh relasi barang
        while (R != nullptr) {
            adrRelasi temp = R->next;

            if (R->barang == P) {
                deleteRelasi(LR, R);
            }

            R = temp;
        }

        // Menghapus barang dari DLL
        if (P == LB.first && P == LB.last) {
            LB.first = nullptr;
            LB.last = nullptr;
        } else if (P == LB.first) {
            LB.first = P->next;
            LB.first->prev = nullptr;
        } else if (P == LB.last) {
            LB.last = P->prev;
            LB.last->next = nullptr;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
        }

        delete P;
    }
}

bool isRelated(
    ListRelasi L,
    adrPeserta P,
    adrBarang B
) {
    adrRelasi R = L.first;
    bool ditemukan = false;

    while (R != nullptr && !ditemukan) {
        if (R->peserta == P && R->barang == B) {
            ditemukan = true;
        } else {
            R = R->next;
        }
    }

    return ditemukan;
}

void displayPeserta(ListPeserta L) {
    adrPeserta P = L.first;

    while (P != nullptr) {
        cout << "ID Peserta : " << P->info.ID << endl;
        cout << "Nama       : " << P->info.nama << endl;
        cout << "Deposit    : Rp" << P->info.saldoDeposit << endl;
        cout << "--------------------------" << endl;

        P = P->next;
    }
}

void displayBarang(ListBarang L) {
    adrBarang P = L.first;

    while (P != nullptr) {
        cout << "Kode Barang : " << P->info.kode << endl;
        cout << "Nama Barang : " << P->info.nama << endl;
        cout << "Kategori    : " << P->info.kategori << endl;
        cout << "Harga Awal  : Rp" << P->info.hargaAwal << endl;

        if (P->info.statusDitutup) {
            cout << "Status      : Ditutup" << endl;
        } else {
            cout << "Status      : Dibuka" << endl;
        }

        cout << "--------------------------" << endl;

        P = P->next;
    }
}

void displayRelasi(ListRelasi L) {
    adrRelasi R = L.first;

    while (R != nullptr) {
        cout << "ID Bid      : " << R->info.IDBid << endl;
        cout << "Peserta     : " << R->peserta->info.nama << endl;
        cout << "Barang      : " << R->barang->info.nama << endl;
        cout << "Nominal Bid : Rp" << R->info.nominal << endl;

        cout << "--------------------------" << endl;

        R = R->next;
    }
}

void displayPesertaBarang(
    ListPeserta LP,
    ListRelasi LR
) {
    adrPeserta P = LP.first;

    while (P != nullptr) {
        cout << "\nPeserta: " << P->info.nama << endl;

        adrRelasi R = LR.first;
        bool ada = false;

        while (R != nullptr) {
            if (R->peserta == P) {
                cout << "- " << R->barang->info.nama
                     << " | Rp" << R->info.nominal << endl;

                ada = true;
            }

            R = R->next;
        }

        if (!ada) {
            cout << "- Belum pernah melakukan bid." << endl;
        }

        P = P->next;
    }
}

void displayBarangPeserta(
    ListBarang LB,
    ListRelasi LR
) {
    adrBarang P = LB.first;

    while (P != nullptr) {
        cout << "\nBarang: " << P->info.nama << endl;

        adrRelasi R = LR.first;
        bool ada = false;

        while (R != nullptr) {
            if (R->barang == P) {
                cout << "- " << R->peserta->info.nama
                     << " | Rp" << R->info.nominal << endl;

                ada = true;
            }

            R = R->next;
        }

        if (!ada) {
            cout << "- Belum ada penawaran." << endl;
        }

        P = P->next;
    }
}

int countBidByPeserta(ListRelasi L, adrPeserta P) {
    adrRelasi R = L.first;
    int jumlah = 0;

    while (R != nullptr) {
        if (R->peserta == P) {
            jumlah++;
        }

        R = R->next;
    }

    return jumlah;
}

int countBidByBarang(ListRelasi L, adrBarang B) {
    adrRelasi R = L.first;
    int jumlah = 0;

    while (R != nullptr) {
        if (R->barang == B) {
            jumlah++;
        }

        R = R->next;
    }

    return jumlah;
}



void createList(MultiList &L);
bool isEmptyPeserta(ListPeserta L);
bool isEmptyBarang(ListBarang L);
bool isEmptyRelasi(ListRelasi L);
adrPeserta createElemenPeserta(Peserta data);
adrBarang createElemenBarang(Barang data);
adrRelasi createElemenRelasi(Bid data,adrPeserta P,adrBarang B);
adrPeserta searchPeserta(ListPeserta L, string ID);
adrBarang searchBarang(ListBarang L, string kode);
adrRelasi searchRelasi(ListRelasi L, string IDBid);
void addPeserta(ListPeserta &L, adrPeserta P);
void addBarang(ListBarang &L, adrBarang P);
void addRelasi(ListRelasi &L, adrRelasi R);
void deleteRelasi(ListRelasi &L, adrRelasi R);
void deletePeserta(ListPeserta &LP,ListRelasi &LR,string ID);
void deleteBarang(ListBarang &LB,ListRelasi &LR,string kode);
bool isRelated(ListRelasi L,adrPeserta P,adrBarang B);
void displayPeserta(ListPeserta L);
void displayBarang(ListBarang L);
void displayRelasi(ListRelasi L);
void displayPesertaBarang(ListPeserta LP,ListRelasi LR);
void displayBarangPeserta(ListBarang LB,ListRelasi LR);
int countBidByPeserta(ListRelasi L, adrPeserta P);
int countBidByBarang(ListRelasi L, adrBarang B);
