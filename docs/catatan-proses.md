# Catatan Proses

**Nama:** Nur Adila Putri(2402916)
**Kelas:**1A MKB

## Memilih topik (usulan masalah)

**Tanggal / tahap:** 29 November 2026, tahap usulan masalah

**Pekerjaan:** Membaca panduan tugas akhir dan mencari masalah yang benar-benar saya alami. Saya memilih manajemen tugas dan deadline kuliah karena info tugas di grup kelas sering tertimpa chat lain.

**Kendala / keputusan:** Awalnya saya bingung topik apa yang sederhana tapi relate dan dibutuhka,dan saya juga bingung harus memakai algoritma sorting apa yang yang saya gunakan,dan fitur fitur apa yang harus ada di aplikasi yang saya buat.setelah saya nayri tau lebih dalam akhinya saya memakai algoritma sorting dan searching. Saya memutuskan memilih prioritas berdasarkan deadline, karena sorting dipakai untuk mengurutkan tanggal dan searching dipakai untuk mencari tugas di tanggal tertentu.

**Perubahan:** Saya menentukan data yang disimpan: nama tugas, mata kuliah, deadline, dan status selesai. Algoritma yang saya pilih Insertion Sort dan Binary Search.

## Entri 2: Rancangan dan kode awal
**Tanggal / tahap:** 30 November 2026, tahap rancangan dan progres
**Pekerjaan:** Menyusun struct `Tugas`, daftar fungsi, dan pseudocode. Setelah itu saya menulis kode awal yang baru punya menu tambah tugas, tampil tugas, dan muat data contoh.
**Kendala / keputusan:** Saat pertama kali dikompilasi di VS Code muncul error `file format not recognized; treating as linker script`. Ternyata file yang saya kompilasi bernama `c` tanpa `.c`, jadi GCC tidak mengenalinya sebagai kode C.
**Perubahan:** Saya membuat folder proyek dan menyimpan file dengan nama `src/main.c`. Setelah itu kompilasi berhasil.


## Entri 3: Memperbaiki validasi tanggal
**Tanggal / tahap:** 1 Desember 2026, tahap pengerjaan
**Pekerjaan:** Mencoba kode awal dengan memasukkan data tugas dan tanggal yang salah.
**Kendala / keputusan:** Tanggal 31 Februari ternyata masih diterima, karena batas hari selalu 1 sampai 31 untuk semua bulan. Saya memutuskan membuat fungsi yang tahu jumlah hari tiap bulan, termasuk Februari di tahun kabisat.
**Perubahan:** Dibuat fungsi `cekJumlahHari`, lalu dipakai di `inputTanggal` untuk memeriksa hari.

Cuplikan sebelum:
```c
t.hari = bacaAngka(1, 31);
```

Cuplikan sesudah:
```c
batasHari = cekJumlahHari(b, t);
if (h >= 1 && h <= batasHari) {
    // tanggal diterima
}
```

## 4: Pengujian dan dokumen

**Tanggal / tahap:** 2-4 Desember 2026, tahap hasil akhir
**Pekerjaan:** Menjalankan program final untuk 12 kasus uji, lalu mencatat hasilnya di `pengujian.md`. Setelah itu saya menyiapkan README dan dokumen lainnya.
