# Pengujian

**Nama:** Nur Adila Putri
**Kelas:** 1A MKB

Program dikompilasi dengan GCC memakai `gcc src/main.c -o tugas`, lalu dijalankan di terminal. Data contoh yang dipakai adalah 5 data dari menu 7.

## Tabel kasus uji

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|----|------------------|------------------|--------------|--------|---------|
| 1 | Program baru dibuka, pilih menu 2 | Muncul pesan belum ada data | "Belum ada data tugas yang tersimpan." | Berhasil | Kondisi belum ada data |
| 2 | Pilih menu 7, lalu menu 2 | 5 data contoh tampil | 5 tugas tampil dengan urutan acak (12, 5, 2, 9, 9 Desember) | Berhasil | Alur normal |
| 3 | Menu 7, menu 4, cari 09-12-2026 | Tugas pada tanggal itu ditemukan | Muncul 2 tugas: Proyek Akhir dan Presentasi | Berhasil | Ada 2 tugas di tanggal yang sama |
| 4 | Menu 7, menu 4, cari 20-12-2026 | Pesan tidak ditemukan | "Tidak ada tugas dengan deadline 20-12-2026." | Berhasil | Pencarian tidak ditemukan |
| 5 | Menu 7, menu 3, lalu menu 2 | Tugas urut dari deadline terdekat | Urut: 02, 05, 09, 09, 12 Desember 2026 | Berhasil | Pengurutan data yang belum teratur |
| 6 | Di menu ketik `abc`, lalu `99` | Input ditolak | `abc`: "Input tidak valid!". `99`: "Pilihan tidak tersedia." | Berhasil | Validasi menu |
| 7 | Tambah tugas dengan tanggal 31-02-2027, lalu 28-02-2027 | 31-02-2027 ditolak, 28-02-2027 diterima | 31-02-2027 ditolak, 28-02-2027 tersimpan | Berhasil | Validasi tanggal dan tahun kabisat |
| 8 | Menu 7, menu 5, tanggal hari ini 30-11-2026 | Tugas terkelompok sesuai sisa hari | Soal Latihan 2 hari MENDESAK, Makalah 5 hari SEGERA, Proyek Akhir 9 hari SANTAI, Laporan Praktikum 12 hari SANTAI. Presentasi tidak muncul karena sudah selesai | Berhasil | Rekap prioritas |
| 9 | Menu 7, menu 6, pilih nomor 1. Ulangi nomor 1, lalu nomor 99 | Status berubah, lalu ada pesan untuk yang sudah selesai dan nomor tidak ada | Nomor 1 jadi Selesai. Ulang nomor 1: "Tugas tersebut memang sudah selesai." Nomor 99: "Nomor tugas tidak ditemukan." | Berhasil | Tandai selesai dan validasinya |
| 10 | Cari tanggal dengan input `9-12`, `32-13-2026`, `01-01-2040` | Semua ditolak lalu diminta ulang | `9-12`: "Format salah!". `32-13-2026` dan `01-01-2040`: "Bulan harus 1-12 dan tahun harus 2026-2035!" | Berhasil | Validasi format tanggal |
| 11 | Tambah tugas sampai ke-21 | Tugas ke-21 ditolak | "Maaf, penyimpanan tugas sudah penuh (maksimal 20 tugas)." Tugas ke-20 tersimpan | Berhasil | Kapasitas penuh |
| 12 | Tambah 1 tugas dengan tanggal 09-12-2026 | Tugas tersimpan di daftar | "Data tugas berhasil disimpan!" dan muncul di menu 2 | Berhasil | Alur normal tambah tugas |
| 13 | Menu 7, menu 5, tanggal hari ini 04-12-2026 | Keempat kategori prioritas muncul | Soal Latihan TERLEWAT, Makalah 1 hari MENDESAK, Proyek Akhir 5 hari SEGERA, Laporan Praktikum 8 hari SANTAI. Ringkasan: 1 terlewat, 1 mendesak, 1 segera, 1 santai | Berhasil | Menguji kategori TERLEWAT |
| 14 | Program baru dibuka, pilih menu 3, 4, lalu 5 | Pesan data kosong pada tiap menu | Menu 3: "Belum ada data tugas untuk diurutkan." Menu 4: "Belum ada data tugas yang bisa dicari." Menu 5: "Belum ada data tugas." | Berhasil | Data kosong pada sorting, searching, rekap |
