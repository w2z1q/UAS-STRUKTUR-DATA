/* ============================================================
 * linkedlist.c
 * Isinya SAMA PERSIS dengan fungsi-fungsi di Fase 1 kemarin.
 * Bedanya: TIDAK ADA main() di sini, dan struct-nya diambil
 * dari buku.h, bukan didefinisikan ulang di sini.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "buku.h"     /* ambil definisi struct Buku dari sini */

Buku *head = NULL;

int hitungStatus(int stok) {
    return (stok > 0) ? 1 : 0;
}

void tambahBuku(int kode, char *judul, char *penulis, char *kategori, int stok) {
    Buku *cek = head;
    while (cek != NULL) {
        if (cek->kode_buku == kode) {
            printf("GAGAL: kode_buku %d sudah dipakai buku lain.\n", kode);
            return;
        }
        cek = cek->next;
    }

    Buku *baru = (Buku *)malloc(sizeof(Buku));
    if (baru == NULL) {
        printf("GAGAL: alokasi memori gagal.\n");
        return;
    }

    baru->kode_buku = kode;
    strncpy(baru->judul, judul, sizeof(baru->judul) - 1);
    baru->judul[sizeof(baru->judul) - 1] = '\0';
    strncpy(baru->penulis, penulis, sizeof(baru->penulis) - 1);
    baru->penulis[sizeof(baru->penulis) - 1] = '\0';
    strncpy(baru->kategori, kategori, sizeof(baru->kategori) - 1);
    baru->kategori[sizeof(baru->kategori) - 1] = '\0';
    baru->stok = stok;
    baru->status_ketersediaan = hitungStatus(stok);

    baru->next = head;
    head = baru;

    printf("BERHASIL: buku '%s' ditambahkan.\n", judul);
}

void cetakBuku(Buku *b) {
    printf("%-6d | %-25s | %-20s | %-12s | %-4d | %s\n",
           b->kode_buku, b->judul, b->penulis, b->kategori,
           b->stok, b->status_ketersediaan ? "TERSEDIA" : "HABIS");
}

void tampilkanSemuaBuku(void) {
    if (head == NULL) {
        printf("Belum ada data buku.\n");
        return;
    }
    printf("%-6s | %-25s | %-20s | %-12s | %-4s | %s\n",
           "Kode", "Judul", "Penulis", "Kategori", "Stok", "Status");
    Buku *cur = head;
    while (cur != NULL) {
        cetakBuku(cur);
        cur = cur->next;
    }
}

void tampilkanByKategori(char *kategori) {
    int ditemukan = 0;
    Buku *cur = head;
    printf("%-6s | %-25s | %-20s | %-12s | %-4s | %s\n",
           "Kode", "Judul", "Penulis", "Kategori", "Stok", "Status");
    while (cur != NULL) {
        if (strcmp(cur->kategori, kategori) == 0) {
            cetakBuku(cur);
            ditemukan = 1;
        }
        cur = cur->next;
    }
    if (!ditemukan) {
        printf("Tidak ada buku dengan kategori '%s'.\n", kategori);
    }
}

void hapusBuku(int kode) {
    Buku *cur = head;
    Buku *prev = NULL;

    while (cur != NULL && cur->kode_buku != kode) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        printf("GAGAL: buku dengan kode %d tidak ditemukan.\n", kode);
        return;
    }

    if (prev == NULL) {
        head = cur->next;
    } else {
        prev->next = cur->next;
    }

    printf("BERHASIL: buku '%s' (kode %d) dihapus.\n", cur->judul, kode);
    free(cur);
}

/* ------------------------------------------------------------
 * BARU: cari pointer node berdasarkan kode_buku - O(n)
 * Ini FUNGSI TAMBAHAN, bukan modifikasi fungsi lama.
 * Dipakai main.c buat ambil pointer node yang sama persis
 * dengan yang ada di linked list, lalu dikasih ke BST.
 * ------------------------------------------------------------ */
Buku* cariBukuLinear(int kode) {
    Buku *cur = head;
    while (cur != NULL) {
        if (cur->kode_buku == kode) {
            return cur;
        }
        cur = cur->next;
    }
    return NULL;
}

/* ------------------------------------------------------------
 * BARU: update stok buku (+delta atau -delta), dipakai saat
 * transaksi diproses (stok berkurang) atau di-undo (stok balik).
 * status_ketersediaan otomatis dihitung ulang lewat hitungStatus,
 * SATU sumber logika yang sama dipakai dari awal (lihat tambahBuku).
 * ------------------------------------------------------------ */
void updateStok(int kode, int delta) {
    Buku *b = cariBukuLinear(kode);
    if (b == NULL) {
        return;   /* buku tidak ditemukan, tidak ada yang diupdate */
    }
    b->stok += delta;
    if (b->stok < 0) {
        b->stok = 0;   /* guard: stok tidak boleh negatif */
    }
    b->status_ketersediaan = hitungStatus(b->stok);
}
