#ifndef SYSTEM_H_INCLUDED
#define SYSTEM_H_INCLUDED

#include "MLL.h"
#include "BST.h"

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
void tampilRiwayatBid(BST T, adrBarang B);
void tampilPemenang(MultiList L, adrBarang B);

#endif
