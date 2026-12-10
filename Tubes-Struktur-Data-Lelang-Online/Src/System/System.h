#ifndef SYSTEM_H_INCLUDED
#define SYSTEM_H_INCLUDED

#include "MLL.h"
#include "BST.h"

<<<<<<< HEAD
<<<<<<< Updated upstream
=======
>>>>>>> a94d2fd007442152f96dfb9de52cb9672495a5a2

void buatSistem(MultiList &L, BST &T);
void tambahPeserta(MultiList &L);
void tambahBarang(MultiList &L);
void tampilBarang(ListBarang LB);
void tampilPeserta(ListPeserta LP);
void lakukanBid(MultiList &L, BST &T);
adrRelasi cariBidTertinggi(ListRelasi LR, adrBarang B);
void periksaWaktuLelang(MultiList &L);
<<<<<<< HEAD
=======
// Inisialisasi sistem
void buatSistem(MultiList &L, BST &T);

// kelola peserta
void tambahPeserta(MultiList &L);

// kelola barang
void tambahBarang(MultiList &L);

// Menampilkan data
void tampilBarang(ListBarang LB);
void tampilPeserta(ListPeserta LP);

// Proses lelang
void lakukanBid(MultiList &L, BST &T);

// Mencari bid tertinggi
adrRelasi cariBidTertinggi(ListRelasi LR, adrBarang B);

// Mengelola waktu lelang
void periksaWaktuLelang(MultiList &L);

// Menampilkan hasil
>>>>>>> Stashed changes
=======
>>>>>>> a94d2fd007442152f96dfb9de52cb9672495a5a2
void tampilRiwayatBid(BST T, adrBarang B);
void tampilPemenang(MultiList L, adrBarang B);

#endif
