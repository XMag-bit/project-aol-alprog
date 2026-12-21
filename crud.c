#include "materi.h"

/* Baca field wajib (tidak boleh kosong, tidak boleh '|'). Kembali 1 jika valid. */
static int baca_wajib(char *buf, int ukuran, const char *nama) {
    printf("%s : ", nama);
    baca_teks(buf, ukuran);
    if (buf[0] == '\0') {
        printf("%s tidak boleh kosong.\n", nama);
        return 0;
    }
    if (mengandung_pipe(buf)) {
        printf("%s tidak boleh mengandung '|'.\n", nama);
        return 0;
    }
    return 1;
}

/* Mendapatkan tanggal hari ini dari sistem. */
void tanggal_hari_ini(struct Tanggal *tgl) {
    time_t sekarang = time(NULL);
    struct tm *waktu = localtime(&sekarang);
    if (waktu != NULL) {
        tgl->hari = waktu->tm_mday;
        tgl->bulan = waktu->tm_mon + 1;
        tgl->tahun = waktu->tm_year + 1900;
    } else {
        tgl->hari = 1;
        tgl->bulan = 1;
        tgl->tahun = 2000;
    }
}

int tahun_kabisat(int tahun) {
    return (tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0);
}

int hari_dalam_bulan(int bulan, int tahun) {
    static const int hari[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (bulan == 2 && tahun_kabisat(tahun)) {
        return 29;
    }
    return hari[bulan - 1];
}

/* Memeriksa tanggal valid dan tidak lebih dari hari ini. */
int tanggal_valid(int hari, int bulan, int tahun) {
    struct Tanggal now;
    tanggal_hari_ini(&now);
    if (tahun < 1 || bulan < 1 || bulan > 12) {
        return 0;
    }
    if (hari < 1 || hari > hari_dalam_bulan(bulan, tahun)) {
        return 0;
    }
    if (tahun > now.tahun) {
        return 0;
    }
    if (tahun == now.tahun && bulan > now.bulan) {
        return 0;
    }
    if (tahun == now.tahun && bulan == now.bulan && hari > now.hari) {
        return 0;
    }
    return 1;
}

/* Apakah tgl lebih dari 6 bulan sebelum today (kedaluwarsa). */
int lebih_dari_6_bulan(struct Tanggal tgl, struct Tanggal today) {
    int batas_tahun = today.tahun;
    int batas_bulan = today.bulan - 6;
    int batas_hari = today.hari;
    while (batas_bulan <= 0) {
        batas_bulan += 12;
        batas_tahun -= 1;
    }
    if (batas_hari > hari_dalam_bulan(batas_bulan, batas_tahun)) {
        batas_hari = hari_dalam_bulan(batas_bulan, batas_tahun);
    }
    if (tgl.tahun < batas_tahun) {
        return 1;
    }
    if (tgl.tahun == batas_tahun && tgl.bulan < batas_bulan) {
        return 1;
    }
    if (tgl.tahun == batas_tahun && tgl.bulan == batas_bulan && tgl.hari < batas_hari) {
        return 1;
    }
    return 0;
}

/* ID terbesar saat ini (untuk ID otomatis = maks + 1). */
int id_terbesar(struct Materi data[], int jml) {
    int maks = 0;
    for (int i = 0; i < jml; i++) {
        if (data[i].id > maks) {
            maks = data[i].id;
        }
    }
    return maks;
}

/* Format tanggal ke string YYYY-MM-DD. */
void format_tanggal(struct Tanggal tgl, char *buf, int ukuran) {
    snprintf(buf, ukuran, "%04d-%02d-%02d", tgl.tahun, tgl.bulan, tgl.hari);
}

/* 1. CREATE : tambah materi. */
void tambah_materi(struct Materi data[], int *jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[1] TAMBAH MATERI");
    cetak_baris_kiri("Isi semua field. Karakter '|' tidak diizinkan.");
    cetak_garis();

    if (*jml >= MAKS_MATERI) {
        printf("\nKapasitas penuh (100 materi). Tidak dapat menambah.\n");
    } else {
        struct Materi m;
        m.id = id_terbesar(data, *jml) + 1;

        printf("\nID otomatis : %d\n", m.id);

        while (!baca_wajib(m.judul, sizeof(m.judul), "Judul")) {}
        while (!baca_wajib(m.topik, sizeof(m.topik), "Topik")) {}
        while (!baca_wajib(m.isi, sizeof(m.isi), "Isi")) {}
        while (!baca_wajib(m.sumber, sizeof(m.sumber), "Sumber")) {}

        printf("Tgl update (DD-MM-YYYY): ");
        char tgl_buf[32];
        int h = 0, bl = 0, th = 0, valid = 0;
        while (!valid) {
            baca_teks(tgl_buf, sizeof(tgl_buf));
            if (sscanf(tgl_buf, "%d-%d-%d", &h, &bl, &th) == 3 && tanggal_valid(h, bl, th)) {
                m.terakhirUpdate.hari = h;
                m.terakhirUpdate.bulan = bl;
                m.terakhirUpdate.tahun = th;
                valid = 1;
            } else {
                printf("Tanggal tidak valid atau lebih dari hari ini. Coba lagi: ");
            }
        }

        data[*jml] = m;
        (*jml)++;
        simpan_data(data, *jml);
        printf("\nMateri berhasil ditambahkan.\n");
    }

    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}

/* 2. READ : lihat semua materi (tabel ID, JUDUL, TOPIK, TGL UPDATE). */
void lihat_semua(struct Materi data[], int jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[2] LIHAT SEMUA MATERI");
    cetak_garis();

    if (jml == 0) {
        cetak_baris_kiri("Belum ada materi tersimpan.");
    } else {
        cetak_baris_kiri("Daftar materi:");
        cetak_baris_kiri("ID  Judul                         Topik             Tgl Update");
        for (int i = 0; i < jml; i++) {
            char tgl[32];
            format_tanggal(data[i].terakhirUpdate, tgl, sizeof(tgl));
            char baris[200];
            snprintf(baris, sizeof(baris), "%-4d %-30.30s %-17.17s %s",
                     data[i].id, data[i].judul, data[i].topik, tgl);
            cetak_baris_kiri(baris);
        }
    }

    cetak_garis();
    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}

/* 3. READ : lihat detail satu materi. */
void lihat_detail(struct Materi data[], int jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[3] LIHAT DETAIL MATERI");
    cetak_baris_kiri("Masukkan ID materi yang ingin dilihat.");
    cetak_garis();

    printf("\nMasukkan ID : ");
    char buf[16];
    baca_teks(buf, sizeof(buf));
    int id;
    if (sscanf(buf, "%d", &id) != 1) {
        printf("ID tidak valid.\n");
    } else {
        int idx = -1;
        for (int i = 0; i < jml; i++) {
            if (data[i].id == id) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            printf("ID tidak ditemukan.\n");
        } else {
            struct Tanggal today;
            tanggal_hari_ini(&today);
            int expired = lebih_dari_6_bulan(data[idx].terakhirUpdate, today);
            char tgl[32];
            format_tanggal(data[idx].terakhirUpdate, tgl, sizeof(tgl));

            printf("\nDetail materi:\n");
            printf("ID          : %d\n", data[idx].id);
            printf("Judul       : %s\n", data[idx].judul);
            printf("Topik       : %s\n", data[idx].topik);
            printf("Isi         : %s\n", data[idx].isi);
            printf("Sumber      : %s\n", data[idx].sumber);
            printf("Tgl update  : %s\n", tgl);
            printf("Status      : %s\n", expired ? "KEDALUWARSA" : "AKTIF");
        }
    }

    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}

/* 4. UPDATE : ubah materi. ENTER kosong = tidak diubah, tgl jadi hari ini. */
void ubah_materi(struct Materi data[], int jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[4] UBAH MATERI");
    cetak_baris_kiri("Masukkan ID. ENTER kosong pada field = tidak diubah.");
    cetak_garis();

    printf("\nMasukkan ID : ");
    char buf[16];
    baca_teks(buf, sizeof(buf));
    int id;
    if (sscanf(buf, "%d", &id) != 1) {
        printf("ID tidak valid.\n");
    } else {
        int idx = -1;
        for (int i = 0; i < jml; i++) {
            if (data[i].id == id) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            printf("ID tidak ditemukan.\n");
        } else {
            struct Materi m = data[idx];
            char tgl_lama[32];
            format_tanggal(m.terakhirUpdate, tgl_lama, sizeof(tgl_lama));

            printf("\nData lama:\n");
            printf("Judul : %s\n", m.judul);
            printf("Topik : %s\n", m.topik);
            printf("Isi   : %s\n", m.isi);
            printf("Sumber: %s\n", m.sumber);
            printf("Tgl   : %s\n", tgl_lama);
            printf("\nMasukkan data baru (ENTER = tidak diubah):\n");

            char input[300];

            printf("Judul [%s] : ", m.judul);
            baca_teks(input, sizeof(input));
            while (input[0] != '\0' && mengandung_pipe(input)) {
                printf("Judul tidak boleh mengandung '|'.\n");
                printf("Judul [%s] : ", m.judul);
                baca_teks(input, sizeof(input));
            }
            if (input[0] != '\0') {
                strncpy(m.judul, input, sizeof(m.judul) - 1);
                m.judul[sizeof(m.judul) - 1] = '\0';
            }

            printf("Topik [%s] : ", m.topik);
            baca_teks(input, sizeof(input));
            while (input[0] != '\0' && mengandung_pipe(input)) {
                printf("Topik tidak boleh mengandung '|'.\n");
                printf("Topik [%s] : ", m.topik);
                baca_teks(input, sizeof(input));
            }
            if (input[0] != '\0') {
                strncpy(m.topik, input, sizeof(m.topik) - 1);
                m.topik[sizeof(m.topik) - 1] = '\0';
            }

            printf("Isi   [%s] : ", m.isi);
            baca_teks(input, sizeof(input));
            while (input[0] != '\0' && mengandung_pipe(input)) {
                printf("Isi tidak boleh mengandung '|'.\n");
                printf("Isi   [%s] : ", m.isi);
                baca_teks(input, sizeof(input));
            }
            if (input[0] != '\0') {
                strncpy(m.isi, input, sizeof(m.isi) - 1);
                m.isi[sizeof(m.isi) - 1] = '\0';
            }

            printf("Sumber [%s] : ", m.sumber);
            baca_teks(input, sizeof(input));
            while (input[0] != '\0' && mengandung_pipe(input)) {
                printf("Sumber tidak boleh mengandung '|'.\n");
                printf("Sumber [%s] : ", m.sumber);
                baca_teks(input, sizeof(input));
            }
            if (input[0] != '\0') {
                strncpy(m.sumber, input, sizeof(m.sumber) - 1);
                m.sumber[sizeof(m.sumber) - 1] = '\0';
            }

            tanggal_hari_ini(&m.terakhirUpdate);
            data[idx] = m;
            simpan_data(data, jml);
            printf("\nMateri berhasil diubah. Tanggal update diatur ke hari ini.\n");
        }
    }

    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}

/* 5. DELETE : hapus materi dengan konfirmasi y/n, geser elemen ke kiri. */
void hapus_materi(struct Materi data[], int *jml) {
    bersihkan_layar();
    cetak_margin_atas();
    cetak_garis();
    cetak_baris_tengah("[5] HAPUS MATERI");
    cetak_baris_kiri("Masukkan ID materi yang akan dihapus.");
    cetak_garis();

    printf("\nMasukkan ID : ");
    char buf[16];
    baca_teks(buf, sizeof(buf));
    int id;
    if (sscanf(buf, "%d", &id) != 1) {
        printf("ID tidak valid.\n");
    } else {
        int idx = -1;
        for (int i = 0; i < *jml; i++) {
            if (data[i].id == id) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            printf("ID tidak ditemukan.\n");
        } else {
            printf("\nData yang akan dihapus:\n");
            printf("ID    : %d\n", data[idx].id);
            printf("Judul : %s\n", data[idx].judul);
            printf("Topik : %s\n", data[idx].topik);
            printf("Sumber: %s\n", data[idx].sumber);
            char tgl[32];
            format_tanggal(data[idx].terakhirUpdate, tgl, sizeof(tgl));
            printf("Tgl   : %s\n", tgl);

            printf("Hapus (y/n)? ");
            char konf[8];
            baca_teks(konf, sizeof(konf));
            if (konf[0] == 'y' || konf[0] == 'Y') {
                for (int i = idx; i < *jml - 1; i++) {
                    data[i] = data[i + 1];
                }
                (*jml)--;
                simpan_data(data, *jml);
                printf("Materi berhasil dihapus.\n");
            } else {
                printf("Dibatalkan.\n");
            }
        }
    }

    printf("\nTekan ENTER untuk kembali...");
    char tunda[2];
    baca_teks(tunda, sizeof(tunda));
}
