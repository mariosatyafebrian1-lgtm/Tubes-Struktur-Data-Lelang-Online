#include "System.h"
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

int nomorBid = 1;

void buatSistem(MultiList &L, BST &T) {
    createList(L);
    createBST(T);
}

void tambahPeserta(MultiList &L) {
    Peserta data;
    adrPeserta P;

    cout << "\n=== TAMBAH PESERTA ===" << endl;

    cout << "Masukkan ID Peserta : ";
    cin >> data.ID;

    P = searchPeserta(L.peserta, data.ID);

    if (P != nullptr) {
        cout << "ID peserta sudah terdaftar!" << endl;
    } else {
        cout << "Nama Peserta : ";
        cin.ignore();
        getline(cin, data.nama);

        data.saldoDeposit = 0;

        P = createElemenPeserta(data);
        addPeserta(L.peserta, P);

        cout << "Peserta berhasil ditambahkan!" << endl;
    }
}

void tambahBarang(MultiList &L) {
    Barang data;
    adrBarang B;
    int durasi;

    cout << "\n=== TAMBAH BARANG LELANG ===" << endl;

    cout << "Kode Barang : ";
    cin >> data.kode;

    B = searchBarang(L.barang, data.kode);

    if (B != nullptr) {
        cout << "Kode barang sudah digunakan!" << endl;
        return;
    }

    cout << "Nama Barang : ";
    cin.ignore();
    getline(cin, data.nama);

    cout << "Kategori Barang : ";
    getline(cin, data.kategori);

    cout << "Harga Awal : ";
    cin >> data.hargaAwal;

    cout << "Durasi Lelang (menit) : ";
    cin >> durasi;

    if (data.hargaAwal <= 0 || durasi <= 0) {
        cout << "Harga dan durasi harus lebih dari 0!" << endl;
        return;
    }

    data.statusDitutup = false;

    data.waktuBerakhir = time(nullptr) + (durasi * 60);

    B = createElemenBarang(data);
    addBarang(L.barang, B);

    cout << "Barang berhasil ditambahkan!" << endl;
    cout << "Lelang telah dimulai!" << endl;
}

void tambahDeposit(MultiList &L) {
    string ID;
    long long nominal;
    adrPeserta P;

    cout << "Masukkan ID Peserta: ";
    cin >> ID;

    P = searchPeserta(L.peserta, ID);

    if (P != nullptr) {
        cout << "Nominal Deposit: ";
        cin >> nominal;

        if (nominal > 0) {
            P->info.saldoDeposit += nominal;
            cout << "Deposit berhasil!";
        } else {
            cout << "Nominal tidak valid!";
        }
    } else {
        cout << "Peserta tidak ditemukan!";
    }
}

void tampilBarang(ListBarang LB) {
    adrBarang B = LB.first;

    cout << "\n=== DAFTAR BARANG LELANG ===" << endl;

    if (B == nullptr) {
        cout << "Belum ada barang lelang." << endl;
        return;
    }

    while (B != nullptr) {
        cout << "\nKode Barang : " << B->info.kode << endl;
        cout << "Nama Barang : " << B->info.nama << endl;
        cout << "Kategori    : " << B->info.kategori << endl;
        cout << "Harga Awal  : " << B->info.hargaAwal << endl;

        cout << "Status      : ";

        if (B->info.statusDitutup) {
            cout << "Ditutup" << endl;
        } else {
            cout << "Berlangsung" << endl;
        }

        cout << "Waktu Berakhir : "
             << ctime(&B->info.waktuBerakhir);

        B = B->next;
    }
}

void tampilPeserta(ListPeserta LP) {
    adrPeserta P = LP.first;

    cout << "\n=== DAFTAR PESERTA ===" << endl;

    if (P == nullptr) {
        cout << "Belum ada peserta." << endl;
        return;
    }

    while (P != nullptr) {
        cout << "\nID Peserta   : " << P->info.ID << endl;
        cout << "Nama Peserta : " << P->info.nama << endl;

        P = P->next;
    }
}


adrRelasi cariBidTertinggi(ListRelasi LR, adrBarang B) {
    adrRelasi P = LR.first;
    adrRelasi tertinggi = nullptr;

    while (P != nullptr) {
        if (P->barang == B) {
            if (tertinggi == nullptr ||
                P->info.nominal > tertinggi->info.nominal) {

                tertinggi = P;
            }
        }

        P = P->next;
    }

    return tertinggi;
}

void lakukanBid(MultiList &L, BST &T) {
    string ID;
    string kode;
    long long nominal;

    adrPeserta P;
    adrBarang B;
    adrRelasi tertinggi;
    adrRelasi R;

    Bid dataBid;

    cout << "\n=== MELAKUKAN BID ===" << endl;

    periksaWaktuLelang(L);

    cout << "Masukkan ID Peserta : ";
    cin >> ID;

    P = searchPeserta(L.peserta, ID);

    if (P == nullptr) {
        cout << "Peserta tidak ditemukan!" << endl;
        return;
    }

    cout << "Masukkan Kode Barang : ";
    cin >> kode;

    B = searchBarang(L.barang, kode);

    if (B == nullptr) {
        cout << "Barang tidak ditemukan!" << endl;
        return;
    }

    if (B->info.statusDitutup) {
        cout << "Lelang sudah ditutup!" << endl;
        return;
    }

    tertinggi = cariBidTertinggi(L.relasi, B);

    if (tertinggi == nullptr) {
        cout << "Harga awal barang : "
             << B->info.hargaAwal << endl;
    } else {
        cout << "Bid tertinggi saat ini : "
             << tertinggi->info.nominal << endl;
    }

    cout << "Masukkan nominal bid : ";
    cin >> nominal;

    if (tertinggi == nullptr) {
        if (nominal <= B->info.hargaAwal) {
            cout << "Bid harus lebih tinggi dari harga awal!" << endl;
            return;
        }
    } else {
        if (nominal <= tertinggi->info.nominal) {
            cout << "Bid harus lebih tinggi dari bid sebelumnya!" << endl;
            return;
        }
        if (nominal > P->info.saldoDeposit) {
            cout << "Saldo deposit tidak mencukupi!";
            return;
        }
    }

    dataBid.IDBid = "BID" + to_string(nomorBid);
    dataBid.nominal = nominal;
    dataBid.urutanWaktu = nomorBid;

    nomorBid = nomorBid + 1;

    R = createElemenRelasi(dataBid, P, B);

    addRelasi(L.relasi, T, R);

    cout << "Bid berhasil dilakukan!" << endl;
}

void periksaWaktuLelang(MultiList &L) {
    adrBarang B = L.barang.first;
    adrRelasi tertinggi;

    time_t waktuSekarang = time(nullptr);

    while (B != nullptr) {

        if (B->info.statusDitutup == false &&
            waktuSekarang >= B->info.waktuBerakhir) {

            B->info.statusDitutup = true;

            cout << "\n================================" << endl;
            cout << "LELANG TELAH DITUTUP!" << endl;
            cout << "Barang : " << B->info.nama << endl;

            tertinggi = cariBidTertinggi(L.relasi, B);

            if (tertinggi == nullptr) {
                cout << "Tidak ada peserta yang melakukan bid." << endl;
                cout << "Tidak ada pemenang." << endl;
            } else {
                cout << "Pemenang : "
                     << tertinggi->peserta->info.nama << endl;

                cout << "Harga Menang : "
                     << tertinggi->info.nominal << endl;
            }

            cout << "================================" << endl;
        }

        B = B->next;
    }
}

void tampilRiwayatBid(BST T, adrBarang B) {
    if (B == nullptr) {
        cout << "Barang tidak ditemukan!" << endl;
        return;
    }

    cout << "\n=== RIWAYAT BID ===" << endl;
    cout << "Nama Barang : " << B->info.nama << endl;

    displayDescending(T.root, B);
}

void tampilPemenang(MultiList L, adrBarang B) {
    adrRelasi tertinggi;

    if (B == nullptr) {
        cout << "Barang tidak ditemukan!" << endl;
        return;
    }

    periksaWaktuLelang(L);

    cout << "\n=== HASIL LELANG ===" << endl;
    cout << "Nama Barang : " << B->info.nama << endl;

    if (B->info.statusDitutup == false) {
        cout << "Lelang masih berlangsung!" << endl;
        return;
    }

    tertinggi = cariBidTertinggi(L.relasi, B);

    if (tertinggi == nullptr) {
        cout << "Tidak ada bid." << endl;
        cout << "Tidak ada pemenang." << endl;
    } else {
        cout << "Pemenang : "
             << tertinggi->peserta->info.nama << endl;

        cout << "ID Peserta : "
             << tertinggi->peserta->info.ID << endl;

        cout << "Harga Menang : "
             << tertinggi->info.nominal << endl;
    }
}
