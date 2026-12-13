# Sistem Pengelolaan Pemesanan Kantin Kampus

Tugas Besar Struktur Data - Multi Linked List **Tipe B** (Telkom University).

Program konsol C++ yang mengelola pemesanan kantin dengan tiga list:
- **List Parent**: Mahasiswa (NIM, nama, jurusan, angkatan)
- **List Child**: Menu (ID, nama, stand, harga, stok)
- **List Relasi**: Pesanan (menghubungkan mahasiswa dengan menu, berisi jumlah, catatan, status)

## Fitur (20 fitur Tipe B)
Insert mahasiswa/menu/relasi, delete mahasiswa/menu/relasi, find mahasiswa/menu/relasi,
show semua data, show menu dari mahasiswa, show mahasiswa dari menu, show setiap parent
beserta child, show setiap child beserta parent, count (menu per mahasiswa, mahasiswa per menu,
menu tanpa mahasiswa, mahasiswa tanpa menu), dan edit relasi.

## Cara menjalankan
```
g++ -std=c++11 -o kantin kantin.cpp
./kantin
```
Pilih menu nomor 9 untuk memuat data uji.

## Anggota
- Ryan Rogate Sinaga - 103062500211
- Muhammad Rafif Fayyadh Tanjung - 103062500179

Kelas S1IT-KJ-25-004
