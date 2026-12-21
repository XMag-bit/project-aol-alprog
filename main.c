#include "materi.h"

/* Definisi variabel global (array statis + jumlah). */
struct Materi daftar[MAKS_MATERI];
int jumlah = 0;
/* Penghitung sesi (berubah saat tambah/ubah/hapus) dan waktu mulai untuk SESI. */
int sesi_tambah = 0;
int sesi_ubah = 0;
int sesi_hapus = 0;
time_t g_mulai = 0;

/* Cetak n spasi. */
static void cetak_spasi(int n) {
    for (int i = 0; i < n; i++) {
        putchar(' ');
    }
}

/* Bersihkan layar terminal (Windows cls, Linux/macOS clear). */
void bersihkan_layar(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Cetak baris kosong untuk margin atas supaya frame berada di tengah. */
void cetak_margin_atas(void) {
    for (int i = 0; i < MARGIN_ATAS; i++) {
        putchar('\n');
    }
}

/* Garis horizontal atas/bawah frame: + - ... - + */
void cetak_garis(void) {
    cetak_spasi(MARGIN_KIRI);
    putchar('+');
    for (int i = 0; i < LEBAR_FRAME - 2; i++) {
        putchar('-');
    }
    putchar('+');
    putchar('\n');
}

/* Baris isi rata kiri di dalam frame: | teks ........... | */
void cetak_baris_kiri(const char *teks) {
    cetak_spasi(MARGIN_KIRI);
    putchar('|');
    int len = (int)strlen(teks);
    int lebar = LEBAR_FRAME - 2;
    int tampil = len < lebar ? len : lebar;
    for (int i = 0; i < tampil; i++) {
        putchar(teks[i]);
    }
    for (int i = tampil; i < lebar; i++) {
        putchar(' ');
    }
    putchar('|');
    putchar('\n');
}

/* Baris judul di tengah frame. */
void cetak_baris_tengah(const char *teks) {
    cetak_spasi(MARGIN_KIRI);
    putchar('|');
    int len = (int)strlen(teks);
    int lebar = LEBAR_FRAME - 2;
    int tampil = len < lebar ? len : lebar;
    int sisa = lebar - tampil;
    int kiri = sisa / 2;
    int kanan = sisa - kiri;
    for (int i = 0; i < kiri; i++) {
        putchar(' ');
    }
    for (int i = 0; i < tampil; i++) {
        putchar(teks[i]);
    }
    for (int i = 0; i < kanan; i++) {
        putchar(' ');
    }
    putchar('|');
    putchar('\n');
}

/* Baris kosong di dalam frame: | ................... | */
void cetak_baris_kosong(void) {
    cetak_spasi(MARGIN_KIRI);
    putchar('|');
    for (int i = 0; i < LEBAR_FRAME - 2; i++) {
        putchar(' ');
    }
    putchar('|');
    putchar('\n');
}

/* Baca satu baris teks dengan fgets, lalu buang newline di akhir. */
void baca_teks(char *teks, int ukuran) {
    if (fgets(teks, ukuran, stdin) != NULL) {
        int len = (int)strlen(teks);
        if (len > 0 && teks[len - 1] == '\n') {
            teks[len - 1] = '\0';
        }
    }
}

/* Baca satu bilangan bulat dari baris teks. Kembali 1 jika berhasil. */
int baca_angka(int *nilai) {
    char buf[100];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
    return sscanf(buf, "%d", nilai) == 1;
}

/* Mengecek apakah teks mengandung karakter '|' (dilarang, pemisah file). */
int mengandung_pipe(const char *teks) {
    while (*teks != '\0') {
        if (*teks == '|') {
            return 1;
        }
        teks++;
    }
    return 0;
}

/* Ubah huruf besar A-Z menjadi kecil (tanpa ctype.h). */
char huruf_kecil(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + 32);
    }
    return c;
}

/* Pencarian substring tanpa membedakan huruf besar/kecil. */
int mengandung_ci(const char *teks, const char *kunci) {
    for (int i = 0; teks[i] != '\0'; i++) {
        int j;
        for (j = 0; kunci[j] != '\0'; j++) {
            if (huruf_kecil(teks[i + j]) != huruf_kecil(kunci[j])) {
                break;
            }
        }
        if (kunci[j] == '\0') {
            return 1;
        }
    }
    return 0;
}

/* Bandingkan dua teks tanpa membedakan huruf besar/kecil (mirip strcmp). */
int bandingkan_teks_ci(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        char ca = huruf_kecil(*a);
        char cb = huruf_kecil(*b);
        if (ca != cb) {
            return ca < cb ? -1 : 1;
        }
        a++;
        b++;
    }
    if (*a == '\0' && *b == '\0') {
        return 0;
    }
    return *a == '\0' ? -1 : 1;
}

/* ---------- Menu utama: tata letak dua kolom seperti desain ---------- */

/* Baris isi kotak selebar 'lebar', contoh: "| teks      |" */
static void buat_isi(char *out, int lebar, const char *teks) {
    snprintf(out, lebar + 1, "| %-*.*s |", lebar - 4, lebar - 4, teks);
}

/* Baris label di kiri dan nilai di kanan, contoh: "STATUS      ONLINE" */
static void buat_kv(char *out, int lebar, const char *label, const char *nilai) {
    char teks[128];
    int panjang_nilai = (int)strlen(nilai);

    snprintf(teks, sizeof(teks), "%-*s%*s", (lebar - 4) - panjang_nilai, label,
             panjang_nilai, nilai);
    buat_isi(out, lebar, teks);
}

/* Garis atas kotak yang ada judulnya, contoh: "+- MAIN MENU ------+" */
static void buat_judul(char *out, int lebar, const char *judul) {
    int n = snprintf(out, lebar + 1, "+- %s ", judul);

    for (int i = n; i < lebar - 1; i++) {
        out[i] = '-';
    }
    out[lebar - 1] = '+';
    out[lebar] = '\0';
}

/* Garis pemisah kotak, contoh: "+------+" */
static void buat_pemisah(char *out, int lebar) {
    out[0] = '+';
    for (int i = 1; i < lebar - 1; i++) {
        out[i] = '-';
    }
    out[lebar - 1] = '+';
    out[lebar] = '\0';
}

/* Judul kategori di dalam kotak, contoh: "MATERI ----------" */
static void buat_kategori(char *out, const char *nama) {
    char teks[100];
    int n = snprintf(teks, sizeof(teks), "%s ", nama);

    for (int i = n; i < 57; i++) {
        teks[i] = '-';
    }
    teks[57] = '\0';
    buat_isi(out, 61, teks);
}

/* Satu baris menu, contoh: "> [1] Tambah materi  ...  ADD" */
static void buat_item(char *out, const char *tanda, int nomor,
                      const char *label, const char *desc, const char *tag) {
    char teks[100];

    snprintf(teks, sizeof(teks), "%s[%d] %-19s %-22s %6s",
             tanda, nomor, label, desc, tag);
    buat_isi(out, 61, teks);
}

/* Menampilkan menu utama: panel kiri berisi menu, panel kanan berisi status */
void tampilkan_menu_utama(void) {
    char kiri[27][64];      /* isi panel kiri, lebar 61 */
    char kanan[27][64];     /* isi panel kanan, lebar 32 */
    char teks[128], kontrol[128], bawah[128];
    char nilai[32], sesi[32];
    long detik;
    int topik_unik = 0;

    /* hitung jumlah topik yang berbeda */
    for (int i = 0; i < jumlah; i++) {
        int sama = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(daftar[i].topik, daftar[j].topik) == 0) {
                sama = 1;
            }
        }
        if (!sama) {
            topik_unik++;
        }
    }

    /* kosongkan dulu semua baris */
    for (int i = 0; i < 27; i++) {
        kiri[i][0] = '\0';
        kanan[i][0] = '\0';
    }

    /* ---- panel kiri: MAIN MENU ---- */
    buat_judul(kiri[0], 61, "MAIN MENU");
    buat_isi(kiri[1], 61, "  Ketik nomor 1-9 lalu tekan ENTER");
    buat_pemisah(kiri[2], 61);
    buat_kategori(kiri[3], "MATERI");
    buat_item(kiri[4], "> ", 1, "Tambah materi", "Tambah materi baru", "ADD");
    buat_item(kiri[5], "  ", 2, "Lihat semua materi", "Tampilkan semua", "LIST");
    buat_item(kiri[6], "  ", 3, "Lihat detail materi", "Rincian satu materi", "VIEW");
    buat_item(kiri[7], "  ", 4, "Ubah materi", "Perbarui data materi", "EDIT");
    buat_item(kiri[8], "  ", 5, "Hapus materi", "Hapus dari daftar", "DEL");
    buat_isi(kiri[9], 61, "");
    buat_kategori(kiri[10], "PENCARIAN & PENGURUTAN");
    buat_item(kiri[11], "  ", 6, "Cari materi", "Cari judul atau topik", "FIND");
    buat_item(kiri[12], "  ", 7, "Urutkan materi", "Atur urutan tampilan", "SORT");
    buat_isi(kiri[13], 61, "");
    buat_kategori(kiri[14], "PEMELIHARAAN");
    buat_item(kiri[15], "  ", 8, "Cek kedaluwarsa", "Tandai materi usang", "CHECK");
    buat_isi(kiri[16], 61, "");
    buat_kategori(kiri[17], "SISTEM");
    buat_item(kiri[18], "  ", 9, "Keluar", "Simpan data & tutup", ".TXT");
    buat_pemisah(kiri[19], 61);
    /* kiri[20] dibiarkan kosong (di luar kotak) */
    buat_judul(kiri[21], 61, "TIPS");
    buat_isi(kiri[22], 61, "  TIP   Tambahkan materi dulu sebelum mencari");
    buat_isi(kiri[23], 61, "  KEYS  Ketik nomor menu lalu ENTER");
    buat_isi(kiri[24], 61, "  DATA  Auto-save ke materi.txt");
    buat_isi(kiri[25], 61, "  NOTE  Karakter '|' tidak diizinkan");
    buat_pemisah(kiri[26], 61);

    /* ---- panel kanan: REPOSITORY dan LIVE SESSION ---- */
    buat_judul(kanan[0], 32, "REPOSITORY");
    buat_kv(kanan[1], 32, "STATUS", "ONLINE");
    snprintf(nilai, sizeof(nilai), "%d materi", jumlah);
    buat_kv(kanan[2], 32, "TOTAL", nilai);
    snprintf(nilai, sizeof(nilai), "%d topik", topik_unik);
    buat_kv(kanan[3], 32, "TOPIK", nilai);
    buat_kv(kanan[4], 32, "FILE", NAMA_FILE);
    buat_pemisah(kanan[5], 32);
    /* kanan[6] dibiarkan kosong */
    buat_judul(kanan[7], 32, "LIVE SESSION");
    detik = (long)difftime(time(NULL), g_mulai);
    snprintf(sesi, sizeof(sesi), "%02ld:%02ld:%02ld",
             detik / 3600, (detik / 60) % 60, detik % 60);
    buat_kv(kanan[8], 32, "SESI", sesi);
    snprintf(nilai, sizeof(nilai), "%d", sesi_tambah);
    buat_kv(kanan[9], 32, "DITAMBAH", nilai);
    snprintf(nilai, sizeof(nilai), "%d", sesi_ubah);
    buat_kv(kanan[10], 32, "DIUBAH", nilai);
    snprintf(nilai, sizeof(nilai), "%d", sesi_hapus);
    buat_kv(kanan[11], 32, "DIHAPUS", nilai);
    buat_pemisah(kanan[12], 32);

    /* ---- cetak frame ---- */
    const char *judul_app = "LEARNING MATERIAL REPOSITORY SYSTEM";
    const char *label_kanan = "MENU UTAMA";
    int celah = (LEBAR_FRAME - 4) - (int)strlen(judul_app) - (int)strlen(label_kanan);

    cetak_margin_atas();
    cetak_garis();
    snprintf(teks, sizeof(teks), " %s%*s%s ", judul_app, celah, "", label_kanan);
    cetak_baris_kiri(teks);
    cetak_garis();

    for (int i = 0; i < 27; i++) {
        cetak_spasi(MARGIN_KIRI);
        printf("| %-61s  %-32s  |\n", kiri[i], kanan[i]);
    }

    cetak_garis();
    buat_judul(kontrol, LEBAR_FRAME - 4, "KONTROL");
    cetak_spasi(MARGIN_KIRI);
    printf("| %s |\n", kontrol);
    buat_isi(kontrol, LEBAR_FRAME - 4, "1-9  PILIH MENU   -   q  KELUAR");
    cetak_spasi(MARGIN_KIRI);
    printf("| %s |\n", kontrol);
    buat_pemisah(bawah, LEBAR_FRAME - 4);
    cetak_spasi(MARGIN_KIRI);
    printf("| %s |\n", bawah);
    cetak_garis();
}

int main(void) {
    muat_data(daftar, &jumlah);
    g_mulai = time(NULL);   /* catat waktu mulai untuk SESI */

    int pilihan = 0;
    while (pilihan != 9) {
        bersihkan_layar();
        tampilkan_menu_utama();

        printf("\nPilih menu [1-9]: ");
        if (!baca_angka(&pilihan)) {
            pilihan = 0;
        }
        if (pilihan < 1 || pilihan > 9) {
            printf("Pilihan tidak valid. Masukkan angka 1-9.\n");
            printf("Tekan ENTER untuk lanjut...");
            char tunda[2];
            baca_teks(tunda, sizeof(tunda));
            continue;
        }

        switch (pilihan) {
            case 1:
                tambah_materi(daftar, &jumlah);
                break;
            case 2:
                lihat_semua(daftar, jumlah);
                break;
            case 3:
                lihat_detail(daftar, jumlah);
                break;
            case 4:
                ubah_materi(daftar, jumlah);
                break;
            case 5:
                hapus_materi(daftar, &jumlah);
                break;
            case 6:
                cari_materi(daftar, jumlah);
                break;
            case 7:
                urutkan_materi(daftar, jumlah);
                break;
            case 8:
                tandai_kedaluwarsa(daftar, jumlah);
                break;
            case 9:
                simpan_data(daftar, jumlah);
                printf("\nData disimpan ke %s. Program ditutup.\n", NAMA_FILE);
                break;
        }
    }

    return 0;
}
