/* ============================================================
 * bst.c
 * BST diindeks berdasarkan kode_buku.
 * "static" di depan root dan fungsi internal artinya variabel/
 * fungsi ini HANYA bisa diakses dari dalam file ini - file lain
 * (termasuk main.c) wajib lewat insertKeBST/cariBukuBST, tidak
 * bisa oprek root secara langsung. Ini mencegah bug tidak sengaja
 * dari file lain.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

static NodeBST *root = NULL;

/* ------------------------------------------------------------
 * INSERT - rekursif, turun kiri jika lebih kecil, kanan jika
 * lebih besar. Rata-rata O(log n) KALAU tree seimbang.
 *
 * PERINGATAN yang harus lo tau (bukan basa-basi): kalau kode_buku
 * dimasukkan dalam urutan sudah terurut (1,2,3,4,5,...), BST ini
 * akan "miring" jadi rantai lurus ke satu sisi - performanya
 * turun jadi O(n), PERSIS seperti klaim "kasus terburuk" di BAB
 * II laporan kalian. Ini bukan bug, ini karakteristik BST standar
 * tanpa self-balancing. Kalau mau demo BST yang responsif,
 * masukkan data dengan kode ACAK, bukan berurutan.
 * ------------------------------------------------------------ */
static NodeBST* insertNode(NodeBST *node, Buku *data) {
    if (node == NULL) {
        NodeBST *baru = (NodeBST *)malloc(sizeof(NodeBST));
        baru->data = data;
        baru->kiri = NULL;
        baru->kanan = NULL;
        return baru;
    }

    if (data->kode_buku < node->data->kode_buku) {
        node->kiri = insertNode(node->kiri, data);
    } else if (data->kode_buku > node->data->kode_buku) {
        node->kanan = insertNode(node->kanan, data);
    }
    /* kalau kode_buku sama persis -> tidak disisipkan ulang.
     * Ini aman: kasus ini cuma kejadian kalau ada yang manggil
     * insertKeBST dua kali untuk buku yang sama (misal gara-gara
     * tambahBuku ditolak karena duplikat, lalu tetap dicoba
     * insert ke BST - kasus ini otomatis di-skip di sini). */

    return node;
}

void insertKeBST(Buku *data) {
    root = insertNode(root, data);
}

/* ------------------------------------------------------------
 * CARI - rekursif, ini yang bikin BST unggul dibanding linear
 * search di linked list. Tiap langkah membuang setengah sisa
 * pencarian (kalau tree seimbang) -> O(log n).
 * ------------------------------------------------------------ */
static Buku* cariNode(NodeBST *node, int kode) {
    if (node == NULL) {
        return NULL;   // sampai ujung, tidak ketemu
    }
    if (kode == node->data->kode_buku) {
        return node->data;
    }
    if (kode < node->data->kode_buku) {
        return cariNode(node->kiri, kode);
    }
    return cariNode(node->kanan, kode);
}

Buku* cariBukuBST(int kode) {
    return cariNode(root, kode);
}

/* ------------------------------------------------------------
 * INORDER TRAVERSAL - efek samping yang berguna: inorder BST
 * otomatis menghasilkan data terurut ASCENDING berdasarkan
 * kode_buku, tanpa perlu sorting terpisah.
 * ------------------------------------------------------------ */
static void inorder(NodeBST *node) {
    if (node == NULL) return;
    inorder(node->kiri);
    cetakBuku(node->data);
    inorder(node->kanan);
}

void tampilkanInorderBST(void) {
    if (root == NULL) {
        printf("BST kosong.\n");
        return;
    }
    printf("%-6s | %-25s | %-20s | %-12s | %-4s | %s\n",
           "Kode", "Judul", "Penulis", "Kategori", "Stok", "Status");
    inorder(root);
}