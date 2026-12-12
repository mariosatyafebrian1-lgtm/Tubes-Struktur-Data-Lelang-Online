#include "MLL.h"
#include "BST/BST.h"

void createList(MultiList &L) {
/* I.S. : MultiList belum diinisialisasi.
F.S. : List peserta, barang, dan relasi dalam keadaan kosong.*/

    L.peserta.first = nullptr;

    L.barang.first = nullptr;
    L.barang.last = nullptr;

    L.relasi.first = nullptr;
    L.relasi.last = nullptr;
}

bool isEmptyPeserta(ListPeserta L) {
/*I.S. : List peserta sudah tersedia.
F.S. : Mengembalikan true jika list peserta kosong,
       dan false jika tidak kosong.*/

    return L.first == nullptr;
}

bool isEmptyBarang(ListBarang L) {
/*I.S. : List barang sudah tersedia.
F.S. : Mengembalikan true jika list barang kosong,
       dan false jika tidak kosong.*/

    return L.first == nullptr;
}

bool isEmptyRelasi(ListRelasi L) {
/*I.S. : List relasi sudah tersedia.
F.S. : Mengembalikan true jika list relasi kosong,
       dan false jika tidak kosong.*/

    return L.first == nullptr;
}

adrPeserta createElemenPeserta(Peserta data) {
/*I.S. : Data peserta sudah tersedia.
F.S. : Terbentuk elemen peserta baru berisi data peserta
       dengan pointer next bernilai nullptr.*/

    adrPeserta P = new elmPeserta;

    P->info = data;
    P->next = nullptr;

    return P;
}

adrBarang createElemenBarang(Barang data) {
/*I.S. : Data barang sudah tersedia.
F.S. : Terbentuk elemen barang baru berisi data barang
       dengan pointer next dan prev bernilai nullptr.*/

    adrBarang P = new elmBarang;

    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;

    return P;
}

adrRelasi createElemenRelasi(Bid data,adrPeserta P,adrBarang B) {
/*I.S. : Data bid, alamat peserta, dan alamat barang tersedia.
F.S. : Terbentuk elemen relasi yang menghubungkan peserta,
       barang, dan bid dengan pointer next dan prev nullptr.*/

    adrRelasi R = new elmRelasi;

    R->info = data;

    R->peserta = P;
    R->barang = B;

    R->next = nullptr;
    R->prev = nullptr;

    return R;
}

adrPeserta searchPeserta(ListPeserta L, string ID) {
/*I.S. : List peserta dan ID peserta yang dicari tersedia.
F.S. : Mengembalikan alamat elemen peserta jika ID ditemukan,
       atau nullptr jika tidak ditemukan.*/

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
/*I.S. : List barang dan kode barang yang dicari tersedia.
F.S. : Mengembalikan alamat elemen barang jika kode ditemukan,
       atau nullptr jika tidak ditemukan.*/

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
/*I.S. : List relasi dan ID bid yang dicari tersedia.
F.S. : Mengembalikan alamat elemen relasi jika ID bid ditemukan,
       atau nullptr jika tidak ditemukan.*/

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
/*I.S. : List peserta tersedia dan elemen peserta baru tersedia.
F.S. : Elemen peserta ditambahkan pada posisi pertama list
       jika alamat elemen tidak nullptr.*/

    if (P != nullptr) {
        P->next = L.first;
        L.first = P;
    }
}

void addBarang(ListBarang &L, adrBarang P) {
/*I.S. : List barang tersedia dan elemen barang baru tersedia.
F.S. : Elemen barang ditambahkan pada posisi terakhir list
       jika alamat elemen tidak nullptr.*/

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

void addRelasi(ListRelasi &L, BST &T, adrRelasi R) {
/*I.S. : List relasi, BST, dan elemen relasi baru tersedia.
F.S. : Elemen relasi ditambahkan pada posisi pertama list
       dan bid dimasukkan ke dalam BST jika alamat elemen
       tidak nullptr.*/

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

        insertBST(T, R);
    }
}

void deleteRelasi(ListRelasi &L, BST &T, adrRelasi R) {
/*I.S. : List relasi, BST, dan alamat elemen relasi tersedia.
F.S. : Node bid dihapus dari BST, elemen relasi dihapus
       dari list, dan memorinya dibebaskan.*/

    if (R != nullptr) {
        deleteBST(T, R->info.nominal, R);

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

void deletePeserta(ListPeserta &LP, ListRelasi &LR, BST &T, string ID) {
/*I.S. : List peserta, list relasi, BST, dan ID peserta tersedia.
F.S. : Seluruh relasi yang terhubung dengan peserta dihapus
       beserta node bid di BST, kemudian elemen peserta
       dihapus dari list.*/

    adrPeserta P = searchPeserta(LP, ID);

    if (P != nullptr) {
        adrRelasi R = LR.first;

        // Menghapus seluruh relasi peserta
        while (R != nullptr) {
            adrRelasi temp = R->next;

            if (R->peserta == P) {
                deleteRelasi(LR, T, R);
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

void deleteBarang(ListBarang &LB, ListRelasi &LR, BST &T, string kode) {
/*I.S. : List barang, list relasi, BST, dan kode barang tersedia.
F.S. : Seluruh relasi yang terhubung dengan barang dihapus
       beserta node bid di BST, kemudian elemen barang
       dihapus dari list.*/

    adrBarang P = searchBarang(LB, kode);

    if (P != nullptr) {
        adrRelasi R = LR.first;

        // Menghapus seluruh relasi barang
        while (R != nullptr) {
            adrRelasi temp = R->next;

            if (R->barang == P) {
                deleteRelasi(LR, T, R);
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

bool isRelated(ListRelasi L,adrPeserta P,adrBarang B) {
/*I.S. : List relasi, alamat peserta, dan alamat barang tersedia.
F.S. : Mengembalikan true jika peserta memiliki relasi
       dengan barang, dan false jika tidak memiliki relasi.*/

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
/*I.S. : List peserta tersedia.
F.S. : Seluruh data peserta ditampilkan ke layar.*/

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
/*I.S. : List barang tersedia.
F.S. : Seluruh data barang beserta status lelang ditampilkan
       ke layar.*/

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
/*I.S. : List relasi tersedia.
F.S. : Seluruh data bid beserta peserta dan barang yang
       berhubungan ditampilkan ke layar.*/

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

void displayPesertaBarang(ListPeserta LP,ListRelasi LR) {
/*I.S. : List peserta dan list relasi tersedia.
F.S. : Seluruh peserta beserta barang yang pernah ditawar
       dan nominal bid-nya ditampilkan ke layar.*/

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

void displayBarangPeserta(ListBarang LB,ListRelasi LR) {
/*I.S. : List barang dan list relasi tersedia.
F.S. : Seluruh barang beserta peserta yang pernah menawar
       dan nominal bid-nya ditampilkan ke layar.*/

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
/*I.S. : List relasi dan alamat peserta tersedia.
F.S. : Mengembalikan jumlah bid yang dilakukan oleh peserta.*/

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
/*I.S. : List relasi dan alamat barang tersedia.
F.S. : Mengembalikan jumlah bid yang dilakukan pada barang.*/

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



