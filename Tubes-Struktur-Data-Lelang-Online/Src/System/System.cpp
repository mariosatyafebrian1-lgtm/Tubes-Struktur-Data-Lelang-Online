#include "System.h"
#include <iostream>
#include <string>

using namespace std;

// Inisialisasi sistem
void buatSistem(MultiList &L, BST &T) {
    createList(L);
    createBST(T);
}

// Menambahkan peserta
void tambahPeserta(MultiList &L) {
    Peserta data;
    adrPeserta P;

    cout << "\n=== TAMBAH PESERTA ===" << endl;

    cout << "Masukkan ID Peserta : ";
    cin >> data.ID;

    // Memeriksa ID peserta
    P = searchPeserta(L.peserta, data.ID);

    if (P != nullptr) {
        cout << "ID peserta sudah terdaftar!" << endl;
    } else {
        cout << "Masukkan Nama Peserta : ";
        cin.ignore();
        getline(cin, data.nama);

        // Deposit tidak digunakan
        data.saldoDeposit = 0;

        P = createElemenPeserta(data);
        addPeserta(L.peserta, P);

        cout << "Peserta berhasil ditambahkan!" << endl;
    }
}
