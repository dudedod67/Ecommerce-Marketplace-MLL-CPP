#include <iostream>
#include <string>
#include "mll.h"
#include "bst.h"

using namespace std;

// I.S. Pesan dan variabel nilai tersedia.
// F.S. Mengembalikan true jika input berupa bilangan bulat; jika salah, input dibersihkan.
bool inputInteger(string pesan, int &nilai) {
    bool valid = true;
    cout << pesan;
    cin >> nilai;

    if (cin.fail()) {
        valid = false;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus berupa angka. Silakan coba lagi." << endl;
    }
    return valid;
}

// I.S. Pesan dan variabel nilai tersedia.
// F.S. Nilai berisi bilangan bulat tidak negatif.
void inputBilanganNonNegatif(string pesan, int &nilai) {
    bool valid = false;
    while (!valid) {
        if (inputInteger(pesan, nilai)) {
            if (nilai >= 0) {
                valid = true;
            } else {
                cout << "Nilai tidak boleh negatif. Silakan coba lagi." << endl;
            }
        }
    }
}

// I.S. TreeProduk T terdefinisi dan seller serta produk sudah berada di MLL.
// F.S. Node indeks produk ditambahkan ke BST jika ID belum digunakan.
void buatIndeksProduk(TreeProduk &T, adrSeller S, adrProduk P) {
    if (S != nullptr && P != nullptr) {
        adrBST indeks = alokasiNodeBST(P->info.idProduk, S, P);
        bool berhasil = insertBST(T.root, indeks);
        if (!berhasil) {
            delete indeks;
            cout << "Peringatan: ID produk duplikat, indeks BST tidak ditambahkan." << endl;
        }
    }
}

int main() {
    ListSeller L;
    TreeProduk T;
    createListSeller(L);
    createTree(T);

    // Data awal Seller. Urutan pemanggilan dibalik karena ListSeller menggunakan Insert First.
    adrSeller s1 = alokasiSeller({"S01", "Tech_Store", "Bandung"});
    adrSeller s2 = alokasiSeller({"S02", "Fashion_Hub", "Jakarta"});
    adrSeller s3 = alokasiSeller({"S03", "Fresh_Mart", "Surabaya"});
    insertFirstSeller(L, s3);
    insertFirstSeller(L, s2);
    insertFirstSeller(L, s1);

    // Data awal Produk. Setiap produk masuk ke MLL dan dibuatkan satu indeks pada BST.
    adrProduk p1 = alokasiProduk({"P01", "Mouse_Wireless", 150000, 10});
    insertLastProduk(s1, p1);
    buatIndeksProduk(T, s1, p1);

    adrProduk p2 = alokasiProduk({"P02", "Keyboard_Mekanik", 450000, 5});
    insertLastProduk(s1, p2);
    buatIndeksProduk(T, s1, p2);

    adrProduk p3 = alokasiProduk({"P03", "Jaket_Hoodie", 200000, 8});
    insertLastProduk(s2, p3);
    buatIndeksProduk(T, s2, p3);

    int pilihan = -1;
    while (pilihan != 0) {
        cout << "\n=== E-COMMERCE MARKETPLACE MANAGEMENT SYSTEM ===" << endl;
        cout << "Struktur Data: MLL-00 + Binary Search Tree" << endl;
        cout << "1. Tambah Seller Baru (MLL - Insert First)" << endl;
        cout << "2. Tambah Produk ke Seller (MLL - Insert Last + BST)" << endl;
        cout << "3. Tampilkan Semua Seller, Produk & Indeks BST (MLL + BST Inorder)" << endl;
        cout << "4. Cari Seller & Produk (MLL + BST)" << endl;
        cout << "5. Hapus Produk dari Seller (MLL + BST)" << endl;
        cout << "6. Hapus Seller beserta Produknya (MLL + BST)" << endl;
        cout << "7. Hitung Ringkasan & Nilai Aset Toko" << endl;
        cout << "8. Ubah Data Seller" << endl;
        cout << "9. Ubah Data Produk" << endl;
        cout << "10. Tampilkan Produk berdasarkan Rentang Harga" << endl;
        cout << "11. Laporan Produk dengan Stok Menipis" << endl;
        cout << "0. Keluar" << endl;

        bool inputValid = inputInteger("Pilih menu: ", pilihan);
        if (!inputValid) {
            pilihan = -1;
        }

        if (pilihan == 1) {
            infotypeSeller dataS;
            cout << "ID Seller (tanpa spasi)   : ";
            cin >> dataS.idSeller;

            if (searchSeller(L, dataS.idSeller) != nullptr) {
                cout << "Gagal: ID Seller sudah terdaftar!" << endl;
            } else {
                cout << "Nama Toko (tanpa spasi)   : ";
                cin >> dataS.namaToko;
                cout << "Kota (tanpa spasi)        : ";
                cin >> dataS.kota;
                insertFirstSeller(L, alokasiSeller(dataS));
                cout << "Seller berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            string idS;
            cout << "Masukkan ID Seller tujuan : ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);

            if (targetS == nullptr) {
                cout << "Seller tidak ditemukan!" << endl;
            } else {
                infotypeProduk dataP;
                cout << "ID Produk (unik global)   : ";
                cin >> dataP.idProduk;

                if (searchBST(T.root, dataP.idProduk) != nullptr) {
                    cout << "Gagal: ID Produk sudah digunakan oleh seller lain atau seller ini." << endl;
                } else {
                    cout << "Nama Produk (tanpa spasi) : ";
                    cin >> dataP.namaProduk;
                    inputBilanganNonNegatif("Harga Produk              : ", dataP.harga);
                    inputBilanganNonNegatif("Stok Produk               : ", dataP.stok);

                    adrProduk Q = alokasiProduk(dataP);
                    insertLastProduk(targetS, Q);
                    buatIndeksProduk(T, targetS, Q);
                    cout << "Produk berhasil ditambahkan ke " << targetS->info.namaToko << "." << endl;
                }
            }
        } else if (pilihan == 3) {
            showAllData(L);
            cout << "\n--- INDEKS PRODUK BST (INORDER) ---" << endl;
            if (T.root == nullptr) {
                cout << "BST masih kosong. Belum ada indeks produk." << endl;
            } else {
                displayBST(T.root);
                cout << "Jumlah node BST : " << countBST(T.root) << endl;
                adrBST minimum = getMinNodeBST(T.root);
                adrBST maksimum = getMaxNodeBST(T.root);
                if (minimum != nullptr && maksimum != nullptr) {
                    cout << "ID terkecil     : " << minimum->idProduk << endl;
                    cout << "ID terbesar     : " << maksimum->idProduk << endl;
                }
            }
        } else if (pilihan == 4) {
            string idS;
            string idP;
            cout << "Masukkan ID Seller : ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);

            if (targetS == nullptr) {
                cout << "Seller tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan Toko: " << targetS->info.namaToko
                     << " (" << targetS->info.kota << ")" << endl;
                cout << "Masukkan ID Produk yang dicari pada toko ini: ";
                cin >> idP;
                adrBST hasilBST = searchBST(T.root, idP);

                if (hasilBST != nullptr && hasilBST->seller == targetS) {
                    adrProduk hasilProduk = hasilBST->produk;
                    cout << "Produk ditemukan melalui BST: " << hasilProduk->info.namaProduk
                         << " | ID: " << hasilProduk->info.idProduk
                         << " | Harga: Rp" << hasilProduk->info.harga
                         << " | Stok: " << hasilProduk->info.stok << endl;
                } else {
                    cout << "Produk tidak ditemukan pada seller tersebut." << endl;
                }
            }
        } else if (pilihan == 5) {
            string idS;
            string idP;
            cout << "Masukkan ID Seller : ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);

            if (targetS == nullptr) {
                cout << "Seller tidak ditemukan." << endl;
            } else {
                cout << "Masukkan ID Produk yang akan dihapus: ";
                cin >> idP;
                adrBST indeks = searchBST(T.root, idP);

                if (indeks != nullptr && indeks->seller == targetS) {
                    // Hapus indeks BST terlebih dahulu agar tidak ada pointer ke node MLL yang sudah dihapus.
                    deleteBST(T.root, idP);
                    deleteProduk(targetS, idP);
                } else {
                    cout << "Produk tidak ditemukan pada seller tersebut." << endl;
                }
            }
        } else if (pilihan == 6) {
            string idS;
            cout << "Masukkan ID Seller yang akan dihapus: ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);

            if (targetS != nullptr) {
                // Semua indeks produk seller dihapus sebelum seluruh node MLL didealokasi.
                deleteIndexProdukSeller(T, targetS);
                deleteSeller(L, idS);
            } else {
                cout << "Seller dengan ID " << idS << " tidak ditemukan." << endl;
            }
        } else if (pilihan == 7) {
            string idS;
            cout << "Masukkan ID Seller: ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);
            hitungRingkasanToko(targetS);
        } else if (pilihan == 8) {
            string idS;
            string namaTokoBaru;
            string kotaBaru;
            cout << "Masukkan ID Seller yang akan diubah: ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);

            if (targetS == nullptr) {
                cout << "Seller tidak ditemukan." << endl;
            } else {
                cout << "Nama toko baru (tanpa spasi): ";
                cin >> namaTokoBaru;
                cout << "Kota baru (tanpa spasi)     : ";
                cin >> kotaBaru;
                updateSeller(targetS, namaTokoBaru, kotaBaru);
            }
        } else if (pilihan == 9) {
            string idS;
            string idP;
            string namaProdukBaru;
            int hargaBaru = 0;
            int stokBaru = 0;

            cout << "Masukkan ID Seller: ";
            cin >> idS;
            adrSeller targetS = searchSeller(L, idS);

            if (targetS == nullptr) {
                cout << "Seller tidak ditemukan." << endl;
            } else {
                cout << "Masukkan ID Produk yang akan diubah: ";
                cin >> idP;
                adrBST indeks = searchBST(T.root, idP);

                if (indeks == nullptr || indeks->seller != targetS) {
                    cout << "Produk tidak ditemukan pada seller tersebut." << endl;
                } else {
                    cout << "Nama produk baru (tanpa spasi): ";
                    cin >> namaProdukBaru;
                    inputBilanganNonNegatif("Harga baru                   : ", hargaBaru);
                    inputBilanganNonNegatif("Stok baru                    : ", stokBaru);
                    updateProduk(targetS, idP, namaProdukBaru, hargaBaru, stokBaru);
                }
            }
        } else if (pilihan == 10) {
            int hargaMinimum = 0;
            int hargaMaksimum = 0;
            inputBilanganNonNegatif("Masukkan harga minimum: ", hargaMinimum);
            inputBilanganNonNegatif("Masukkan harga maksimum: ", hargaMaksimum);

            while (hargaMaksimum < hargaMinimum) {
                cout << "Harga maksimum tidak boleh lebih kecil dari harga minimum." << endl;
                inputBilanganNonNegatif("Masukkan kembali harga maksimum: ", hargaMaksimum);
            }
            tampilkanProdukRentangHarga(L, hargaMinimum, hargaMaksimum);
        } else if (pilihan == 11) {
            int batasStok = 0;
            inputBilanganNonNegatif("Tampilkan produk dengan stok sama dengan atau di bawah: ", batasStok);
            tampilkanProdukStokMenipis(L, batasStok);
        } else if (pilihan == 0) {
            // BST dibersihkan lebih dahulu karena node BST menyimpan pointer ke node MLL.
            clearTree(T);
            dealokasiSemua(L);
            cout << "Seluruh indeks BST dan data MLL berhasil dibersihkan. Program selesai." << endl;
        } else {
            cout << "Pilihan tidak valid. Masukkan angka menu 0 sampai 11." << endl;
        }
    }

    return 0;
}
