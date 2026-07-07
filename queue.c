/* ============================================================
 * queue.c
 * Queue dibangun pakai linked list sendiri (front & rear pointer),
 * BUKAN array - supaya tidak ada batas ukuran tetap, konsisten
 * dengan tema "struktur data dinamis" di seluruh program ini.
 * Enqueue nambah di rear (belakang), dequeue ambil dari front
 * (depan) - inilah yang bikin FIFO, sesuai klaim O(1)/O(1) di
 * BAB II laporan kalian.
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"

static Transaksi *front = NULL;
static Transaksi *rear = NULL;
static int nextId = 1;   /* ID transaksi auto-increment, mulai dari 1 */

void enqueueTransaksi(char *nama, int kode_buku, char *tgl_pinjam, char *tgl_kembali) {
    Transaksi *baru = (Transaksi *)malloc(sizeof(Transaksi));
    if (baru == NULL) {
        printf("GAGAL: alokasi memori gagal.\n");
        return;
    }

    baru->id_transaksi = nextId++;
    strncpy(baru->nama_peminjam, nama, sizeof(baru->nama_peminjam) - 1);
    baru->nama_peminjam[sizeof(baru->nama_peminjam) - 1] = '\0';
    baru->kode_buku = kode_buku;
    strncpy(baru->tanggal_pinjam, tgl_pinjam, sizeof(baru->tanggal_pinjam) - 1);
    baru->tanggal_pinjam[sizeof(baru->tanggal_pinjam) - 1] = '\0';
    strncpy(baru->tanggal_kembali, tgl_kembali, sizeof(baru->tanggal_kembali) - 1);
    baru->tanggal_kembali[sizeof(baru->tanggal_kembali) - 1] = '\0';
    baru->status_transaksi = 0;   /* MENUNGGU */
    baru->next = NULL;

    if (rear == NULL) {
        front = rear = baru;
    } else {
        rear->next = baru;
        rear = baru;
    }

    printf("BERHASIL: transaksi id %d masuk antrean (status: MENUNGGU).\n", baru->id_transaksi);
}

Transaksi* dequeueTransaksi(void) {
    if (front == NULL) {
        return NULL;   /* antrean kosong, biar dicek di pemanggil */
    }
    Transaksi *keluar = front;
    front = front->next;
    if (front == NULL) {
        rear = NULL;   /* antrean jadi kosong total, rear ikut direset */
    }
    keluar->next = NULL;   /* putus dari rantai queue, bersih sebelum dipakai struktur lain */
    return keluar;
}

void tampilkanAntrean(void) {
    if (front == NULL) {
        printf("Antrean kosong.\n");
        return;
    }
    printf("%-4s | %-20s | %-6s | %-12s | %-12s\n",
           "ID", "Nama Peminjam", "Kode", "Tgl Pinjam", "Tgl Kembali");
    Transaksi *cur = front;
    while (cur != NULL) {
        printf("%-4d | %-20s | %-6d | %-12s | %-12s\n",
               cur->id_transaksi, cur->nama_peminjam, cur->kode_buku,
               cur->tanggal_pinjam, cur->tanggal_kembali);
        cur = cur->next;
    }
}
