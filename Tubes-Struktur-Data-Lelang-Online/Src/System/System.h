#ifndef SYSTEM_H_INCLUDED
#define SYSTEM_H_INCLUDED

#include "MLL.h"
#include "BST.h"

void buatSistem(MultiList &L, BST &T);
void tambahPeserta(MultiList &L);
void tambahBarang(MultiList &L);
void tampilBarang(ListBarang LB);
void tampilPeserta(ListPeserta LP);
void lakukanBid(MultiList &L, BST &T);
adrRelasi cariBidTertinggi(ListRelasi LR, adrBarang B);
void periksaWaktuLelang(MultiList &L);
void buatSistem(MultiList &L, BST &T);
void tambahPeserta(MultiList &L);
void tambahBarang(MultiList &L);
void tampilBarang(ListBarang LB);
void tampilPeserta(ListPeserta LP);
void lakukanBid(MultiList &L, BST &T);
adrRelasi cariBidTertinggi(ListRelasi LR, adrBarang B);
void periksaWaktuLelang(MultiList &L);s
void tampilRiwayatBid(BST T, adrBarang B);
void tampilPemenang(MultiList L, adrBarang B);

#endif
