#include "kantin.h"

int bacaAngka(string pesan) {
    int x;
    cout << pesan;
    cin >> x;
    return x;
}

string bacaTeks(string pesan) {
    string s;
    cout << pesan;
    getline(cin >> ws, s);
    return s;
}

void tambahMhs(ListMhs &LM) {
    Mahasiswa x;
    x.nim = bacaTeks("NIM        : ");
    x.nama = bacaTeks("Nama       : ");
    x.jurusan = bacaTeks("Jurusan    : ");
    x.angkatan = bacaAngka("Angkatan   : ");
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
    x.harga = bacaAngka("Harga      : ");
    x.stok = bacaAngka("Stok       : ");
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
    x.jumlah = bacaAngka("Jumlah porsi  : ");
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
