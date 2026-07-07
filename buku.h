/* ============================================================
 * buku.h
 * Ini file "kamus bersama". Isinya cuma definisi struct dan
 * daftar nama fungsi (tanpa isi). Semua file .c yang butuh
 * struct Buku tinggal #include file ini - jadi struct-nya
 * cuma ada SATU definisi, tidak mungkin beda-beda diam-diam.
 * ============================================================ */

#ifndef BUKU_H      /* mencegah file ini ke-include dua kali */
#define BUKU_H

typedef struct Buku {
    int kode_buku;
    char judul[100];
    char penulis[50];
    char kategori[30];
    int stok;
    int status_ketersediaan;
    struct Buku *next;
} Buku;

/* Daftar fungsi dari linkedlist.c yang boleh dipanggil file lain.
 * Ini seperti "daftar isi" - isi aslinya ada di linkedlist.c */
int hitungStatus(int stok);
void tambahBuku(int kode, char *judul, char *penulis, char *kategori, int stok);
void tampilkanSemuaBuku(void);
void tampilkanByKategori(char *kategori);
void hapusBuku(int kode);
void cetakBuku(Buku *b);              /* dulu cuma dipakai internal, sekarang dipakai bst.c juga */
Buku* cariBukuLinear(int kode);        /* BARU: cari pointer node, dibutuhkan BST buat ambil data yang sama */
void updateStok(int kode, int delta);  /* BARU: dipakai proses pinjam & undo transaksi */

#endif