#include "System.h"
#include <iostream>
#include <string>

using namespace std;

<<<<<<< HEAD
<<<<<<< HEAD
=======
// Inisialisasi sistem
>>>>>>> 09de398534b1b48820e690279e7119c539185984
=======
// Inisialisasi sistem
>>>>>>> 09de398534b1b48820e690279e7119c539185984
void buatSistem(MultiList &L, BST &T) {
    createList(L);
    createBST(T);
}

<<<<<<< HEAD
<<<<<<< HEAD
=======
// Menambahkan peserta
>>>>>>> 09de398534b1b48820e690279e7119c539185984
=======
// Menambahkan peserta
>>>>>>> 09de398534b1b48820e690279e7119c539185984
void tambahPeserta(MultiList &L) {
    Peserta data;
    adrPeserta P;

    cout << "\n=== TAMBAH PESERTA ===" << endl;

    cout << "Masukkan ID Peserta : ";
    cin >> data.ID;

<<<<<<< HEAD
<<<<<<< HEAD
=======
    // Memeriksa ID peserta
>>>>>>> 09de398534b1b48820e690279e7119c539185984
=======
    // Memeriksa ID peserta
>>>>>>> 09de398534b1b48820e690279e7119c539185984
    P = searchPeserta(L.peserta, data.ID);

    if (P != nullptr) {
        cout << "ID peserta sudah terdaftar!" << endl;
    } else {
        cout << "Masukkan Nama Peserta : ";
        cin.ignore();
        getline(cin, data.nama);

<<<<<<< HEAD
<<<<<<< HEAD
=======
        // Deposit tidak digunakan
>>>>>>> 09de398534b1b48820e690279e7119c539185984
=======
        // Deposit tidak digunakan
>>>>>>> 09de398534b1b48820e690279e7119c539185984
        data.saldoDeposit = 0;

        P = createElemenPeserta(data);
        addPeserta(L.peserta, P);

        cout << "Peserta berhasil ditambahkan!" << endl;
    }
}
