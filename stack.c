/* ============================================================
 * stack.c
 * Stack juga pakai linked list (top pointer). PENTING: field
 * "next" di struct Transaksi DIPAKAI ULANG di sini sebagai
 * pointer "ke bawah" di stack - bukan bug, karena satu transaksi
 * cuma pernah ada di Queue ATAU Stack, tidak pernah dua-duanya.
 * Push/pop di top -> O(1), sesuai klaim BAB II.
 * ============================================================ */

#include <stdio.h>
#include "stack.h"

static Transaksi *top = NULL;

void pushRiwayat(Transaksi *t) {
    t->next = top;
    top = t;
}

Transaksi* popRiwayat(void) {
    if (top == NULL) {
        return NULL;   /* riwayat kosong */
    }
    Transaksi *keluar = top;
    top = top->next;
    keluar->next = NULL;
    return keluar;
}

void tampilkanRiwayat(void) {
    if (top == NULL) {
        printf("Riwayat kosong.\n");
        return;
    }
    printf("%-4s | %-20s | %-6s | %-12s | %-12s | %s\n",
           "ID", "Nama Peminjam", "Kode", "Tgl Pinjam", "Tgl Kembali", "Status");
    Transaksi *cur = top;
    while (cur != NULL) {
        const char *status = (cur->status_transaksi == 1) ? "DIPINJAM" :
                              (cur->status_transaksi == 2) ? "DIKEMBALIKAN" : "MENUNGGU";
        printf("%-4d | %-20s | %-6d | %-12s | %-12s | %s\n",
               cur->id_transaksi, cur->nama_peminjam, cur->kode_buku,
               cur->tanggal_pinjam, cur->tanggal_kembali, status);
        cur = cur->next;
    }
}