# Laporan Akhir: Pengingat Tugas Kuliah Berdasarkan Deadline

Nama: Nur Adila Putri
Kelas: 1A MKB
Mata kuliah: Algoritma dan Pemrograman C (Tugas Akhir Individu)

---

## 1. Analisis Masalah

Sebagai mahasiswa, saya menerima info tugas dari banyak tempat. Ada grup kelas, grup mata kuliah, dan chat langsung dari dosen atau teman. Grup-grup ini hampir tidak pernah sepi, jadi pesan yang berisi info tugas cepat sekali tertimpa chat lain. Akhirnya info tugas tersebar di banyak grup dan tidak ada satu tempat yang merangkum semuanya.

Cara yang saya pakai selama ini cuma scroll chat ke atas atau bertanya ke teman. Cara ini memakan waktu dan belum tentu berhasil, apalagi kalau pesannya sudah terlalu jauh di atas. Tugas yang terlewat biasanya baru disadari ketika deadline sudah dekat.

Dari situ saya melihat bahwa masalahnya ada di pengelolaan info. Info tugas sebenarnya sudah ada, tetapi tidak terkumpul di satu daftar dan tidak ada yang mengurutkan mana yang paling dulu harus dikerjakan. Program yang saya buat mencoba menutup bagian ini.

## 2. Bukti Empathize

Bukti yang saya pakai adalah catatan pengalaman saya sendiri dan teman sekelas. Kami sama-sama sering ketinggalan info tugas di grup karena chat terus masuk, ditambah grup yang kami ikuti jumlahnya banyak. Ada yang baru sadar ada tugas ketika deadline tinggal sehari dua hari lagi. Ada juga yang akhirnya harus bertanya ulang ke teman yang kebetulan masih ingat. Pengalaman inilah yang membuat saya memilih topik ini.


## 3. Solusi dan Batasan

Solusinya adalah program terminal berbahasa C. Pengguna mencatat tugas satu kali (nama tugas, mata kuliah, dan tanggal deadline), kemudian program bisa:

1. mengurutkan tugas dari deadline terdekat,
2. mencari tugas pada tanggal deadline tertentu,
3. membuat rekap prioritas berdasarkan sisa hari,
4. menandai tugas yang sudah selesai.

Rekap prioritas menghitung selisih antara tanggal hari ini dan deadline, lalu mengelompokkan tugas yang belum selesai seperti pada tabel berikut.

| Sisa hari | Prioritas |
|-----------|-----------|
| Kurang dari 0 | TERLEWAT |
| 0 sampai 3 | MENDESAK |
| 4 sampai 7 | SEGERA |
| Lebih dari 7 | SANTAI |

Supaya proyeknya tetap realistis, ada beberapa hal yang tidak saya tangani:

- Kapasitas maksimal 20 tugas.
- Data tidak disimpan ke file, jadi hilang kalau program ditutup.
- Tanggal hari ini harus diketik manual, tidak diambil otomatis dari komputer.
- Tahun yang diterima hanya 2026 sampai 2035.
- Tidak ada notifikasi otomatis.
- Tidak ada fitur  hapus tugas.

## 4. Rancangan Data

Satu tugas disimpan dalam satu `struct Tugas`, dan seluruh tugas ditaruh di array `daftar[20]`. Variabel `jumlah` mencatat berapa slot yang sudah terisi.

```c
struct Tugas {
    char nama[50];
    char matkul[30];
    int hari;
    int bulan;
    int tahun;
    int selesai;   // 0 = belum selesai, 1 = sudah selesai
};

struct Tugas daftar[MAKS];   // MAKS = 20
```

Tanggal saya pecah jadi tiga integer (hari, bulan, tahun) supaya mudah divalidasi. Tapi untuk membandingkan dua tanggal, tiga angka itu agak merepotkan. Jadi setiap tanggal diubah menjadi satu angka kunci dengan rumus:

```
kunci = tahun * 10000 + bulan * 100 + hari
```

Contohnya 9 Desember 2026 menjadi 20261209. Tanggal yang lebih akhir selalu menghasilkan angka yang lebih besar, sehingga sorting dan searching cukup membandingkan satu angka saja.

Untuk menghitung sisa hari, saya pakai fungsi `hitungTotalHari` yang mengubah tanggal menjadi nomor hari sejak 1 Januari 2026. Sisa hari didapat dari selisih dua nomor hari tersebut.

## 5. Pembagian Fungsi

Program memakai 12 fungsi buatan sendiri di luar `main`. Masing-masing dibuat untuk satu tugas saja.

| No | Fungsi | Tanggung jawab |
|----|--------|----------------|
| 1 | `bersihkanBuffer` | membuang sisa enter di keyboard setelah `scanf` |
| 2 | `cekJumlahHari` | menghitung jumlah hari dalam satu bulan, termasuk tahun kabisat |
| 3 | `buatKunciTanggal` | mengubah tanggal menjadi satu angka kunci |
| 4 | `hitungTotalHari` | mengubah tanggal menjadi nomor hari untuk menghitung selisih |
| 5 | `inputTanggal` | membaca tanggal format DD-MM-YYYY dan memvalidasinya |
| 6 | `tambahTugas` | menambah tugas baru dan mengecek kapasitas |
| 7 | `tampilTugas` | menampilkan semua tugas |
| 8 | `urutkanDeadline` | mengurutkan tugas dengan Insertion Sort |
| 9 | `cariDeadline` | mencari tugas berdasarkan tanggal dengan Binary Search |
| 10 | `rekapPrioritas` | mengelompokkan tugas berdasarkan sisa hari |
| 11 | `tandaiSelesai` | mengubah status tugas menjadi selesai |
| 12 | `muatDataContoh` | mengisi 5 data contoh untuk demo |

`main` hanya menampilkan menu dan memanggil fungsi sesuai pilihan pengguna. Menunya berulang dengan `do-while` sampai pengguna memilih 0.

## 6. Algoritma

### 6.1 Insertion Sort (`urutkanDeadline`)

Program mengambil satu tugas, lalu membandingkan kuncinya dengan tugas-tugas di sebelah kirinya. Tugas yang deadline-nya lebih akhir digeser satu langkah ke kanan sampai ketemu posisi yang pas, kemudian tugas tadi disisipkan di situ. Langkah ini diulang mulai dari tugas kedua sampai tugas terakhir. Hasilnya, deadline paling dekat ada di paling atas.

Pseudocode singkatnya:

```
for i <- 1 to jumlah - 1
    temp <- daftar[i]
    j <- i - 1
    while j >= 0 dan kunci(daftar[j]) > kunci(temp)
        daftar[j+1] <- daftar[j]
        j <- j - 1
    daftar[j+1] <- temp
```

### 6.2 Binary Search (`cariDeadline`)

Program membandingkan tanggal yang dicari dengan tugas yang ada di tengah daftar. Kalau sama, pencarian selesai. Kalau tanggal tengah lebih kecil, pencarian pindah ke separuh kanan. Kalau lebih besar, pindah ke separuh kiri. Setiap langkah membuang separuh data.

Ada satu hal tambahan yang perlu ditangani. Beberapa tugas bisa punya deadline yang sama. Jadi setelah satu tugas ketemu, program mundur ke tugas pertama di tanggal itu, lalu menampilkan semua tugas yang tanggalnya sama sampai habis.

```
kiri <- 0, kanan <- jumlah - 1, ketemu <- -1
while kiri <= kanan dan ketemu = -1
    tengah <- (kiri + kanan) / 2
    if kunci(daftar[tengah]) = target then ketemu <- tengah
    else if kunci(daftar[tengah]) < target then kiri <- tengah + 1
    else kanan <- tengah - 1
```

### 6.3 Rekap prioritas (`rekapPrioritas`)

Fungsi ini mengurutkan data dulu, meminta tanggal hari ini, lalu melewati semua tugas. Tugas yang sudah selesai dilewati. Untuk sisanya, sisa hari dihitung dan tugas dimasukkan ke salah satu dari empat kelompok. Di akhir, program menampilkan ringkasan jumlah tugas di tiap kelompok. Ini bagian pengolahan data yang membuat program tidak sekadar menyimpan lalu menampilkan ulang input.

## 7. Alasan Memilih Insertion Sort dan Binary Search

**Insertion Sort.** Alasan utamanya karena saya paling paham cara kerjanya dibanding algoritma lain, dan saya harus bisa menjelaskannya sendiri. Kapasitas data maksimal cuma 20, jadi kelemahan Insertion Sort yang lambat di data besar (O(n²) pada kasus terburuk) tidak terasa sama sekali. Ada dua keuntungan lain. Pertama, kalau datanya sudah hampir urut, prosesnya cepat. Ini cocok dengan penggunaan nyata, karena pengguna biasanya menambah beberapa tugas baru ke daftar yang sebelumnya sudah diurutkan. Kedua, algoritma ini stabil. Kondisi penggeserannya memakai tanda `>` (bukan `>=`), jadi dua tugas dengan tanggal sama tetap berada di urutan saat dimasukkan.

**Binary Search.** Pengguna paling sering ingin tahu apa saja yang jatuh tempo pada tanggal tertentu. Karena daftar sudah diurutkan berdasarkan tanggal, Binary Search bisa dipakai dan hanya butuh sekitar 5 kali perbandingan untuk 20 data (log₂ 20 ≈ 4,3). Dibanding Linear Search yang bisa memeriksa semua data, Binary Search juga lebih mudah diterapkan ke kebiasaan "urutkan dulu, baru cari".

**Syarat Binary Search.** Binary Search hanya benar kalau datanya urut. Untuk menjaga itu, di `main` ada variabel `sudahUrut`. Nilainya menjadi 0 setiap kali ada tugas baru ditambahkan atau data contoh dimuat. Kalau pengguna memilih menu cari dalam keadaan `sudahUrut = 0`, program mengurutkan data dulu secara otomatis baru mencari. Jadi pencarian tidak pernah jalan di data yang belum urut.

## 8. Pengujian

Program diuji dengan 11 skenario yang mencakup alur normal, pencarian ditemukan, pencarian tidak ditemukan, pengurutan data acak, dan beberapa validasi input. Semua skenario berhasil. Tabel lengkapnya ada di bagian Lampiran dan di [pengujian.md].

Program dikompilasi dengan GCC memakai perintah:

```
gcc src/main.c -o tugas
```

## 9. Batasan Program

- Data hilang setelah program ditutup karena tidak ada penyimpanan ke file.
- Setelah diurutkan, nomor tugas di daftar mengikuti urutan baru, jadi nomor tugas bisa berubah. Pengguna perlu melihat daftar terbaru sebelum memilih nomor di menu tandai selesai.
- Menu 5 (rekap prioritas) ikut mengurutkan data, jadi urutan daftar ikut berubah setelah menu itu dipakai.
- Memuat data contoh (menu 7) menimpa data yang sudah ada di daftar.
- Pencarian hanya berdasarkan tanggal yang persis sama. Belum bisa mencari dengan nama tugas atau mata kuliah.
- Tidak ada fitur  hapus tugas.
- Tanggal hari ini harus diketik manual, dan tahun yang diterima hanya 2026 sampai 2035.
- Program hanya memakai library standar `stdio.h` dan `string.h`.

---

## Lampiran: Tabel Kasus Uji

Data contoh yang dipakai adalah 5 data dari menu 7.

| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|----|------------------|------------------|--------------|--------|---------|
| 1 | Pilih menu 7, lalu menu 2 | 5 data contoh tampil | 5 tugas tampil dengan urutan acak (12, 5, 2, 9, 9 Desember) | Berhasil | Alur normal |
| 2 | Menu 7, menu 4, cari 09-12-2026 | Tugas pada tanggal itu ditemukan | Muncul 2 tugas: Proyek Akhir dan Presentasi | Berhasil | Ada 2 tugas di tanggal yang sama |
| 3 | Menu 7, menu 4, cari 20-12-2026 | Pesan tidak ditemukan | "Tidak ada tugas dengan deadline 20-12-2026." | Berhasil | Pencarian tidak ditemukan |
| 4 | Menu 7, menu 3, lalu menu 2 | Tugas urut dari deadline terdekat | Urut: 02, 05, 09, 09, 12 Desember 2026 | Berhasil | Pengurutan dari data yang belum teratur |
| 5 | Di menu ketik `abc`, lalu `99` | Input ditolak | `abc`: "Input tidak valid!". `99`: "Pilihan tidak tersedia." | Berhasil | Validasi menu |
| 6 | Tambah tugas dengan tanggal 31-02-2027, lalu 28-02-2027 | 31-02-2027 ditolak, 28-02-2027 diterima | 31-02-2027 ditolak, 28-02-2027 tersimpan | Berhasil | Validasi tanggal |
| 7 | Menu 7, menu 5, tanggal hari ini 30-11-2026 | Tugas terkelompok sesuai sisa hari | Soal Latihan 2 hari MENDESAK, Makalah 5 hari SEGERA, Proyek Akhir 9 hari SANTAI, Laporan Praktikum 12 hari SANTAI. Presentasi tidak muncul karena sudah selesai | Berhasil | Rekap prioritas |
| 8 | Menu 7, menu 6, pilih nomor 1. Ulangi nomor 1, lalu nomor 99 | Status berubah, lalu muncul pesan untuk tugas yang sudah selesai dan nomor yang tidak ada | Nomor 1 jadi Selesai. Ulang nomor 1: "Tugas tersebut memang sudah selesai." Nomor 99: "Nomor tugas tidak ditemukan." | Berhasil | Tandai selesai dan validasinya |
| 9 | Cari tanggal dengan input `9-12`, `32-13-2026`, `01-01-2040` | Semua ditolak lalu diminta ulang | `9-12`: "Format salah!". `32-13-2026` dan `01-01-2040`: "Bulan harus 1-12 dan tahun harus 2026-2035!" | Berhasil | Validasi format dan rentang tanggal |
| 10 | Tambah tugas sampai ke-21 | Tugas ke-21 ditolak | "Maaf, penyimpanan tugas sudah penuh (maksimal 20 tugas)." Tugas ke-20 tersimpan | Berhasil | Kapasitas penuh |
| 11| Tambah 1 tugas dengan tanggal 09-12-2026 | Tugas tersimpan di daftar | "Data tugas berhasil disimpan!" dan muncul di menu 2 | Berhasil | Alur normal tambah tugas |
