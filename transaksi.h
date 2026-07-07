#ifndef TRANSAKSI_H
#define TRANSAKSI_H

/* status_ketersediaan SENGAJA TIDAK ADA di sini - sudah dikoreksi
 * sebelumnya karena redundan dengan data di struct Buku. */
typedef struct Transaksi {
    int id_transaksi;
    char nama_peminjam[100];
    int kode_buku;                 /* relasi ke Buku, dicari lewat cariBukuLinear/BST */
    char tanggal_pinjam[11];       /* format "DD-MM-YYYY" */
    char tanggal_kembali[11];
    int status_transaksi;          /* 0=MENUNGGU, 1=DIPINJAM, 2=DIKEMBALIKAN */
    struct Transaksi *next;        /* dipakai Queue (antrean) ATAU Stack (riwayat),
                                    * tidak pernah dua-duanya bersamaan */
} Transaksi;

#endif