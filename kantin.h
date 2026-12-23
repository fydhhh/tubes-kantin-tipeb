#ifndef KANTIN_H_INCLUDED
#define KANTIN_H_INCLUDED

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

struct Mahasiswa {
    string nim;
    string nama;
    string jurusan;
    int angkatan;
};

struct Menu {
    string idMenu;
    string namaMenu;
    string stand;
    int harga;
    int stok;
};

struct Pesanan {
    int jumlah;
    string catatan;
    string status;
};

struct ElmMhs;
typedef ElmMhs* adrMhs;
struct ElmMhs {
    Mahasiswa info;
    adrMhs next;
};
struct ListMhs {
    adrMhs first;
};

struct ElmMenu;
typedef ElmMenu* adrMenu;
struct ElmMenu {
    Menu info;
    adrMenu next;
};
struct ListMenu {
    adrMenu first;
};

struct ElmPesan;
typedef ElmPesan* adrPesan;
struct ElmPesan {
    Pesanan info;
    adrMhs mhs;
    adrMenu menu;
    adrPesan next;
};
struct ListPesan {
    adrPesan first;
};

void createListMhs(ListMhs &L);
void createListMenu(ListMenu &L);
void createListPesan(ListPesan &L);
adrMhs createElmMhs(Mahasiswa x);
adrMenu createElmMenu(Menu x);
adrPesan createElmPesan(Pesanan x, adrMhs p, adrMenu c);
adrMhs findMhs(ListMhs L, string nim);
adrMenu findMenu(ListMenu L, string idMenu);
adrPesan findRelasi(ListPesan L, adrMhs p, adrMenu c);
bool insertMhs(ListMhs &L, adrMhs p);
bool insertMenu(ListMenu &L, adrMenu c);
bool insertRelasi(ListPesan &L, adrPesan r);
bool deleteRelasi(ListPesan &L, adrMhs p, adrMenu c);
void deleteRelasiMhs(ListPesan &L, adrMhs p);
void deleteRelasiMenu(ListPesan &L, adrMenu c);
bool deleteMhs(ListMhs &LM, ListPesan &LR, string nim);
bool deleteMenu(ListMenu &LC, ListPesan &LR, string idMenu);
int countMenuMhs(ListPesan L, adrMhs p);
int countMhsMenu(ListPesan L, adrMenu c);
int countMenuTanpaMhs(ListMenu LC, ListPesan LR);
int countMhsTanpaMenu(ListMhs LM, ListPesan LR);
int editMenuRelasi(ListPesan &L, adrMhs p, adrMenu cLama, adrMenu cBaru);
int editMhsRelasi(ListPesan &L, adrMenu c, adrMhs pLama, adrMhs pBaru);
void showAllMhs(ListMhs L);
void showAllMenu(ListMenu L);
void showMenuDariMhs(ListPesan LR, adrMhs p);
void showMhsDariMenu(ListPesan LR, adrMenu c);
void showSetiapMhs(ListMhs LM, ListPesan LR);
void showSetiapMenu(ListMenu LC, ListPesan LR);
void isiDataUji(ListMhs &LM, ListMenu &LC, ListPesan &LR);
void freeAll(ListMhs &LM, ListMenu &LC, ListPesan &LR);

#endif
