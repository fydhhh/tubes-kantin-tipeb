#include "kantin.h"

void createListMhs(ListMhs &L) { L.first = NULL; }
void createListMenu(ListMenu &L) { L.first = NULL; }
void createListPesan(ListPesan &L) { L.first = NULL; }

adrMhs createElmMhs(Mahasiswa x) {
    adrMhs p = new ElmMhs;
    p->info = x;
    p->next = NULL;
    return p;
}

adrMenu createElmMenu(Menu x) {
    adrMenu c = new ElmMenu;
    c->info = x;
    c->next = NULL;
    return c;
}

adrPesan createElmPesan(Pesanan x, adrMhs p, adrMenu c) {
    adrPesan r = new ElmPesan;
    r->info = x;
    r->mhs = p;
    r->menu = c;
    r->next = NULL;
    return r;
}

adrMhs findMhs(ListMhs L, string nim) {
    adrMhs p = L.first;
    while (p != NULL) {
        if (p->info.nim == nim) return p;
        p = p->next;
    }
    return NULL;
}

adrMenu findMenu(ListMenu L, string idMenu) {
    adrMenu c = L.first;
    while (c != NULL) {
        if (c->info.idMenu == idMenu) return c;
        c = c->next;
    }
    return NULL;
}

adrPesan findRelasi(ListPesan L, adrMhs p, adrMenu c) {
    adrPesan r = L.first;
    while (r != NULL) {
        if (r->mhs == p && r->menu == c) return r;
        r = r->next;
    }
    return NULL;
}

bool insertMhs(ListMhs &L, adrMhs p) {
    if (findMhs(L, p->info.nim) != NULL) return false;
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrMhs q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return true;
}

bool insertMenu(ListMenu &L, adrMenu c) {
    if (findMenu(L, c->info.idMenu) != NULL) return false;
    if (L.first == NULL) {
        L.first = c;
    } else {
        adrMenu q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
    return true;
}

bool insertRelasi(ListPesan &L, adrPesan r) {
    if (r->mhs == NULL || r->menu == NULL) return false;
    if (findRelasi(L, r->mhs, r->menu) != NULL) return false;
    if (L.first == NULL) {
        L.first = r;
    } else {
        adrPesan q = L.first;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
    return true;
}

bool deleteRelasi(ListPesan &L, adrMhs p, adrMenu c) {
    adrPesan r = L.first;
    adrPesan prev = NULL;
    while (r != NULL && !(r->mhs == p && r->menu == c)) {
        prev = r;
        r = r->next;
    }
    if (r == NULL) return false;
    if (prev == NULL) L.first = r->next;
    else prev->next = r->next;
    delete r;
    return true;
}

void deleteRelasiMhs(ListPesan &L, adrMhs p) {
    adrPesan r = L.first;
    adrPesan prev = NULL;
    while (r != NULL) {
        adrPesan nxt = r->next;
        if (r->mhs == p) {
            if (prev == NULL) L.first = nxt;
            else prev->next = nxt;
            delete r;
        } else {
            prev = r;
        }
        r = nxt;
    }
}

void deleteRelasiMenu(ListPesan &L, adrMenu c) {
    adrPesan r = L.first;
    adrPesan prev = NULL;
    while (r != NULL) {
        adrPesan nxt = r->next;
        if (r->menu == c) {
            if (prev == NULL) L.first = nxt;
            else prev->next = nxt;
            delete r;
        } else {
            prev = r;
        }
        r = nxt;
    }
}

bool deleteMhs(ListMhs &LM, ListPesan &LR, string nim) {
    adrMhs p = LM.first;
    adrMhs prev = NULL;
    while (p != NULL && p->info.nim != nim) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;
    deleteRelasiMhs(LR, p);
    if (prev == NULL) LM.first = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

bool deleteMenu(ListMenu &LC, ListPesan &LR, string idMenu) {
    adrMenu c = LC.first;
    adrMenu prev = NULL;
    while (c != NULL && c->info.idMenu != idMenu) {
        prev = c;
        c = c->next;
    }
    if (c == NULL) return false;
    deleteRelasiMenu(LR, c);
    if (prev == NULL) LC.first = c->next;
    else prev->next = c->next;
    delete c;
    return true;
}

int countMenuMhs(ListPesan L, adrMhs p) {
    int n = 0;
    for (adrPesan r = L.first; r != NULL; r = r->next) {
        if (r->mhs == p) n++;
    }
    return n;
}

int countMhsMenu(ListPesan L, adrMenu c) {
    int n = 0;
    for (adrPesan r = L.first; r != NULL; r = r->next) {
        if (r->menu == c) n++;
    }
    return n;
}

int countMenuTanpaMhs(ListMenu LC, ListPesan LR) {
    int n = 0;
    for (adrMenu c = LC.first; c != NULL; c = c->next) {
        if (countMhsMenu(LR, c) == 0) n++;
    }
    return n;
}

int countMhsTanpaMenu(ListMhs LM, ListPesan LR) {
    int n = 0;
    for (adrMhs p = LM.first; p != NULL; p = p->next) {
        if (countMenuMhs(LR, p) == 0) n++;
    }
    return n;
}

int editMenuRelasi(ListPesan &L, adrMhs p, adrMenu cLama, adrMenu cBaru) {
    adrPesan r = findRelasi(L, p, cLama);
    if (r == NULL) return 1;
    if (findRelasi(L, p, cBaru) != NULL) return 2;
    r->menu = cBaru;
    return 0;
}

int editMhsRelasi(ListPesan &L, adrMenu c, adrMhs pLama, adrMhs pBaru) {
    adrPesan r = findRelasi(L, pLama, c);
    if (r == NULL) return 1;
    if (findRelasi(L, pBaru, c) != NULL) return 2;
    r->mhs = pBaru;
    return 0;
}

void showAllMhs(ListMhs L) {
    if (L.first == NULL) { cout << "(Belum ada data mahasiswa)\n"; return; }
    cout << "Daftar Mahasiswa:\n";
    for (adrMhs p = L.first; p != NULL; p = p->next) {
        cout << "- [" << p->info.nim << "] " << p->info.nama << " | "
             << p->info.jurusan << " | angkatan " << p->info.angkatan << "\n";
    }
}

void showAllMenu(ListMenu L) {
    if (L.first == NULL) { cout << "(Belum ada data menu)\n"; return; }
    cout << "Daftar Menu:\n";
    for (adrMenu c = L.first; c != NULL; c = c->next) {
        cout << "- [" << c->info.idMenu << "] " << c->info.namaMenu << " | "
             << c->info.stand << " | Rp" << c->info.harga
             << " | stok " << c->info.stok << "\n";
    }
}

void showMenuDariMhs(ListPesan LR, adrMhs p) {
    if (countMenuMhs(LR, p) == 0) {
        cout << p->info.nama << " belum memesan menu apa pun.\n";
        return;
    }
    cout << "Menu yang dipesan " << p->info.nama << ":\n";
    for (adrPesan r = LR.first; r != NULL; r = r->next) {
        if (r->mhs == p) {
            cout << "- [" << r->menu->info.idMenu << "] " << r->menu->info.namaMenu << " | "
                 << r->menu->info.stand << " | Rp" << r->menu->info.harga << "\n";
        }
    }
}

void showMhsDariMenu(ListPesan LR, adrMenu c) {
    if (countMhsMenu(LR, c) == 0) {
        cout << c->info.namaMenu << " belum dipesan oleh mahasiswa mana pun.\n";
        return;
    }
    cout << "Mahasiswa yang memesan " << c->info.namaMenu << ":\n";
    for (adrPesan r = LR.first; r != NULL; r = r->next) {
        if (r->menu == c) {
            cout << "- [" << r->mhs->info.nim << "] " << r->mhs->info.nama << " | "
                 << r->mhs->info.jurusan << " | angkatan " << r->mhs->info.angkatan << "\n";
        }
    }
}

void showSetiapMhs(ListMhs LM, ListPesan LR) {
    if (LM.first == NULL) { cout << "(Belum ada data mahasiswa)\n"; return; }
    for (adrMhs p = LM.first; p != NULL; p = p->next) {
        cout << "[" << p->info.nim << "] " << p->info.nama << "\n";
        if (countMenuMhs(LR, p) == 0) {
            cout << "   (belum memesan menu)\n";
        }
        for (adrPesan r = LR.first; r != NULL; r = r->next) {
            if (r->mhs == p) {
                cout << "   -> " << r->menu->info.namaMenu << " | jumlah " << r->info.jumlah
                     << " | catatan: " << r->info.catatan
                     << " | status: " << r->info.status << "\n";
            }
        }
    }
}

void showSetiapMenu(ListMenu LC, ListPesan LR) {
    if (LC.first == NULL) { cout << "(Belum ada data menu)\n"; return; }
    for (adrMenu c = LC.first; c != NULL; c = c->next) {
        cout << "[" << c->info.idMenu << "] " << c->info.namaMenu << "\n";
        if (countMhsMenu(LR, c) == 0) {
            cout << "   (belum dipesan)\n";
        }
        for (adrPesan r = LR.first; r != NULL; r = r->next) {
            if (r->menu == c) {
                cout << "   -> " << r->mhs->info.nama << " | jumlah " << r->info.jumlah
                     << " | catatan: " << r->info.catatan
                     << " | status: " << r->info.status << "\n";
            }
        }
    }
}

void isiDataUji(ListMhs &LM, ListMenu &LC, ListPesan &LR) {
    insertMhs(LM, createElmMhs({"103062500001", "Steve Rogers", "Teknologi Informasi", 2025}));
    insertMhs(LM, createElmMhs({"103062500002", "Peter Parker", "Teknologi Informasi", 2025}));
    insertMhs(LM, createElmMhs({"103062400003", "Tony Stark", "Teknologi Informasi", 2024}));
    insertMhs(LM, createElmMhs({"103062500004", "Thor", "Teknologi Informasi", 2025}));

    insertMenu(LC, createElmMenu({"M01", "Nasi Goreng", "Warung Loki", 15000, 20}));
    insertMenu(LC, createElmMenu({"M02", "Ayam Geprek", "Geprek Dooms", 18000, 15}));
    insertMenu(LC, createElmMenu({"M03", "Es Teh Manis", "Kedai Minum Luis", 5000, 50}));
    insertMenu(LC, createElmMenu({"M04", "Kopi Susu", "Kedai Minum Luis", 12000, 25}));
    insertMenu(LC, createElmMenu({"M05", "Mie Ayam", "Warung Loki", 14000, 18}));
    insertMenu(LC, createElmMenu({"M06", "Roti Bakar", "Roti Slamet", 8000, 30}));

    adrMhs a = findMhs(LM, "103062500001");
    adrMhs s = findMhs(LM, "103062500002");
    adrMhs d = findMhs(LM, "103062400003");
    insertRelasi(LR, createElmPesan({2, "tanpa sambal", "diproses"}, a, findMenu(LC, "M01")));
    insertRelasi(LR, createElmPesan({1, "kurangi gula", "selesai"}, a, findMenu(LC, "M03")));
    insertRelasi(LR, createElmPesan({1, "es sedikit", "selesai"}, s, findMenu(LC, "M03")));
    insertRelasi(LR, createElmPesan({1, "pedas level 2", "diproses"}, s, findMenu(LC, "M02")));
    insertRelasi(LR, createElmPesan({1, "-", "selesai"}, d, findMenu(LC, "M02")));
    insertRelasi(LR, createElmPesan({3, "bungkus", "diproses"}, d, findMenu(LC, "M04")));
}

void freeAll(ListMhs &LM, ListMenu &LC, ListPesan &LR) {
    while (LR.first != NULL) {
        adrPesan r = LR.first;
        LR.first = r->next;
        delete r;
    }
    while (LM.first != NULL) {
        adrMhs p = LM.first;
        LM.first = p->next;
        delete p;
    }
    while (LC.first != NULL) {
        adrMenu c = LC.first;
        LC.first = c->next;
        delete c;
    }
}
