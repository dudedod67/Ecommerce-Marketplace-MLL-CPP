#include "mll.h"

// I.S. ListSeller L belum tentu terisi.
// F.S. L menjadi list kosong dengan L.first = nullptr.
void createListSeller(ListSeller &L) {
    L.first = nullptr;
}

// I.S. Data seller x sudah terdefinisi.
// F.S. Menghasilkan node seller baru dengan next dan firstProduk = nullptr.
adrSeller alokasiSeller(infotypeSeller x) {
    adrSeller P = new elmSeller;
    P->info = x;
    P->next = nullptr;
    P->firstProduk = nullptr;
    return P;
}

// I.S. Data produk x sudah terdefinisi.
// F.S. Menghasilkan node produk baru dengan next = nullptr.
adrProduk alokasiProduk(infotypeProduk x) {
    adrProduk Q = new elmProduk;
    Q->info = x;
    Q->next = nullptr;
    return Q;
}

// I.S. L dan node seller P terdefinisi.
// F.S. P menjadi elemen pertama pada ListSeller L.
void insertFirstSeller(ListSeller &L, adrSeller P) {
    if (P != nullptr) {
        P->next = L.first;
        L.first = P;
    }
}

// I.S. Seller S dan node produk Q terdefinisi.
// F.S. Q ditambahkan pada posisi terakhir list produk milik S.
void insertLastProduk(adrSeller S, adrProduk Q) {
    if (S != nullptr && Q != nullptr) {
        Q->next = nullptr;
        if (S->firstProduk == nullptr) {
            S->firstProduk = Q;
        } else {
            adrProduk bantu = S->firstProduk;
            while (bantu->next != nullptr) {
                bantu = bantu->next;
            }
            bantu->next = Q;
        }
    }
}

// I.S. L dan idSeller terdefinisi.
// F.S. Menghasilkan alamat seller jika ditemukan, atau nullptr jika tidak ditemukan.
adrSeller searchSeller(ListSeller L, string idSeller) {
    adrSeller P = L.first;
    adrSeller found = nullptr;

    while (P != nullptr && found == nullptr) {
        if (P->info.idSeller == idSeller) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

// I.S. Seller S dan idProduk terdefinisi.
// F.S. Menghasilkan alamat produk pada seller S jika ditemukan, atau nullptr jika tidak ditemukan.
adrProduk searchProduk(adrSeller S, string idProduk) {
    adrProduk found = nullptr;

    if (S != nullptr) {
        adrProduk Q = S->firstProduk;
        while (Q != nullptr && found == nullptr) {
            if (Q->info.idProduk == idProduk) {
                found = Q;
            } else {
                Q = Q->next;
            }
        }
    }
    return found;
}

// I.S. L dan idSeller terdefinisi. Indeks BST milik seller sudah dihapus oleh pemanggil.
// F.S. Seller dengan ID tersebut beserta seluruh produk miliknya dihapus jika ditemukan.
void deleteSeller(ListSeller &L, string idSeller) {
    if (L.first == nullptr) {
        cout << "Data Seller masih kosong." << endl;
    } else {
        adrSeller P = L.first;
        adrSeller prev = nullptr;
        bool ketemu = false;

        while (P != nullptr && !ketemu) {
            if (P->info.idSeller == idSeller) {
                ketemu = true;
            } else {
                prev = P;
                P = P->next;
            }
        }

        if (ketemu) {
            adrProduk Q = P->firstProduk;
            while (Q != nullptr) {
                adrProduk hapusQ = Q;
                Q = Q->next;
                delete hapusQ;
            }
            P->firstProduk = nullptr;

            if (prev == nullptr) {
                L.first = P->next;
            } else {
                prev->next = P->next;
            }
            P->next = nullptr;
            delete P;
            cout << "Seller dan seluruh produknya berhasil dihapus." << endl;
        } else {
            cout << "Seller dengan ID " << idSeller << " tidak ditemukan." << endl;
        }
    }
}

// I.S. Seller S dan idProduk terdefinisi. Indeks BST produk sudah dihapus oleh pemanggil.
// F.S. Produk dengan ID tersebut dihapus dari list produk S jika ditemukan.
void deleteProduk(adrSeller S, string idProduk) {
    if (S == nullptr || S->firstProduk == nullptr) {
        cout << "Seller tidak ditemukan atau belum memiliki produk." << endl;
    } else {
        adrProduk Q = S->firstProduk;
        adrProduk prev = nullptr;
        bool ketemu = false;

        while (Q != nullptr && !ketemu) {
            if (Q->info.idProduk == idProduk) {
                ketemu = true;
            } else {
                prev = Q;
                Q = Q->next;
            }
        }

        if (ketemu) {
            if (prev == nullptr) {
                S->firstProduk = Q->next;
            } else {
                prev->next = Q->next;
            }
            Q->next = nullptr;
            delete Q;
            cout << "Produk berhasil dihapus." << endl;
        } else {
            cout << "Produk dengan ID " << idProduk << " tidak ditemukan." << endl;
        }
    }
}

// I.S. L mungkin kosong atau berisi beberapa seller.
// F.S. Seluruh data Seller beserta daftar produknya ditampilkan secara terstruktur.
void showAllData(ListSeller L) {
    if (L.first == nullptr) {
        cout << "Belum ada data Seller di dalam sistem." << endl;
    } else {
        adrSeller P = L.first;
        while (P != nullptr) {
            cout << "========================================" << endl;
            cout << "ID Seller : " << P->info.idSeller << endl;
            cout << "Nama Toko : " << P->info.namaToko << endl;
            cout << "Kota      : " << P->info.kota << endl;
            cout << "Daftar Produk:" << endl;

            adrProduk Q = P->firstProduk;
            if (Q == nullptr) {
                cout << "  - (Belum ada produk)" << endl;
            } else {
                while (Q != nullptr) {
                    cout << "  * [" << Q->info.idProduk << "] " << Q->info.namaProduk
                         << " | Harga: Rp" << Q->info.harga
                         << " | Stok: " << Q->info.stok << endl;
                    Q = Q->next;
                }
            }
            P = P->next;
        }
        cout << "========================================" << endl;
    }
}

// I.S. Seller S terdefinisi atau nullptr.
// F.S. Jumlah jenis produk, total stok, dan nilai aset toko ditampilkan.
void hitungRingkasanToko(adrSeller S) {
    if (S == nullptr) {
        cout << "Seller tidak ditemukan." << endl;
    } else {
        int jumlahJenis = 0;
        long long totalStok = 0;
        long long totalAset = 0;

        adrProduk Q = S->firstProduk;
        while (Q != nullptr) {
            jumlahJenis++;
            totalStok = totalStok + Q->info.stok;
            totalAset = totalAset + (static_cast<long long>(Q->info.harga) * Q->info.stok);
            Q = Q->next;
        }
        cout << "\n--- Ringkasan Toko: " << S->info.namaToko << " ---" << endl;
        cout << "Jumlah Jenis Produk : " << jumlahJenis << " item" << endl;
        cout << "Total Stok Barang   : " << totalStok << " unit" << endl;
        cout << "Total Nilai Aset    : Rp" << totalAset << endl;
    }
}

// I.S. Seller S dan data nama toko serta kota baru sudah terdefinisi.
// F.S. Nama toko dan kota pada seller S diperbarui.
void updateSeller(adrSeller S, string namaTokoBaru, string kotaBaru) {
    if (S != nullptr) {
        S->info.namaToko = namaTokoBaru;
        S->info.kota = kotaBaru;
        cout << "Data seller berhasil diperbarui." << endl;
    } else {
        cout << "Seller tidak ditemukan." << endl;
    }
}

// I.S. Seller S, idProduk, dan data produk baru sudah terdefinisi.
// F.S. Nama, harga, dan stok produk dengan ID tersebut diperbarui jika ditemukan.
void updateProduk(adrSeller S, string idProduk, string namaProdukBaru, int hargaBaru, int stokBaru) {
    adrProduk Q = searchProduk(S, idProduk);
    if (Q != nullptr) {
        Q->info.namaProduk = namaProdukBaru;
        Q->info.harga = hargaBaru;
        Q->info.stok = stokBaru;
        cout << "Data produk berhasil diperbarui." << endl;
    } else {
        cout << "Produk tidak ditemukan pada seller tersebut." << endl;
    }
}

// I.S. L mungkin kosong; hargaMinimum dan hargaMaksimum terdefinisi.
// F.S. Semua produk dengan harga dalam rentang ditampilkan.
void tampilkanProdukRentangHarga(ListSeller L, int hargaMinimum, int hargaMaksimum) {
    int jumlahDitemukan = 0;
    adrSeller P = L.first;

    cout << "\n--- Produk dengan Rentang Harga Rp" << hargaMinimum
         << " sampai Rp" << hargaMaksimum << " ---" << endl;

    while (P != nullptr) {
        adrProduk Q = P->firstProduk;
        while (Q != nullptr) {
            if (Q->info.harga >= hargaMinimum && Q->info.harga <= hargaMaksimum) {
                cout << "Seller: " << P->info.namaToko
                     << " | ID Produk: " << Q->info.idProduk
                     << " | Nama: " << Q->info.namaProduk
                     << " | Harga: Rp" << Q->info.harga
                     << " | Stok: " << Q->info.stok << endl;
                jumlahDitemukan++;
            }
            Q = Q->next;
        }
        P = P->next;
    }

    if (jumlahDitemukan == 0) {
        cout << "Tidak ada produk dalam rentang harga tersebut." << endl;
    }
}

// I.S. L mungkin kosong dan batasStok terdefinisi.
// F.S. Semua produk dengan stok kurang dari atau sama dengan batasStok ditampilkan.
void tampilkanProdukStokMenipis(ListSeller L, int batasStok) {
    int jumlahDitemukan = 0;
    adrSeller P = L.first;

    cout << "\n--- Laporan Produk dengan Stok <= " << batasStok << " ---" << endl;

    while (P != nullptr) {
        adrProduk Q = P->firstProduk;
        while (Q != nullptr) {
            if (Q->info.stok <= batasStok) {
                cout << "Seller: " << P->info.namaToko
                     << " | ID Produk: " << Q->info.idProduk
                     << " | Nama: " << Q->info.namaProduk
                     << " | Stok: " << Q->info.stok << endl;
                jumlahDitemukan++;
            }
            Q = Q->next;
        }
        P = P->next;
    }

    if (jumlahDitemukan == 0) {
        cout << "Tidak ada produk dengan stok menipis." << endl;
    }
}

// I.S. L mungkin kosong atau berisi seller dan produk.
// F.S. Seluruh node produk dan seller dihapus; L menjadi kosong.
void dealokasiSemua(ListSeller &L) {
    adrSeller P = L.first;

    while (P != nullptr) {
        adrSeller hapusP = P;
        P = P->next;

        adrProduk Q = hapusP->firstProduk;
        while (Q != nullptr) {
            adrProduk hapusQ = Q;
            Q = Q->next;
            delete hapusQ;
        }

        hapusP->firstProduk = nullptr;
        hapusP->next = nullptr;
        delete hapusP;
    }

    L.first = nullptr;
}
