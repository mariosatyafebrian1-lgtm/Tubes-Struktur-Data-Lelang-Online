#include <iostream>
#include "MLL/MLL.h"

using namespace std;

int main() {
    MultiList L;

    createList(L);


// INPUT PESERTA

    Peserta p1;
    p1.ID = "P001";
    p1.nama = "Andi";
    p1.saldoDeposit = 10000000;

    adrPeserta P = createElemenPeserta(p1);
    addPeserta(L.peserta, P);



// INPUT BARANG


    Barang b1;
    b1.kode = "B001";
    b1.nama = "Laptop";
    b1.kategori = "Elektronik";
    b1.hargaAwal = 5000000;
    b1.statusDitutup = false;

    adrBarang B = createElemenBarang(b1);
    addBarang(L.barang, B);


// INPUT BID / RELASI


    Bid bid1;
    bid1.IDBid = "T001";
    bid1.nominal = 5500000;
    bid1.urutanWaktu = 1;

    adrRelasi R = createElemenRelasi(bid1, P, B);
    addRelasi(L.relasi, R);


// TAMPILKAN DATA


    cout << "=== DATA PESERTA ===" << endl;
    displayPeserta(L.peserta);

    cout << "\n=== DATA BARANG ===" << endl;
    displayBarang(L.barang);

    cout << "\n=== DATA BID ===" << endl;
    displayRelasi(L.relasi);

    return 0;
}

