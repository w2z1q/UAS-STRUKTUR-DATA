#ifndef BST_H
#define BST_H

#include "buku.h"

/* Node BST TIDAK menyimpan data buku sendiri - dia cuma nyimpen
 * POINTER ke Buku yang sudah ada di linked list. Jadi data buku
 * cuma ada satu salinan di memori, BST cuma "indeks" buat cari
 * cepat, bukan tempat penyimpanan kedua. */
typedef struct NodeBST {
    Buku *data;
    struct NodeBST *kiri;
    struct NodeBST *kanan;
} NodeBST;

void insertKeBST(Buku *data);
Buku* cariBukuBST(int kode);
void tampilkanInorderBST(void);

#endif