#include "materi.h"

/* Bandingkan tanggal: -1 jika a lebih lama, 0 sama, 1 jika a lebih baru. */
int bandingkan_tanggal(struct Tanggal a, struct Tanggal b) {
    if (a.tahun != b.tahun) {
        return a.tahun < b.tahun ? -1 : 1;
    }
    if (a.bulan != b.bulan) {
        return a.bulan < b.bulan ? -1 : 1;
    }
    if (a.hari != b.hari) {
        return a.hari < b.hari ? -1 : 1;
    }
    return 0;
}

/* 6. SEARCHING : linear search kata kunci di judul atau topik. */
void cari_materi(struct Materi data[], int jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[6] CARI MATERI");
    cetak_baris_kiri("Cari kata kunci pada judul atau topik.");
    cetak_garis();

    printf("\nKata kunci : ");
    char kunci[100];
    baca_teks(kunci, sizeof(kunci));

    if (kunci[0] == '\0') {
        printf("Kata kunci tidak boleh kosong.\n");
    } else {
        printf("\nHasil pencarian untuk '%s':\n", kunci);
        int ditemukan = 0;
        for (int i = 0; i < jml; i++) {
            if (mengandung_ci(data[i].judul, kunci) || mengandung_ci(data[i].topik, kunci)) {
                printf("  %d | %s | %s\n", data[i].id, data[i].judul, data[i].topik);
                ditemukan = 1;
            }
        }
        if (!ditemukan) {
            printf("  Tidak ditemukan.\n");
        }
    }

    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}

/* 7. SORT : (a) tanggal terbaru dulu, (b) judul A-Z.
   Diurutkan pada salinan, urutan asli (ID) tetap aman. */
void urutkan_materi(struct Materi data[], int jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[7] URUTKAN MATERI");
    cetak_baris_kiri("Urutkan sesuai pilihan. Asli (ID) tetap aman.");
    cetak_garis();

    if (jml == 0) {
        printf("\nBelum ada materi.\n");
    } else {
        struct Materi salinan[MAKS_MATERI];
        for (int i = 0; i < jml; i++) {
            salinan[i] = data[i];
        }

        printf("\n(a) Tanggal pembaruan terbaru dulu\n");
        printf("(b) Judul A-Z\n");
        printf("Pilihan   : ");
        char pilih[8];
        baca_teks(pilih, sizeof(pilih));

        int mode = 0;
        if (pilih[0] == 'a' || pilih[0] == 'A') {
            mode = 1;
        } else if (pilih[0] == 'b' || pilih[0] == 'B') {
            mode = 2;
        }

        if (mode == 0) {
            printf("Pilihan tidak valid.\n");
        } else {
            /* Bubble sort pada salinan. */
            for (int i = 0; i < jml - 1; i++) {
                for (int k = 0; k < jml - i - 1; k++) {
                    int pindah = 0;
                    if (mode == 1) {
                        if (bandingkan_tanggal(salinan[k].terakhirUpdate,
                                               salinan[k + 1].terakhirUpdate) < 0) {
                            pindah = 1;
                        }
                    } else {
                        if (bandingkan_teks_ci(salinan[k].judul, salinan[k + 1].judul) > 0) {
                            pindah = 1;
                        }
                    }
                    if (pindah) {
                        struct Materi tmp = salinan[k];
                        salinan[k] = salinan[k + 1];
                        salinan[k + 1] = tmp;
                    }
                }
            }

            printf("\nHasil pengurutan:\n");
            printf("ID  Judul                         Topik             Tgl Update\n");
            for (int i = 0; i < jml; i++) {
                char tgl[32];
                format_tanggal(salinan[i].terakhirUpdate, tgl, sizeof(tgl));
                char baris[200];
                snprintf(baris, sizeof(baris), "%-4d %-30.30s %-17.17s %s",
                         salinan[i].id, salinan[i].judul, salinan[i].topik, tgl);
                printf("%s\n", baris);
            }
        }
    }

    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}

/* 8. PEMELIHARAAN : tampilkan materi yang update-nya > 6 bulan sebelum hari ini. */
void tandai_kedaluwarsa(struct Materi data[], int jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[8] TANDAI KEDALUWARSA");

    struct Tanggal today;
    tanggal_hari_ini(&today);
    char tgl_now[32];
    format_tanggal(today, tgl_now, sizeof(tgl_now));
    char info[160];
    snprintf(info, sizeof(info), "Hari ini: %s  |  Kedaluwarsa jika update > 6 bulan lalu", tgl_now);
    cetak_baris_kiri(info);
    cetak_garis();

    int ada = 0;
    for (int i = 0; i < jml; i++) {
        if (lebih_dari_6_bulan(data[i].terakhirUpdate, today)) {
            char tgl[32];
            format_tanggal(data[i].terakhirUpdate, tgl, sizeof(tgl));
            char baris[200];
            snprintf(baris, sizeof(baris), "%d | %s | %s | KEDALUWARSA",
                     data[i].id, data[i].judul, tgl);
            cetak_baris_kiri(baris);
            ada = 1;
        }
    }
    if (!ada) {
        cetak_baris_kiri("Tidak ada materi kedaluwarsa.");
    }

    cetak_garis();
    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}
