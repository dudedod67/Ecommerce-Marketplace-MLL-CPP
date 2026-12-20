#include "bst.h"

// I.S. TreeProduk T belum tentu terisi.
// F.S. T menjadi pohon kosong dengan T.root = nullptr.
void createTree(TreeProduk &T) {
    T.root = nullptr;
}

// I.S. idProduk, seller, dan produk terdefinisi.
// F.S. Menghasilkan node indeks BST baru dengan left dan right = nullptr.
adrBST alokasiNodeBST(string idProduk, adrSeller seller, adrProduk produk) {
    adrBST P = new elmBST;
    P->idProduk = idProduk;
    P->seller = seller;
    P->produk = produk;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

// I.S. Root BST dan node P terdefinisi; key ID Produk tidak boleh duplikat.
// F.S. P dimasukkan secara rekursif ke BST; mengembalikan true jika berhasil.
bool insertBST(adrBST &root, adrBST P) {
    bool berhasil = false;

    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
            berhasil = true;
        } else if (P->idProduk < root->idProduk) {
            berhasil = insertBST(root->left, P);
        } else if (P->idProduk > root->idProduk) {
            berhasil = insertBST(root->right, P);
        }
    }

    return berhasil;
}

// I.S. Root BST dan idProduk terdefinisi.
// F.S. Menghasilkan node BST dengan ID tersebut atau nullptr jika tidak ditemukan.
adrBST searchBST(adrBST root, string idProduk) {
    adrBST hasil = nullptr;

    if (root == nullptr) {
        hasil = nullptr;
    } else if (idProduk == root->idProduk) {
        hasil = root;
    } else if (idProduk < root->idProduk) {
        hasil = searchBST(root->left, idProduk);
    } else {
        hasil = searchBST(root->right, idProduk);
    }

    return hasil;
}

// I.S. Root BST terdefinisi.
// F.S. Menghasilkan node dengan ID terkecil pada subtree atau nullptr jika kosong.
adrBST getMinNodeBST(adrBST root) {
    adrBST hasil = root;

    if (root != nullptr) {
        if (root->left != nullptr) {
            hasil = getMinNodeBST(root->left);
        }
    }

    return hasil;
}

// I.S. Root BST terdefinisi.
// F.S. Menghasilkan node dengan ID terbesar pada subtree atau nullptr jika kosong.
adrBST getMaxNodeBST(adrBST root) {
    adrBST hasil = root;

    if (root != nullptr) {
        if (root->right != nullptr) {
            hasil = getMaxNodeBST(root->right);
        }
    }

    return hasil;
}

// I.S. Root BST terdefinisi.
// F.S. Menghasilkan jumlah seluruh node pada subtree.
int countBST(adrBST root) {
    int jumlah = 0;

    if (root != nullptr) {
        jumlah = 1 + countBST(root->left) + countBST(root->right);
    }

    return jumlah;
}

// I.S. Root BST mungkin kosong.
// F.S. Menampilkan seluruh indeks produk menggunakan Inorder Traversal.
void displayBST(adrBST root) {
    if (root != nullptr) {
        displayBST(root->left);

        if (root->seller != nullptr && root->produk != nullptr) {
            cout << "ID Produk : " << root->idProduk
                 << " | Seller: " << root->seller->info.idSeller
                 << " | Toko: " << root->seller->info.namaToko
                 << " | Nama: " << root->produk->info.namaProduk
                 << " | Harga: Rp" << root->produk->info.harga
                 << " | Stok: " << root->produk->info.stok << endl;
        }

        displayBST(root->right);
    }
}

// I.S. Root BST dan idProduk terdefinisi.
// F.S. Node dengan ID tersebut dihapus jika ditemukan; struktur BST tetap terjaga.
void deleteBST(adrBST &root, string idProduk) {
    if (root != nullptr) {
        if (idProduk < root->idProduk) {
            deleteBST(root->left, idProduk);
        } else if (idProduk > root->idProduk) {
            deleteBST(root->right, idProduk);
        } else {
            if (root->left == nullptr) {
                adrBST hapus = root;
                root = root->right;
                hapus->right = nullptr;
                delete hapus;
            } else if (root->right == nullptr) {
                adrBST hapus = root;
                root = root->left;
                hapus->left = nullptr;
                delete hapus;
            } else {
                adrBST penerus = getMinNodeBST(root->right);
                root->idProduk = penerus->idProduk;
                root->seller = penerus->seller;
                root->produk = penerus->produk;
                deleteBST(root->right, penerus->idProduk);
            }
        }
    }
}

// I.S. T terdefinisi dan S merupakan seller pada MLL.
// F.S. Seluruh indeks BST produk milik S dihapus sebelum node MLL produk didealokasi.
void deleteIndexProdukSeller(TreeProduk &T, adrSeller S) {
    if (S != nullptr) {
        adrProduk Q = S->firstProduk;
        while (Q != nullptr) {
            deleteBST(T.root, Q->info.idProduk);
            Q = Q->next;
        }
    }
}

// I.S. root mungkin kosong atau menunjuk subtree BST.
// F.S. Seluruh node pada subtree didealokasi dan root menjadi nullptr.
static void clearTreeNode(adrBST &root) {
    if (root != nullptr) {
        clearTreeNode(root->left);
        clearTreeNode(root->right);
        delete root;
        root = nullptr;
    }
}

// I.S. T mungkin kosong atau berisi indeks produk.
// F.S. Seluruh node BST didealokasi dan T.root menjadi nullptr.
void clearTree(TreeProduk &T) {
    clearTreeNode(T.root);
}
