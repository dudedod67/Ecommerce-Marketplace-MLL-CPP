#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

struct infotypeSeller {
    string idSeller;
    string namaToko;
    string kota;
};

struct infotypeProduk {
    string idProduk;
    string namaProduk;
    int harga;
    int stok;
};

typedef struct elmSeller *adrSeller;
typedef struct elmProduk *adrProduk;

struct elmProduk {
    infotypeProduk info;
    adrProduk next;
};

struct elmSeller {
    infotypeSeller info;
    adrSeller next;
    adrProduk firstProduk;
};

struct ListSeller {
    adrSeller first;
};

// I.S. ListSeller L belum tentu terisi.
// F.S. L menjadi list kosong dengan L.first = nullptr.
void createListSeller(ListSeller &L);

// I.S. Data seller x sudah terdefinisi.
// F.S. Menghasilkan node seller baru dengan next dan firstProduk = nullptr.
adrSeller alokasiSeller(infotypeSeller x);

// I.S. Data produk x sudah terdefinisi.
// F.S. Menghasilkan node produk baru dengan next = nullptr.
adrProduk alokasiProduk(infotypeProduk x);

// I.S. L dan node seller P terdefinisi.
// F.S. P menjadi elemen pertama pada ListSeller L.
void insertFirstSeller(ListSeller &L, adrSeller P);

// I.S. Seller S dan node produk Q terdefinisi.
// F.S. Q ditambahkan pada posisi terakhir list produk milik S.
void insertLastProduk(adrSeller S, adrProduk Q);

// I.S. L dan idSeller terdefinisi.
// F.S. Menghasilkan alamat seller jika ditemukan, atau nullptr jika tidak ditemukan.
adrSeller searchSeller(ListSeller L, string idSeller);

// I.S. Seller S dan idProduk terdefinisi.
// F.S. Menghasilkan alamat produk pada seller S jika ditemukan, atau nullptr jika tidak ditemukan.
adrProduk searchProduk(adrSeller S, string idProduk);

// I.S. L dan idSeller terdefinisi. Indeks BST milik seller sudah dihapus oleh pemanggil.
// F.S. Seller dengan ID tersebut beserta seluruh produk miliknya dihapus jika ditemukan.
void deleteSeller(ListSeller &L, string idSeller);

// I.S. Seller S dan idProduk terdefinisi. Indeks BST produk sudah dihapus oleh pemanggil.
// F.S. Produk dengan ID tersebut dihapus dari list produk S jika ditemukan.
void deleteProduk(adrSeller S, string idProduk);

// I.S. L mungkin kosong atau berisi beberapa seller.
// F.S. Seluruh data Seller beserta daftar produknya ditampilkan secara terstruktur.
void showAllData(ListSeller L);

// I.S. Seller S terdefinisi atau nullptr.
// F.S. Jumlah jenis produk, total stok, dan nilai aset toko ditampilkan.
void hitungRingkasanToko(adrSeller S);

// I.S. Seller S dan data nama toko serta kota baru sudah terdefinisi.
// F.S. Nama toko dan kota pada seller S diperbarui.
void updateSeller(adrSeller S, string namaTokoBaru, string kotaBaru);

// I.S. Seller S, idProduk, dan data produk baru sudah terdefinisi.
// F.S. Nama, harga, dan stok produk dengan ID tersebut diperbarui jika ditemukan.
void updateProduk(adrSeller S, string idProduk, string namaProdukBaru, int hargaBaru, int stokBaru);

// I.S. L mungkin kosong; hargaMinimum dan hargaMaksimum terdefinisi.
// F.S. Semua produk dengan harga dalam rentang ditampilkan.
void tampilkanProdukRentangHarga(ListSeller L, int hargaMinimum, int hargaMaksimum);

// I.S. L mungkin kosong dan batasStok terdefinisi.
// F.S. Semua produk dengan stok kurang dari atau sama dengan batasStok ditampilkan.
void tampilkanProdukStokMenipis(ListSeller L, int batasStok);

// I.S. L mungkin kosong atau berisi seller dan produk.
// F.S. Seluruh node produk dan seller dihapus; L menjadi kosong.
void dealokasiSemua(ListSeller &L);

#endif // MLL_H_INCLUDED
