#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

typedef struct elmPeserta *adrPeserta;
typedef struct elmBarang *adrBarang;
typedef struct elmRelasi *adrRelasi;
struct BST;

//PESERTA
struct Peserta {
    string ID;
    string nama;
    long long saldoDeposit;
};

// INFO BARANG
struct Barang {
    string kode;
    string nama;
    string kategori;
    long long hargaAwal;
    bool statusDitutup;
    time_t waktuBerakhir;
};

// INFO BID
struct Bid {
    string IDBid;
    long long nominal;
    int urutanWaktu;
};

// ELEMEN PESERTA (SLL)
struct elmPeserta {
    Peserta info;
    adrPeserta next;
};

// ELEMEN BARANG (DLL)
struct elmBarang {
    Barang info;
    adrBarang next;
    adrBarang prev;
};

// ELEMEN RELASI (DLL)
struct elmRelasi {
    Bid info;

    adrPeserta peserta;
    adrBarang barang;

    adrRelasi next;
    adrRelasi prev;
};

// LIST PESERTA
struct ListPeserta {
    adrPeserta first;
};

// LIST BARANG
struct ListBarang {
    adrBarang first;
    adrBarang last;
};

// LIST RELASI
struct ListRelasi {
    adrRelasi first;
    adrRelasi last;
};

// MULTI LINKED LIST
struct MultiList {
    ListPeserta peserta;
    ListBarang barang;
    ListRelasi relasi;
};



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
void addRelasi(ListRelasi &L, BST &T, adrRelasi R);
void deleteRelasi(ListRelasi &L, BST &T, adrRelasi R);
void deletePeserta(ListPeserta &LP, ListRelasi &LR, BST &T, string ID);
void deleteBarang(ListBarang &LB, ListRelasi &LR, BST &T, string kode);
bool isRelated(ListRelasi L,adrPeserta P,adrBarang B);
void displayPeserta(ListPeserta L);
void displayBarang(ListBarang L);
void displayRelasi(ListRelasi L);
void displayPesertaBarang(ListPeserta LP,ListRelasi LR);
void displayBarangPeserta(ListBarang LB,ListRelasi LR);
int countBidByPeserta(ListRelasi L, adrPeserta P);
int countBidByBarang(ListRelasi L, adrBarang B);

#endif
