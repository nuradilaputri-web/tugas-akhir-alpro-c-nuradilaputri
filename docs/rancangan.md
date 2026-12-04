# Rancangan Program

**Nama:** Nur Adila Putri
**Kelas:** 1A MKB

## 1. Rancangan data

Satu tugas disimpan dalam satu struct. Semua tugas disimpan dalam array dengan kapasitas 20.

```c
struct Tugas {
    char nama[50];
    char matkul[30];
    int hari;
    int bulan;
    int tahun;
    int selesai;   // 0 = belum selesai, 1 = sudah selesai
};

struct Tugas daftar[20];   // kapasitas maksimal 20 tugas
int jumlah;                // jumlah tugas yang sudah terisi
```

Supaya tanggal gampang dibandingkan dan menghemat waktu pegisian, setiap tanggal diubah jadi satu angka saja:

```
kunci = tahun * 10000 + bulan * 100 + hari
```

Contohnya 9 Desember 2026 jadi 09122026. 
Tanggal yang lebih akhir pasti punya angka lebih besar, jadi sorting dan searching cukup membandingkan satu angka saja.

## 2. Daftar fungsi

| No | Fungsi | Tugasnya |
|----|--------|----------|
| 1 | `bersihkanBuffer` | Membuang sisa enter setelah `scanf` |
| 2 | `cekJumlahHari` | Menghitung jumlah hari dalam bulan, termasuk tahun kabisat |
| 3 | `buatKunciTanggal` | Mengubah tanggal jadi satu angka kunci |
| 4 | `hitungTotalHari` | Mengubah tanggal jadi nomor hari sejak 1 Januari 2026, untuk menghitung sisa hari |
| 5 | `inputTanggal` | Membaca tanggal format DD-MM-YYYY dan memvalidasinya |
| 6 | `tambahTugas` | Menambah tugas baru, cek kapasitas penuh |
| 7 | `tampilTugas` | Menampilkan semua tugas |
| 8 | `urutkanDeadline` | Insertion Sort berdasarkan deadline |
| 9 | `cariDeadline` | Binary Search berdasarkan tanggal deadline |
| 10 | `rekapPrioritas` | Mengelompokkan tugas jadi terlewat, mendesak, segera, santai |
| 11 | `tandaiSelesai` | Mengubah status tugas jadi selesai |
| 12 | `muatDataContoh` | Mengisi 5 data contoh untuk demo |

## 3. Pseudocode

Penulisan: `←` artinya diisi, `=` artinya dibandingkan. Indeks array mulai dari 0. `kunci(x)` artinya `buatKunciTanggal(x.hari, x.bulan, x.tahun)`.

### 3.1 Program utama

```
Deklarasi
  const MAKS = 20
  daftar : array[MAKS] of Tugas
  jumlah, pilihan, sudahUrut : integer

Algoritma
  jumlah ← 0
  sudahUrut ← 0
  do
    write(menu 1-7 dan 0 untuk keluar)
    read(pilihan)
    if input bukan angka then
      write("Input tidak valid")
      pilihan ← -1
    else if pilihan = 1 then
      jumlah ← tambahTugas(daftar, jumlah)
      sudahUrut ← 0
    else if pilihan = 2 then
      tampilTugas(daftar, jumlah)
    else if pilihan = 3 then
      urutkanDeadline(daftar, jumlah)
      sudahUrut ← 1
    else if pilihan = 4 then
      if sudahUrut = 0 and jumlah > 0 then
        urutkanDeadline(daftar, jumlah)
        sudahUrut ← 1
      endif
      cariDeadline(daftar, jumlah)
    else if pilihan = 5 then
      rekapPrioritas(daftar, jumlah)
      sudahUrut ← 1
    else if pilihan = 6 then
      tandaiSelesai(daftar, jumlah)
    else if pilihan = 7 then
      jumlah ← muatDataContoh(daftar)
      sudahUrut ← 0
    else if pilihan ≠ 0 then
      write("Pilihan tidak tersedia")
    endif
  while pilihan ≠ 0
```

Variabel `sudahUrut` dipakai supaya Binary Search tidak pernah jalan di data yang belum urut.

### 3.2 Input tanggal dengan validasi

```
Deklarasi
  h, b, t, batasHari, valid : integer

Algoritma inputTanggal(hari, bulan, tahun)
  valid ← 0
  while valid = 0 do
    write("Masukkan tanggal (DD-MM-YYYY)")
    read(h, b, t)
    if format salah then
      write("Format salah")
    else if t < 2026 or t > 2035 or b < 1 or b > 12 then
      write("Bulan harus 1-12 dan tahun 2026-2035")
    else
      batasHari ← cekJumlahHari(b, t)
      if h ≥ 1 and h ≤ batasHari then
        hari ← h
        bulan ← b
        tahun ← t
        valid ← 1
      else
        write("Tanggal tidak sesuai jumlah hari di bulan itu")
      endif
    endif
  endwhile
```

### 3.3 Jumlah hari dalam bulan

```
Algoritma cekJumlahHari(bulan, tahun)
  if bulan = 4 or bulan = 6 or bulan = 9 or bulan = 11 then
    return 30
  else if bulan = 2 then
    if (tahun mod 4 = 0 and tahun mod 100 ≠ 0) or tahun mod 400 = 0 then
      return 29
    else
      return 28
    endif
  else
    return 31
  endif
```

### 3.4 Insertion Sort

```
Deklarasi
  i, j : integer
  temp : Tugas

Algoritma urutkanDeadline(daftar, jumlah)
  if jumlah = 0 then
    write("Belum ada data")
  else
    for i ← 1 to jumlah - 1 do
      temp ← daftar[i]
      j ← i - 1
      while j ≥ 0 and kunci(daftar[j]) > kunci(temp) do
        daftar[j+1] ← daftar[j]
        j ← j - 1
      endwhile
      daftar[j+1] ← temp
    endfor
    write("Berhasil diurutkan")
  endif
```

### 3.5 Binary Search

```
Deklarasi
  kiri, kanan, tengah, ketemu, indeks, target : integer

Algoritma cariDeadline(daftar, jumlah)
  if jumlah = 0 then
    write("Belum ada data")
  else
    inputTanggal(h, b, t)
    target ← buatKunciTanggal(h, b, t)
    kiri ← 0
    kanan ← jumlah - 1
    ketemu ← -1
    while kiri ≤ kanan and ketemu = -1 do
      tengah ← (kiri + kanan) / 2
      if kunci(daftar[tengah]) = target then
        ketemu ← tengah
      else if kunci(daftar[tengah]) < target then
        kiri ← tengah + 1
      else
        kanan ← tengah - 1
      endif
    endwhile
    if ketemu = -1 then
      write("Tidak ada tugas pada tanggal itu")
    else
      indeks ← ketemu
      while indeks > 0 and kunci(daftar[indeks-1]) = target do
        indeks ← indeks - 1
      endwhile
      while indeks < jumlah and kunci(daftar[indeks]) = target do
        write(daftar[indeks])
        indeks ← indeks + 1
      endwhile
    endif
  endif
```

Setelah ada satu yang ketemu, program mundur ke tugas pertama di tanggal itu, lalu menampilkan semua tugas yang tanggalnya sama.

### 3.6 Rekap prioritas

```
Deklarasi
  i, hariIni, hariDeadline, sisaHari : integer
  terlewat, mendesak, segera, santai : integer

Algoritma rekapPrioritas(daftar, jumlah)
  if jumlah = 0 then
    write("Belum ada data")
  else
    urutkanDeadline(daftar, jumlah)
    inputTanggal(h, b, t)
    hariIni ← hitungTotalHari(h, b, t)
    terlewat ← 0, mendesak ← 0, segera ← 0, santai ← 0
    for i ← 0 to jumlah - 1 do
      if daftar[i].selesai = 0 then
        hariDeadline ← hitungTotalHari(daftar[i].hari, daftar[i].bulan, daftar[i].tahun)
        sisaHari ← hariDeadline - hariIni
        if sisaHari < 0 then
          write(daftar[i], "TERLEWAT")
          terlewat ← terlewat + 1
        else if sisaHari ≤ 3 then
          write(daftar[i], sisaHari, "MENDESAK")
          mendesak ← mendesak + 1
        else if sisaHari ≤ 7 then
          write(daftar[i], sisaHari, "SEGERA")
          segera ← segera + 1
        else
          write(daftar[i], sisaHari, "SANTAI")
          santai ← santai + 1
        endif
      endif
    endfor
    write(ringkasan jumlah tiap kelompok)
  endif
```

## 4. Kendala dan perbaikannya

**Kendala:** di versi awal, tanggal yang tidak ada di kalender, misalnya 31 Februari, tetap diterima. Penyebabnya batas hari selalu 1 sampai 31 apa pun bulannya.

**Perbaikan:** saya buat fungsi `cekJumlahHari` yang tahu jumlah hari tiap bulan, termasuk Februari di tahun kabisat. `inputTanggal` lalu memakai fungsi ini untuk memeriksa hari. Fungsi yang sama juga dipakai `hitungTotalHari` saat menghitung sisa hari.
