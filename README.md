# Pengingat Tugas Kuliah Berdasarkan Deadline

**Nama:** Nur Adila Putri
**Kelas:** 1A MKB
**Mata kuliah:** Algoritma dan Pemrograman C (Tugas Akhir Individu)

## Ringkasan

**Masalah:** Info tugas sering dikirim lewat grup chat. Chat yang terus masuk membuat info tugas tertimpa, dan sebagian orang tidak membaca seluruh isi grup. Akibatnya tugas baru disadari saat deadline sudah dekat.

**Calon pengguna:** Mahasiswa yang menerima info tugas dari banyak grup kelas dan dosen.

**Solusi:** Program C di terminal untuk mencatat tugas, mengurutkannya dari deadline terdekat, mencari tugas berdasarkan tanggal deadline, dan membuat rekap prioritas (terlewat, mendesak, segera, santai).

**Batasan:** Maksimal 20 tugas, data tidak disimpan ke file, tanggal hari ini diketik manual, tahun hanya 2026 sampai 2035, dan tidak ada notifikasi otomatis.

## Daftar fitur

1. Tambah tugas (nama, mata kuliah, deadline)
2. Tampilkan semua tugas
3. Urutkan berdasarkan deadline
4. Cari tugas berdasarkan tanggal deadline
5. Rekap prioritas berdasarkan sisa hari
6. Tandai tugas selesai
7. Muat 5 data contoh
0. Keluar

## Pemetaan konsep

Seluruh kode ada di satu berkas: `src/main.c`.

| Konsep / fitur | Lokasi (fungsi / struct di `src/main.c`) |
|----------------|------------------------------------------|
| Array of struct | `struct Tugas` dan array `daftar[MAKS]` di `main` |
| Fungsi buatan sendiri (12 fungsi) | `bersihkanBuffer`, `cekJumlahHari`, `buatKunciTanggal`, `hitungTotalHari`, `inputTanggal`, `tambahTugas`, `tampilTugas`, `urutkanDeadline`, `cariDeadline`, `rekapPrioritas`, `tandaiSelesai`, `muatDataContoh` |
| Sorting (Insertion Sort) | `urutkanDeadline` |
| Searching (Binary Search) | `cariDeadline` |
| Pengolahan data (rekap prioritas) | `rekapPrioritas`, dibantu `hitungTotalHari` |
| Validasi (menu, tanggal, kapasitas, data kosong) | `main`, `inputTanggal`, `cekJumlahHari`, `tambahTugas`, `tandaiSelesai` |
| Menu berulang | `do-while` dan `switch` di `main` |

## Lingkungan dan cara menjalankan

- **Compiler:** GCC (MinGW) di Windows, diuji lewat VS Code dan terminal. Versi: `[isi hasil perintah gcc --version]`
- **Kompilasi:**

```
gcc src/main.c -o tugas
```

- **Menjalankan:**

```
./tugas        (Linux / macOS / Git Bash)
tugas.exe      (Windows CMD / PowerShell)
```

## Contoh penggunaan

1. Pilih menu `7` untuk memuat 5 data contoh.
2. Pilih menu `3` untuk mengurutkan dari deadline terdekat.
3. Pilih menu `4`, lalu ketik `09-12-2026` untuk mencari tugas di tanggal itu (ditemukan 2 tugas).
4. Pilih menu `5`, lalu ketik `04-12-2026` sebagai tanggal hari ini.

Contoh hasil rekap prioritas:

```
Nama Tugas             Mata Kuliah    Deadline    Sisa Hari   Prioritas
---------------------------------------------------------------------------
Soal Latihan           Kalkulus       02-12-2026  Lewat       TERLEWAT
Makalah                B. Indonesia   05-12-2026  1  hari     MENDESAK
Proyek Akhir           Alprog C       09-12-2026  5  hari     SEGERA
Laporan Praktikum      Fisika         12-12-2026  8  hari     SANTAI

Ringkasan: 1 terlewat, 1 mendesak, 1 segera, 1 santai.
```

## Dokumen

- [Usulan masalah](docs/usulan-masalah.md)
- [Rancangan](docs/rancangan.md)
- [Laporan akhir](docs/laporan.md)
- [Pengujian](docs/pengujian.md)
- [Catatan proses](docs/catatan-proses.md)
- [Pernyataan penggunaan AI](docs/penggunaan-ai.md)

## Video presentasi

https://youtu.be/F3pxB_gJyNY?si=7txo7yMS19P11wPp

## Keterbatasan program dan sumber

- Data hilang setelah program ditutup.
- Tanggal hari ini harus diketik manual pada menu rekap.
- Tahun yang diterima hanya 2026 sampai 2035.
- Program hanya memakai pustaka standar C (`stdio.h`, `string.h`). Algoritma sorting dan searching ditulis sendiri tanpa fungsi siap pakai seperti `qsort` atau `bsearch`.
- Sumber belajar lain dan bantuan AI dijelaskan di [penggunaan-ai.md](docs/penggunaan-ai.md).
