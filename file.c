#include "materi.h"

/* Muat data dari materi.txt saat program dimulai.
   Baris rusak dilewati agar program tidak crash. */
void muat_data(struct Materi data[], int *jml) {
    FILE *f = fopen(NAMA_FILE, "r");
    if (f == NULL) {
        /* File belum ada, mulai dengan data kosong. */
        *jml = 0;
        return;
    }

    char baris[1024];
    *jml = 0;
    while (fgets(baris, sizeof(baris), f) != NULL) {
        if (*jml >= MAKS_MATERI) {
            break;
        }

        struct Materi m;
        int id = 0, th = 0, bl = 0, hr = 0;
        char judul[100], topik[50], isi[300], sumber[150];

        int n = sscanf(baris, "%d|%99[^|]|%49[^|]|%299[^|]|%149[^|]|%d-%d-%d",
                       &id, judul, topik, isi, sumber, &th, &bl, &hr);

        if (n != 8) {
            /* Baris rusak, dilewati. */
            continue;
        }

        m.id = id;
        strncpy(m.judul, judul, sizeof(m.judul) - 1);
        m.judul[sizeof(m.judul) - 1] = '\0';
        strncpy(m.topik, topik, sizeof(m.topik) - 1);
        m.topik[sizeof(m.topik) - 1] = '\0';
        strncpy(m.isi, isi, sizeof(m.isi) - 1);
        m.isi[sizeof(m.isi) - 1] = '\0';
        strncpy(m.sumber, sumber, sizeof(m.sumber) - 1);
        m.sumber[sizeof(m.sumber) - 1] = '\0';

        m.terakhirUpdate.tahun = th;
        m.terakhirUpdate.bulan = bl;
        m.terakhirUpdate.hari = hr;

        data[*jml] = m;
        (*jml)++;
    }

    fclose(f);
}

/* Simpan semua data ke materi.txt (satu materi per baris). */
void simpan_data(struct Materi data[], int jml) {
    FILE *f = fopen(NAMA_FILE, "w");
    if (f == NULL) {
        printf("Gagal menyimpan file %s.\n", NAMA_FILE);
        return;
    }

    for (int i = 0; i < jml; i++) {
        fprintf(f, "%d|%s|%s|%s|%s|%04d-%02d-%02d\n",
                data[i].id,
                data[i].judul,
                data[i].topik,
                data[i].isi,
                data[i].sumber,
                data[i].terakhirUpdate.tahun,
                data[i].terakhirUpdate.bulan,
                data[i].terakhirUpdate.hari);
    }

    fclose(f);
}
