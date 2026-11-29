#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

using namespace std;

struct infoBarang {
    string nama;
    string id;
};

struct infoPelanggan {
    string nama;
    string id;
    string alamat;

};

struct infoBid {
    int Bid;
    string id;

};

typedef struct elemenMahasiswa *adrMahasiswa;
typedef struct elemenMataKuliah *adrMataKuliah;
typedef struct elemenMataKuliah *adrMataKuliah;

struct elemenMataKuliah {
    MataKuliah info;
    adrMataKuliah next;
    adrMataKuliah prev;
};

struct elemenMahasiswa {
    Mahasiswa info;
    adrMahasiswa next;
    adrMahasiswa prev;
    adrMataKuliah firstMK;
};

struct ListMahasiswa {
    adrMahasiswa first;
    adrMahasiswa last;
};


#endif // MLL_H_INCLUDED
