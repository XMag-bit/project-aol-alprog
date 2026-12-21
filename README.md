# Learning Material Repository System

Tugas akhir pemrograman bahasa C. Sistem sederhana untuk menyimpan dan mencari materi pembelajaran yang mencatat sumber dan tanggal pembaruan, sehingga materi tidak easily outdated dan sumbernya jelas.

## Anggota Kelompok

| Nama | NIM | File yang Dikerjakan |
|------|-----|----------------------|
| Gavin Bryan Tirta | 3002745681 | `materi.h`, `main.c` |
| Rifky Chandra Putra Tiranda | 3002786126 | `crud.c` |
| Dimas Surya Darma | 3002855514 | `file.c` |
| Putri Lutfiana Devi | 2702284842 | `search_sort.c` |

## Cara Kerja Sistem

Program ini adalah aplikasi konsol (TUI) yang dikelola melalui menu angka. Semua data disimpan dalam array statis dan ditulis ke file teks `materi.txt` setiap kali ada perubahan.

### Struktur Data

Data utama disimpan dalam `struct Materi` yang berisi:
- `id` — nomor identifikasi materi, dibuat otomatis (ID terbesar + 1)
- `judul[100]` — judul materi
- `topik[50]` — topik atau kategori materi
- `isi[300]` — isi lengkap materi
- `sumber[150]` — sumber referensi materi
- `terakhirUpdate` — bertipe `struct Tanggal` (hari, bulan, tahun), ini adalah **struct di dalam struct**

Array statis `daftar[MAKS_MATERI]` menampung maksimal 100 materi, dan variabel `jumlah` mencatat berapa data yang sudah terisi.

### Alur Kerja Utama

1. **Saat program dimulai** — fungsi `muat_data` membaca `materi.txt`. Jika file belum ada, program tetap jalan dengan data kosong.
2. **Menu utama** — ditampilkan dalam kotak ASCII (karakter `+`, `-`, `|`) dengan 4 kategori:
   - **MATERI**: Tambah, Lihat semua, Lihat detail, Ubah, Hapus
   - **PENCARIAN & PENGURUTAN**: Cari, Urutkan
   - **PEMELIHARAAN**: Tandai kedaluwarsa
   - **SISTEM**: Keluar
3. **Setiap operasi selesai** — data otomatis disimpan kembali ke `materi.txt` (kecuali untuk fitur yang hanya membaca).

### Detail Fitur

| Menu | Fungsi | Keterangan |
|------|--------|------------|
| 1 | Tambah materi | Input judul, topik, isi, sumber, tanggal (DD-MM-YYYY). ID otomatis. |
| 2 | Lihat semua | Tampilkan tabel ID, JUDUL, TOPIK, TGL UPDATE. |
| 3 | Lihat detail | Tampilkan semua field + status kedaluwarsa (AKTIF / KEDALUWARSA). |
| 4 | Ubah materi | Pilih ID, ubah field yang diinginkan. ENTER kosong = tidak diubah. Tanggal jadi hari ini. |
| 5 | Hapus materi | Konfirmasi y/n, lalu elemen digeser ke kiri dan jumlah dikurangi. |
| 6 | Cari materi | Linear search pada judul atau topik, tidak beda huruf besar/kecil. |
| 7 | Urutkan materi | (a) Tanggal terbaru dulu, atau (b) Judul A-Z. Dipakai bubble sort pada salinan. |
| 8 | Tandai kedaluwarsa | Tampilkan materi yang update-nya lebih dari 6 bulan sebelum hari ini. |
| 9 | Keluar | Simpan semua data ke `materi.txt` dan tutup program. |

### Format File `materi.txt`

Satu materi per baris, dipisahkan dengan karakter `|`:

```
id|judul|topik|isi|sumber|YYYY-MM-DD
```

Contoh:
```
1|Dasar Algoritma|Algoritma|Ini adalah isi materi algoritma|Sumber A|2026-09-15
2|Pengenalan Python|Pemrograman|Belajar python dari nol|Sumber B|2026-11-02
```

Karakter `|` **dilarang** dalam input teks karena digunakan sebagai pemisah file. Baris yang rusak saat dibaca akan dilewati agar program tidak crash.

### Validasi Input

- Teks wajib diisi, tidak boleh kosong (kecuali saat ubah, ENTER kosong berarti tidak diubah).
- Tanggal harus format DD-MM-YYYY, bulan 1–12, hari sesuai bulan (termasuk tahun kabisat), dan tidak boleh lebih dari hari ini.
  - `30-02-2026` → ditolak
  - `29-02-2024` → diterima (tahun kabisat)
- Pilihan menu harus angka 1–9.
- ID yang tidak ditemukan akan menampilkan pesan, bukan menghentikan program.
- Jika kapasitas 100 sudah penuh, akan ditampilkan pesan peringatan.
- Semua input teks menggunakan `fgets`, lalu newline di akhir dibuang.

### Tampilan (TUI)

- Frame kotak ASCII lebar 72 kolom, tinggi 24 baris, berada di tengah layar.
- Konstanta `LEBAR_TERMINAL 80` dan `TINGGI_TERMINAL 30` bisa disesuaikan dengan ukuran terminal masing-masing.
- Margin dihitung otomatis: `(LEBAR_TERMINAL - LEBAR_FRAME) / 2` dan `(TINGGI_TERMINAL - TINGGI_FRAME) / 2`.
- Navigasi memakai nomor, bukan panah.
- Tidak ada panel kanan, field JENIS/TINGKAT, atau timer sesi.

## Cara Compile dan Jalankan

Di folder yang berisi 5 file sumber, jalankan:

```bash
gcc -Wall -Wextra -std=c99 main.c crud.c file.c search_sort.c -o materi
```

Jalankan program:

```bash
./materi        # Linux / macOS
.\materi.exe    # Windows
```

Pastikan `gcc` terinstal dan ada di PATH (misalnya MinGW-w64 di Windows).

## Pembagian Tugas dan Contoh Commit

| Anggota | File | Contoh Commit |
|---------|------|---------------|
| Gavin Bryan Tirta | `materi.h`, `main.c` | `feat: tambah struct, konstanta, frame menu, dan loop utama` |
| Rifky Chandra Putra Tiranda | `crud.c` | `feat: implementasi CRUD materi dan validasi input tanggal` |
| Dimas Surya Darma | `file.c` | `feat: baca dan simpan data ke materi.txt` |
| Putri Lutfiana Devi | `search_sort.c` | `fitur: pencarian linear, pengurutan, dan cek kedaluwarsa` |

## Keterbatasan

- Maksimal 100 materi karena array statis (`MAKS_MATERI 100`).
- Tidak menggunakan `malloc` atau `realloc`, semua alokasi memori statis.
- Hanya menggunakan header standar: `stdio.h`, `stdlib.h`, `string.h`, `time.h`.
