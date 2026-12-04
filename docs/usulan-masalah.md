# Usulan Masalah

**Judul proyek:** Pengingat Tugas Kuliah Berdasarkan Deadline
**Nama:** Nur Adila Putri(2402916)
**Kelas:**1A MKB

## 1. Konteks dan pengguna

Sebangai seorang Mahasiwa Masalah ini terjadi di lingkungan kuliah. Penggunanya mahasiswa, termasuk saya sendiri, yang menerima info tugas dari banyak grup kelas dan dari beberapa dosen.

## 2. Masalah dan cara yang dipakai sekarang

Info tugas biasanya dikirim lewat chat grup. Karena grupnya banyak dan chat terus masuk, pesan tentang tugas cepat tertimpa pesan lain. Akibatnya sering ada tugas yang terlupa dan baru ingat saat deadline sudah dekat. Sekarang cara menanganinya cuma scroll chat lagi atau tanya teman, dan itu belum tentu ketemu.

## 3. Bukti empathize

Catatan pengalaman saya dan teman sekelas: info tugas di grup sering tertimpa chat lain. Karena grup yang diikuti banyak, tugasnya terlupa dan baru sadar pas sudah mepet deadline. Tidak ada identitas orang atau dokumen pribadi yang dipakai di sini.

## 4. Solusi dan manfaat

Saya membuat program C di terminal untuk mencatat tugas (nama tugas, mata kuliah, deadline, dan status selesai). Program ini bisa:
- mengurutkan tugas dari deadline terdekat,
- mencari tugas berdasarkan tanggal deadline,
- membuat rekap prioritas dari sisa hari: mendesak, segera, atau santai,
- menandai tugas yang sudah selesai.

Manfaatnya, semua tugas ada di satu daftar yang sudah urut, jadi mahasiswa bisa langsung tahu mana yang harus dikerjakan duluan.

## 5. Batasan

- Maksimal 20 tugas.
- Data tidak disimpan ke file, jadi hilang kalau program ditutup.
- Tanggal hari ini diketik manual, tidak diambil otomatis dari komputer.
- Tahun yang diterima hanya 2026 sampai 2035.
- Tidak ada notifikasi otomatis.
- Hanya jalan di terminal, tanpa GUI dan tanpa internet.

## Rencana data, sorting, dan searching

- Data: array of struct `Tugas` berisi nama, mata kuliah, tanggal deadline, dan status.
- Sorting: Insertion Sort berdasarkan tanggal deadline.
- Searching: Binary Search berdasarkan tanggal deadline. Karena Binary Search butuh data yang sudah urut, data diurutkan dulu sebelum dicari.
