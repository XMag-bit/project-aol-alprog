#ifndef MATERI_H
#define MATERI_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAKS_MATERI   100
#define LEBAR_FRAME   100
#define TINGGI_FRAME  35
#define LEBAR_TERMINAL 120
#define TINGGI_TERMINAL 40
#define NAMA_FILE     "materi.txt"

/* Margin supaya frame berada di tengah layar. Jika negatif, pakai 0. */
#if LEBAR_TERMINAL >= LEBAR_FRAME
    #define MARGIN_KIRI  ((LEBAR_TERMINAL - LEBAR_FRAME) / 2)
#else
    #define MARGIN_KIRI  0
#endif

#if TINGGI_TERMINAL >= TINGGI_FRAME
    #define MARGIN_ATAS  ((TINGGI_TERMINAL - TINGGI_FRAME) / 2)
#else
    #define MARGIN_ATAS  0
#endif

struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct Materi {
    int id;
    char judul[100];
    char topik[50];
    char isi[300];
    char sumber[150];
    struct Tanggal terakhirUpdate;
};

/* Array statis dan jumlah data terdefinisi di main.c. */
extern struct Materi daftar[MAKS_MATERI];
extern int jumlah;
/* Penghitung sesi dan waktu mulai (didefinisikan di main.c) */
extern int sesi_tambah, sesi_ubah, sesi_hapus;
extern time_t g_mulai;

/* main.c : tampilan frame dan input */
void bersihkan_layar(void);
void cetak_margin_atas(void);
void cetak_garis(void);
void cetak_baris_kiri(const char *teks);
void cetak_baris_tengah(const char *teks);
void cetak_baris_kosong(void);
void baca_teks(char *teks, int ukuran);
int baca_angka(int *nilai);
int mengandung_pipe(const char *teks);
char huruf_kecil(char c);
int mengandung_ci(const char *teks, const char *kunci);
int bandingkan_teks_ci(const char *a, const char *b);

/* crud.c : data dan tanggal */
void tambah_materi(struct Materi data[], int *jml);
void lihat_semua(struct Materi data[], int jml);
void lihat_detail(struct Materi data[], int jml);
void ubah_materi(struct Materi data[], int jml);
void hapus_materi(struct Materi data[], int *jml);
void tanggal_hari_ini(struct Tanggal *tgl);
int tanggal_valid(int hari, int bulan, int tahun);
int lebih_dari_6_bulan(struct Tanggal tgl, struct Tanggal today);
int id_terbesar(struct Materi data[], int jml);
void format_tanggal(struct Tanggal tgl, char *buf, int ukuran);

/* file.c : berkas */
void muat_data(struct Materi data[], int *jml);
void simpan_data(struct Materi data[], int jml);

/* search_sort.c : pencarian, pengurutan, kedaluwarsa */
void cari_materi(struct Materi data[], int jml);
void urutkan_materi(struct Materi data[], int jml);
void tandai_kedaluwarsa(struct Materi data[], int jml);
int bandingkan_tanggal(struct Tanggal a, struct Tanggal b);

#endif
