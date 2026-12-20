#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include "mll.h"

// Node BST menyimpan key ID Produk dan pointer ke data asli pada MLL.
typedef struct elmBST *adrBST;

struct elmBST {
    string idProduk;
    adrSeller seller;
    adrProduk produk;
    adrBST left;
    adrBST right;
};

struct TreeProduk {
    adrBST root;
};

// I.S. TreeProduk T belum tentu terisi.
// F.S. T menjadi pohon kosong dengan T.root = nullptr.
void createTree(TreeProduk &T);

// I.S. idProduk, seller, dan produk terdefinisi.
// F.S. Menghasilkan node indeks BST baru dengan left dan right = nullptr.
adrBST alokasiNodeBST(string idProduk, adrSeller seller, adrProduk produk);

// I.S. Root BST dan node P terdefinisi; key ID Produk tidak boleh duplikat.
// F.S. P dimasukkan secara rekursif ke BST; mengembalikan true jika berhasil.
bool insertBST(adrBST &root, adrBST P);

// I.S. Root BST dan idProduk terdefinisi.
// F.S. Menghasilkan node BST dengan ID tersebut atau nullptr jika tidak ditemukan.
adrBST searchBST(adrBST root, string idProduk);

// I.S. Root BST terdefinisi.
// F.S. Menghasilkan node dengan ID terkecil pada subtree atau nullptr jika kosong.
adrBST getMinNodeBST(adrBST root);

// I.S. Root BST terdefinisi.
// F.S. Menghasilkan node dengan ID terbesar pada subtree atau nullptr jika kosong.
adrBST getMaxNodeBST(adrBST root);

// I.S. Root BST terdefinisi.
// F.S. Menghasilkan jumlah seluruh node pada subtree.
int countBST(adrBST root);

// I.S. Root BST mungkin kosong.
// F.S. Menampilkan seluruh indeks produk menggunakan Inorder Traversal.
void displayBST(adrBST root);

// I.S. Root BST dan idProduk terdefinisi.
// F.S. Node dengan ID tersebut dihapus jika ditemukan; struktur BST tetap terjaga.
void deleteBST(adrBST &root, string idProduk);

// I.S. T terdefinisi dan S merupakan seller pada MLL.
// F.S. Seluruh indeks BST produk milik S dihapus sebelum node MLL produk didealokasi.
void deleteIndexProdukSeller(TreeProduk &T, adrSeller S);

// I.S. T mungkin kosong atau berisi indeks produk.
// F.S. Seluruh node BST didealokasi dan T.root menjadi nullptr.
void clearTree(TreeProduk &T);

#endif // BST_H_INCLUDED
