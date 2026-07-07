/* ============================================================
 * main.c
 * Cuma isi menu dan panggilan fungsi. Tidak ada definisi struct
 * atau logika linked list di sini - itu semua ada di
 * linkedlist.c. main.c cuma "manggil" lewat nama fungsi yang
 * sudah didaftarkan di buku.h.
 *
 * Nanti Fase 2 (BST) tinggal nambah:
 *   #include "bst.h"
 * dan nambah pilihan menu baru di bawah - TANPA ubah linkedlist.c
 * ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "buku.h"
#include "bst.h"
#include "queue.h"
#include "stack.h"

/* ------------------------------------------------------------
 * BARU: fungsi baca baris yang AMAN.
 * Masalah yang diperbaiki: fgets biasa gagal "memakan" newline
 * kalau input pas atau melebihi ukuran buffer (contoh nyata:
 * "DD-MM-YYYY" = 10 karakter, pas banget sama buffer char[11]).
 * Newline yang ketinggalan bikin input BERIKUTNYA kebaca salah.
 * Fungsi ini mengecek: kalau newline belum kebaca, sisa karakter
 * di buffer input dibuang manual sampai ketemu newline asli.
 * ------------------------------------------------------------ */
void bacaBaris(char *buffer, int ukuran) {
    fgets(buffer, ukuran, stdin);
    int panjang = strlen(buffer);
    if (panjang > 0 && buffer[panjang - 1] == '\n') {
        buffer[panjang - 1] = '\0';   /* newline sudah kebaca, tinggal dibuang */
    } else {
        /* newline BELUM kebaca (input lebih panjang dari buffer) -
         * buang paksa sisa karakter di stream sampai newline/EOF */
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

/* ------------------------------------------------------------
 * BARU: load 10 data dummy sekali panggil, biar demo nggak perlu
 * ngetik manual 50 field satu-satu. Fungsi ini CUMA manggil
 * tambahBuku + sinkronisasi BST yang SUDAH ADA, dipanggil berulang
 * dengan data hardcoded - tidak ada logika baru yang perlu ditest
 * ulang dari nol, karena tambahBuku sendiri sudah teruji.
 *
 * CATATAN JUJUR: kalau kode buku di dataset ini kebetulan sama
 * dengan yang sudah diinput manual sebelumnya, tambahBuku akan
 * cetak "GAGAL: kode_buku sudah dipakai" untuk entri itu saja -
 * entri lain di dataset tetap lanjut masuk. Bukan all-or-nothing.
 * ------------------------------------------------------------ */
void muatDatasetDummy(void) {
    /* kode acak sengaja, bukan berurutan - biar BST tidak miring */
    tambahBuku(5,  "Laskar Pelangi",         "Andrea Hirata",           "Fiksi",              3);
    tambahBuku(12, "Bumi Manusia",           "Pramoedya Ananta T.",   "Fiksi",              0);
    tambahBuku(3,  "Sapiens",                "Yuval Noah Harari",       "Nonfiksi",           4);
    tambahBuku(18, "Filosofi Teras",         "Henry Manampiring",       "Nonfiksi",           2);
    tambahBuku(9,  "Negeri 5 Menara",        "Ahmad Fuadi",             "Fiksi",              1);
    tambahBuku(1,  "Atomic Habits",          "James Clear",             "Self Dev",  5);
    tambahBuku(15, "Cantik Itu Luka",        "Eka Kurniawan",           "Fiksi",              2);
    tambahBuku(7,  "Pulang",                 "Tere Liye",               "Fiksi",              3);
    tambahBuku(20, "Bodo Amat",              "Mark Manson",             "Self Dev",  0);
    tambahBuku(4,  "Ronggeng Dukuh Paruk",   "Ahmad Tohari",            "Fiksi",              1);

    /* Sinkron SEMUA buku yang berhasil masuk linked list ke BST -
     * pakai kode yang sama seperti sinkronisasi di menu 1, cuma
     * dijalankan berulang untuk 10 kode sekaligus. */
    int semuaKode[10] = {5, 12, 3, 18, 9, 1, 15, 7, 20, 4};
    for (int i = 0; i < 10; i++) {
        Buku *ptr = cariBukuLinear(semuaKode[i]);
        if (ptr != NULL) {
            insertKeBST(ptr);
        }
    }

    printf("Dataset dummy selesai dimuat (10 buku).\n");
}

int main() {
    int pilihan;
    do {
        printf("\n=== MENU PERPUSTAKAAN DIGITAL ===\n");
        printf("1. Tambah Buku\n");
        printf("2. Tampilkan Semua Buku\n");
        printf("3. Tampilkan Buku per Kategori\n");
        printf("4. Hapus Buku\n");
        printf("5. Cari Buku berdasarkan Kode (BST)\n");
        printf("6. Tampilkan Buku Terurut (BST Inorder)\n");
        printf("7. Ajukan Peminjaman (masuk antrean)\n");
        printf("8. Proses Antrean (layani peminjam berikutnya)\n");
        printf("9. Tampilkan Antrean\n");
        printf("10. Tampilkan Riwayat Transaksi\n");
        printf("11. Undo Transaksi Terakhir\n");
        printf("12. Load Dataset Dummy (10 buku)\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilihan);
        getchar();

        if (pilihan == 1) {
            int kode, stok;
            char judul[100], penulis[50], kategori[30];
            printf("Kode buku : "); scanf("%d", &kode); getchar();
            printf("Judul     : "); bacaBaris(judul, sizeof(judul));
            printf("Penulis   : "); bacaBaris(penulis, sizeof(penulis));
            printf("Kategori  : "); bacaBaris(kategori, sizeof(kategori));
            printf("Stok      : "); scanf("%d", &stok); getchar();
            tambahBuku(kode, judul, penulis, kategori, stok);

            /* Setelah masuk linked list, cari pointer node-nya lalu
             * masukkan pointer yang SAMA ke BST. Kalau tambahBuku
             * tadi gagal (kode duplikat), fungsi ini tetap nemu node
             * yang SUDAH ADA - insertKeBST otomatis skip karena kode
             * sudah ada di BST (lihat komentar di bst.c). Jadi aman
             * dipanggil tanpa perlu cek status sukses/gagal di sini. */
            Buku *ptrBaru = cariBukuLinear(kode);
            if (ptrBaru != NULL) {
                insertKeBST(ptrBaru);
            }
        } else if (pilihan == 2) {
            tampilkanSemuaBuku();
        } else if (pilihan == 3) {
            char kategori[30];
            printf("Masukkan kategori: ");
            bacaBaris(kategori, sizeof(kategori));
            tampilkanByKategori(kategori);
        } else if (pilihan == 4) {
            int kode;
            printf("Kode buku yang dihapus: ");
            scanf("%d", &kode); getchar();
            hapusBuku(kode);
            /* CATATAN PENTING (bukan disembunyikan, sengaja ditulis
             * di sini): node yang di-hapusBuku() sudah di-free() di
             * linked list, TAPI BST masih punya pointer ke alamat
             * memori itu (jadi dangling pointer). Ini KETERBATASAN
             * YANG BELUM DISELESAIKAN di fase ini - kalau nanti coba
             * cari/tampilkan lewat BST buku yang sudah dihapus,
             * programnya bisa crash atau nampilin data sampah.
             * Ini harus ditulis di BAB V bagian Kendala/Saran
             * Pengembangan, bukan ditutupi seolah semua sempurna. */
        } else if (pilihan == 5) {
            int kode;
            printf("Masukkan kode buku yang dicari: ");
            scanf("%d", &kode); getchar();
            Buku *hasil = cariBukuBST(kode);
            if (hasil != NULL) {
                printf("%-6s | %-25s | %-20s | %-12s | %-4s | %s\n",
                       "Kode", "Judul", "Penulis", "Kategori", "Stok", "Status");
                cetakBuku(hasil);
            } else {
                printf("Buku dengan kode %d tidak ditemukan.\n", kode);
            }
        } else if (pilihan == 6) {
            tampilkanInorderBST();
        } else if (pilihan == 7) {
            /* AJUKAN PEMINJAMAN - masuk Queue dulu, BELUM mengurangi stok.
             * Stok baru berkurang saat transaksi benar-benar DIPROSES
             * di menu 8, bukan saat diajukan - supaya antrean bisa
             * menampung lebih banyak pengajuan daripada stok tersedia
             * (realistis: orang boleh antre walau belum tentu kebagian). */
            int kodeBuku;
            char nama[100], tglPinjam[11], tglKembali[11];
            printf("Kode buku yang dipinjam : "); scanf("%d", &kodeBuku); getchar();
            Buku *cekBuku = cariBukuLinear(kodeBuku);
            if (cekBuku == NULL) {
                printf("GAGAL: buku dengan kode %d tidak ditemukan.\n", kodeBuku);
            } else {
                printf("Nama peminjam           : ");
                bacaBaris(nama, sizeof(nama));
                printf("Tanggal pinjam (DD-MM-YYYY)  : ");
                bacaBaris(tglPinjam, sizeof(tglPinjam));
                printf("Tanggal kembali (DD-MM-YYYY) : ");
                bacaBaris(tglKembali, sizeof(tglKembali));
                enqueueTransaksi(nama, kodeBuku, tglPinjam, tglKembali);
            }
        } else if (pilihan == 8) {
            /* PROSES ANTREAN - ambil transaksi paling depan (FIFO).
             * Baru DI SINI stok benar-benar dicek dan dikurangi.
             * Kalau stok habis, transaksi DIBATALKAN (bukan dikembalikan
             * ke antrean) - ini keterbatasan yang harus ditulis jujur
             * di BAB V: sistem tidak punya mekanisme "tunggu sampai
             * tersedia lagi", peminjam harus mengajukan ulang. */
            Transaksi *t = dequeueTransaksi();
            if (t == NULL) {
                printf("Antrean kosong, tidak ada yang diproses.\n");
            } else {
                Buku *b = cariBukuLinear(t->kode_buku);
                if (b == NULL || b->stok <= 0) {
                    printf("GAGAL: buku kode %d tidak tersedia/stok habis. Transaksi id %d dibatalkan.\n",
                           t->kode_buku, t->id_transaksi);
                    free(t);
                } else {
                    updateStok(t->kode_buku, -1);
                    t->status_transaksi = 1;   /* DIPINJAM */
                    pushRiwayat(t);
                    printf("BERHASIL: transaksi id %d diproses. Buku '%s' dipinjamkan ke %s.\n",
                           t->id_transaksi, b->judul, t->nama_peminjam);
                }
            }
        } else if (pilihan == 9) {
            tampilkanAntrean();
        } else if (pilihan == 10) {
            tampilkanRiwayat();
        } else if (pilihan == 11) {
            /* UNDO - LIFO: yang dibatalkan SELALU transaksi paling
             * terakhir diproses, tidak bisa pilih transaksi id
             * tertentu. Ini konsisten dengan prinsip Stack di BAB II,
             * bukan bug, tapi keterbatasan desain yang harus dijelaskan
             * kalau dosen tanya "kenapa gak bisa undo transaksi lama". */
            Transaksi *t = popRiwayat();
            if (t == NULL) {
                printf("Riwayat kosong, tidak ada yang bisa di-undo.\n");
            } else {
                if (t->status_transaksi == 1) {
                    updateStok(t->kode_buku, 1);   /* stok dikembalikan */
                }
                printf("UNDO: transaksi id %d (%s, kode buku %d) dibatalkan, stok dikembalikan.\n",
                       t->id_transaksi, t->nama_peminjam, t->kode_buku);
                free(t);
            }
        } else if (pilihan == 12) {
            muatDatasetDummy();
        } else if (pilihan != 0) {
            printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}