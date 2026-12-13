// ============================================================
// Sistem Pengelolaan Pemesanan Kantin Kampus - Multi Linked List Tipe B
// Tugas Besar Struktur Data - Progress 2 / Tahap 2
// Parent   : Mahasiswa (single linked list)
// Child    : Menu      (single linked list)
// Relasi   : Pesanan   (single linked list, menghubungkan Mahasiswa dan Menu, M ke N)
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// ---------- TIPE DATA INFO ----------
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

// ---------- ELEMEN DAN LIST ----------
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
    adrMhs mhs;        // menunjuk ke elemen parent
    adrMenu menu;      // menunjuk ke elemen child
    adrPesan next;     // elemen relasi berikutnya
};
struct ListPesan {
    adrPesan first;
};

// ---------- INISIALISASI ----------
void createListMhs(ListMhs &L) { L.first = NULL; }
void createListMenu(ListMenu &L) { L.first = NULL; }
void createListPesan(ListPesan &L) { L.first = NULL; }

// ---------- CREATE ELEMEN ----------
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

// ---------- FIND ----------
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

// cek apakah mahasiswa p dan menu c sudah punya relasi
adrPesan findRelasi(ListPesan L, adrMhs p, adrMenu c) {
    adrPesan r = L.first;
    while (r != NULL) {
        if (r->mhs == p && r->menu == c) return r;
        r = r->next;
    }
    return NULL;
}

// ---------- INSERT (insert last) ----------
// false jika NIM sudah dipakai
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

// false jika ID menu sudah dipakai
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

// false jika parent/child kosong atau relasi yang sama sudah ada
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

// ---------- DELETE ----------
// hapus satu relasi antara p dan c; false jika relasi tidak ada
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

// hapus semua relasi milik mahasiswa p (dipanggil sebelum p dihapus)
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

// hapus semua relasi milik menu c (dipanggil sebelum c dihapus)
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

// hapus mahasiswa berdasarkan NIM beserta semua relasinya; false jika tidak ditemukan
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

// hapus menu berdasarkan ID beserta semua relasinya; false jika tidak ditemukan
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

// ---------- COUNT ----------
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

// ---------- EDIT RELASI ----------
// ganti menu pada relasi (p, cLama) menjadi (p, cBaru)
// 0 = berhasil, 1 = relasi lama tidak ada, 2 = relasi baru sudah ada
int editMenuRelasi(ListPesan &L, adrMhs p, adrMenu cLama, adrMenu cBaru) {
    adrPesan r = findRelasi(L, p, cLama);
    if (r == NULL) return 1;
    if (findRelasi(L, p, cBaru) != NULL) return 2;
    r->menu = cBaru;
    return 0;
}

// ganti mahasiswa pada relasi (pLama, c) menjadi (pBaru, c)
// 0 = berhasil, 1 = relasi lama tidak ada, 2 = relasi baru sudah ada
int editMhsRelasi(ListPesan &L, adrMenu c, adrMhs pLama, adrMhs pBaru) {
    adrPesan r = findRelasi(L, pLama, c);
    if (r == NULL) return 1;
    if (findRelasi(L, pBaru, c) != NULL) return 2;
    r->mhs = pBaru;
    return 0;
}

// ---------- SHOW ----------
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

// semua menu yang dipesan mahasiswa p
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

// semua mahasiswa yang memesan menu c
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

// setiap mahasiswa beserta menu yang dipesan dan info relasinya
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

// setiap menu beserta mahasiswa yang memesan dan info relasinya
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

// ---------- DATA UJI ----------
void isiDataUji(ListMhs &LM, ListMenu &LC, ListPesan &LR) {
    insertMhs(LM, createElmMhs({"103062500001", "Andi Pratama", "Teknologi Informasi", 2025}));
    insertMhs(LM, createElmMhs({"103062500002", "Siti Rahma", "Rekayasa Perangkat Lunak", 2025}));
    insertMhs(LM, createElmMhs({"103062400003", "Dewi Lestari", "Sains Data", 2024}));
    insertMhs(LM, createElmMhs({"103062500004", "Budi Hartono", "Teknologi Informasi", 2025}));

    insertMenu(LC, createElmMenu({"M01", "Nasi Goreng", "Warung Bu Sari", 15000, 20}));
    insertMenu(LC, createElmMenu({"M02", "Ayam Geprek", "Geprek Mantap", 18000, 15}));
    insertMenu(LC, createElmMenu({"M03", "Es Teh Manis", "Kedai Minuman", 5000, 50}));
    insertMenu(LC, createElmMenu({"M04", "Kopi Susu", "Kedai Minuman", 12000, 25}));
    insertMenu(LC, createElmMenu({"M05", "Mie Ayam", "Warung Bu Sari", 14000, 18}));
    insertMenu(LC, createElmMenu({"M06", "Roti Bakar", "Roti Corner", 8000, 30}));

    // mahasiswa Budi dan menu Roti Bakar sengaja belum punya relasi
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

// ---------- DEALOKASI (dipanggil saat program keluar) ----------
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

// ---------- INPUT PENGGUNA ----------
bool angkaValid(string s) {
    if (s.empty() || s.size() > 9) return false;
    size_t i = 0;
    if (s[0] == '-') i = 1;
    if (i == s.size()) return false;
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

int bacaAngka(string pesan) {
    string s;
    while (true) {
        cout << pesan;
        if (!getline(cin >> ws, s)) { cout << "\n"; exit(0); }
        if (angkaValid(s)) return atoi(s.c_str());
        cout << "Input harus berupa angka. ";
    }
}

int bacaAngkaMin(string pesan, int minimum) {
    int x = bacaAngka(pesan);
    while (x < minimum) {
        cout << "Nilai minimal " << minimum << ". ";
        x = bacaAngka(pesan);
    }
    return x;
}

string bacaTeks(string pesan) {
    string s;
    cout << pesan;
    getline(cin >> ws, s);
    return s;
}

// ---------- MENU KONSOL ----------
void tambahMhs(ListMhs &LM) {
    Mahasiswa x;
    x.nim = bacaTeks("NIM        : ");
    x.nama = bacaTeks("Nama       : ");
    x.jurusan = bacaTeks("Jurusan    : ");
    x.angkatan = bacaAngkaMin("Angkatan   : ", 1);
    adrMhs baru = createElmMhs(x);
    if (insertMhs(LM, baru)) {
        cout << "Mahasiswa berhasil ditambahkan.\n";
    } else {
        delete baru;
        cout << "Gagal: NIM " << x.nim << " sudah terdaftar.\n";
    }
}

void tambahMenu(ListMenu &LC) {
    Menu x;
    x.idMenu = bacaTeks("ID Menu    : ");
    x.namaMenu = bacaTeks("Nama Menu  : ");
    x.stand = bacaTeks("Stand      : ");
    x.harga = bacaAngkaMin("Harga      : ", 0);
    x.stok = bacaAngkaMin("Stok       : ", 0);
    adrMenu baru = createElmMenu(x);
    if (insertMenu(LC, baru)) {
        cout << "Menu berhasil ditambahkan.\n";
    } else {
        delete baru;
        cout << "Gagal: ID menu " << x.idMenu << " sudah dipakai.\n";
    }
}

void tambahPesanan(ListMhs LM, ListMenu LC, ListPesan &LR) {
    string nim = bacaTeks("NIM mahasiswa : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    string id = bacaTeks("ID menu       : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    if (findRelasi(LR, p, c) != NULL) {
        cout << "Gagal: " << p->info.nama << " sudah memesan " << c->info.namaMenu << ".\n";
        return;
    }
    Pesanan x;
    x.jumlah = bacaAngkaMin("Jumlah porsi  : ", 1);
    x.catatan = bacaTeks("Catatan       : ");
    x.status = bacaTeks("Status        : ");
    insertRelasi(LR, createElmPesan(x, p, c));
    cout << "Pesanan " << p->info.nama << " - " << c->info.namaMenu << " berhasil dicatat.\n";
}

void hapusMhs(ListMhs &LM, ListPesan &LR) {
    string nim = bacaTeks("NIM yang dihapus : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    string nama = p->info.nama;
    int jml = countMenuMhs(LR, p);
    deleteMhs(LM, LR, nim);
    cout << "Mahasiswa " << nama << " dihapus beserta " << jml << " relasi pesanannya.\n";
}

void hapusMenu(ListMenu &LC, ListPesan &LR) {
    string id = bacaTeks("ID menu yang dihapus : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    string nama = c->info.namaMenu;
    int jml = countMhsMenu(LR, c);
    deleteMenu(LC, LR, id);
    cout << "Menu " << nama << " dihapus beserta " << jml << " relasi pesanannya.\n";
}

void hapusPesanan(ListMhs LM, ListMenu LC, ListPesan &LR) {
    string nim = bacaTeks("NIM mahasiswa : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    string id = bacaTeks("ID menu       : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    if (deleteRelasi(LR, p, c)) {
        cout << "Pesanan " << p->info.nama << " - " << c->info.namaMenu << " dihapus.\n";
    } else {
        cout << p->info.nama << " belum memesan " << c->info.namaMenu << ".\n";
    }
}

void cariMhs(ListMhs LM) {
    string nim = bacaTeks("NIM yang dicari : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    cout << "Ditemukan: [" << p->info.nim << "] " << p->info.nama << " | "
         << p->info.jurusan << " | angkatan " << p->info.angkatan << "\n";
}

void cariMenu(ListMenu LC) {
    string id = bacaTeks("ID menu yang dicari : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    cout << "Ditemukan: [" << c->info.idMenu << "] " << c->info.namaMenu << " | "
         << c->info.stand << " | Rp" << c->info.harga << " | stok " << c->info.stok << "\n";
}

void cekRelasi(ListMhs LM, ListMenu LC, ListPesan LR) {
    string nim = bacaTeks("NIM mahasiswa : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    string id = bacaTeks("ID menu       : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    adrPesan r = findRelasi(LR, p, c);
    if (r == NULL) {
        cout << p->info.nama << " belum memesan " << c->info.namaMenu << ".\n";
    } else {
        cout << p->info.nama << " memesan " << c->info.namaMenu << " | jumlah "
             << r->info.jumlah << " | catatan: " << r->info.catatan
             << " | status: " << r->info.status << "\n";
    }
}

void tampilMenuDariMhs(ListMhs LM, ListPesan LR) {
    string nim = bacaTeks("NIM mahasiswa : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    showMenuDariMhs(LR, p);
}

void tampilMhsDariMenu(ListMenu LC, ListPesan LR) {
    string id = bacaTeks("ID menu : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    showMhsDariMenu(LR, c);
}

void hitungMenuMhs(ListMhs LM, ListPesan LR) {
    string nim = bacaTeks("NIM mahasiswa : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    cout << p->info.nama << " memesan " << countMenuMhs(LR, p) << " menu.\n";
}

void hitungMhsMenu(ListMenu LC, ListPesan LR) {
    string id = bacaTeks("ID menu : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    cout << c->info.namaMenu << " dipesan oleh " << countMhsMenu(LR, c) << " mahasiswa.\n";
}

void gantiMenuMhs(ListMhs LM, ListMenu LC, ListPesan &LR) {
    string nim = bacaTeks("NIM mahasiswa : ");
    adrMhs p = findMhs(LM, nim);
    if (p == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; return; }
    string idLama = bacaTeks("ID menu lama  : ");
    adrMenu cLama = findMenu(LC, idLama);
    if (cLama == NULL) { cout << "Menu lama tidak ditemukan.\n"; return; }
    string idBaru = bacaTeks("ID menu baru  : ");
    adrMenu cBaru = findMenu(LC, idBaru);
    if (cBaru == NULL) { cout << "Menu baru tidak ditemukan.\n"; return; }
    int hasil = editMenuRelasi(LR, p, cLama, cBaru);
    if (hasil == 0) {
        cout << "Berhasil: pesanan " << p->info.nama << " diganti dari "
             << cLama->info.namaMenu << " menjadi " << cBaru->info.namaMenu << ".\n";
    } else if (hasil == 1) {
        cout << "Gagal: " << p->info.nama << " belum memesan " << cLama->info.namaMenu << ".\n";
    } else {
        cout << "Gagal: " << p->info.nama << " sudah memesan " << cBaru->info.namaMenu << ".\n";
    }
}

void gantiMhsMenu(ListMhs LM, ListMenu LC, ListPesan &LR) {
    string id = bacaTeks("ID menu         : ");
    adrMenu c = findMenu(LC, id);
    if (c == NULL) { cout << "Menu tidak ditemukan.\n"; return; }
    string nimLama = bacaTeks("NIM mahasiswa lama : ");
    adrMhs pLama = findMhs(LM, nimLama);
    if (pLama == NULL) { cout << "Mahasiswa lama tidak ditemukan.\n"; return; }
    string nimBaru = bacaTeks("NIM mahasiswa baru : ");
    adrMhs pBaru = findMhs(LM, nimBaru);
    if (pBaru == NULL) { cout << "Mahasiswa baru tidak ditemukan.\n"; return; }
    int hasil = editMhsRelasi(LR, c, pLama, pBaru);
    if (hasil == 0) {
        cout << "Berhasil: pesanan " << c->info.namaMenu << " dipindah dari "
             << pLama->info.nama << " ke " << pBaru->info.nama << ".\n";
    } else if (hasil == 1) {
        cout << "Gagal: " << pLama->info.nama << " belum memesan " << c->info.namaMenu << ".\n";
    } else {
        cout << "Gagal: " << pBaru->info.nama << " sudah memesan " << c->info.namaMenu << ".\n";
    }
}

// ---------- MAIN ----------
int main() {
    ListMhs LM;
    ListMenu LC;
    ListPesan LR;
    createListMhs(LM);
    createListMenu(LC);
    createListPesan(LR);

    int pilih;
    do {
        cout << "\n=== KANTIN KAMPUS TIPE B ===\n"
             << " 1. Tambah Mahasiswa\n"
             << " 2. Tambah Menu\n"
             << " 3. Tambah Pesanan (relasi)\n"
             << " 4. Cari Mahasiswa\n"
             << " 5. Cari Menu\n"
             << " 6. Cek Relasi Mahasiswa - Menu\n"
             << " 7. Tampilkan Semua Mahasiswa\n"
             << " 8. Tampilkan Semua Menu\n"
             << " 9. Muat Data Uji\n"
             << "10. Hapus Mahasiswa\n"
             << "11. Hapus Menu\n"
             << "12. Hapus Pesanan (relasi)\n"
             << "13. Tampilkan Menu dari Mahasiswa\n"
             << "14. Tampilkan Mahasiswa dari Menu\n"
             << "15. Tampilkan Setiap Mahasiswa beserta Menu\n"
             << "16. Tampilkan Setiap Menu beserta Mahasiswa\n"
             << "17. Hitung Menu dari Mahasiswa\n"
             << "18. Hitung Mahasiswa dari Menu\n"
             << "19. Hitung Menu tanpa Mahasiswa\n"
             << "20. Hitung Mahasiswa tanpa Menu\n"
             << "21. Ganti Menu dari Mahasiswa\n"
             << "22. Ganti Mahasiswa dari Menu\n"
             << " 0. Keluar\n";
        pilih = bacaAngka("Pilihan: ");
        switch (pilih) {
            case 1: tambahMhs(LM); break;
            case 2: tambahMenu(LC); break;
            case 3: tambahPesanan(LM, LC, LR); break;
            case 4: cariMhs(LM); break;
            case 5: cariMenu(LC); break;
            case 6: cekRelasi(LM, LC, LR); break;
            case 7: showAllMhs(LM); break;
            case 8: showAllMenu(LC); break;
            case 9:
                if (LM.first != NULL || LC.first != NULL || LR.first != NULL) {
                    cout << "Data uji hanya dapat dimuat saat semua list masih kosong.\n";
                } else {
                    isiDataUji(LM, LC, LR);
                    cout << "Data uji dimuat.\n";
                }
                break;
            case 10: hapusMhs(LM, LR); break;
            case 11: hapusMenu(LC, LR); break;
            case 12: hapusPesanan(LM, LC, LR); break;
            case 13: tampilMenuDariMhs(LM, LR); break;
            case 14: tampilMhsDariMenu(LC, LR); break;
            case 15: showSetiapMhs(LM, LR); break;
            case 16: showSetiapMenu(LC, LR); break;
            case 17: hitungMenuMhs(LM, LR); break;
            case 18: hitungMhsMenu(LC, LR); break;
            case 19: cout << "Menu tanpa mahasiswa: " << countMenuTanpaMhs(LC, LR) << "\n"; break;
            case 20: cout << "Mahasiswa tanpa menu: " << countMhsTanpaMenu(LM, LR) << "\n"; break;
            case 21: gantiMenuMhs(LM, LC, LR); break;
            case 22: gantiMhsMenu(LM, LC, LR); break;
            case 0: cout << "Program selesai.\n"; break;
            default: cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0);
    freeAll(LM, LC, LR);
    return 0;
}
