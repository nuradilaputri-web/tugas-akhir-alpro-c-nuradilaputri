/*
 * Nama Program : Pengingat Tugas Kuliah Berdasarkan Deadline
 * Nama         : Nur Adila Putri
 * Kelas        : 1A MKB
 */

#include <stdio.h>
#include <string.h>

#define MAKS 20

struct Tugas {
    char nama[50];
    char matkul[30];
    int hari;
    int bulan;
    int tahun;
    int selesai; // 0 = belum selesai, 1 = sudah selesai
};

// Fungsi untuk membersihkan sisa enter pada keyboard setelah scanf
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Fungsi mengecek jumlah hari dalam satu bulan (termasuk tahun kabisat)
int cekJumlahHari(int bulan, int tahun) {
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    } else if (bulan == 2) {
        if ((tahun % 4 == 0 && tahun % 100 != 0) || (tahun % 400 == 0)) {
            return 29;
        } else {
            return 28;
        }
    } else {
        return 31;
    }
}

// Fungsi mengubah tanggal menjadi satu angka utuh
int buatKunciTanggal(int hari, int bulan, int tahun) {
    int hasil;
    hasil = (tahun * 10000) + (bulan * 100) + hari;
    return hasil;
}

// Fungsi menghitung total hari sejak awal tahun 2026 (untuk menghitung selisih hari)
int hitungTotalHari(int hari, int bulan, int tahun) {
    int total = 0;
    int i;

    for (i = 2026; i < tahun; i++) {
        if ((i % 4 == 0 && i % 100 != 0) || (i % 400 == 0)) {
            total = total + 366;
        } else {
            total = total + 365;
        }
    }

    for (i = 1; i < bulan; i++) {
        total = total + cekJumlahHari(i, tahun);
    }

    total = total + hari;
    return total;
}

// Fungsi untuk membaca input tanggal sekaligus dengan format DD-MM-YYYY
void inputTanggal(int *hari, int *bulan, int *tahun) {
    int h, b, t;
    int batasHari;
    int valid = 0;

    while (valid == 0) {
        printf("Masukkan tanggal (DD-MM-YYYY): ");
        if (scanf("%d-%d-%d", &h, &b, &t) == 3) {
            bersihkanBuffer();

            if (t >= 2026 && t <= 2035 && b >= 1 && b <= 12) {
                batasHari = cekJumlahHari(b, t);
                if (h >= 1 && h <= batasHari) {
                    *hari = h;
                    *bulan = b;
                    *tahun = t;
                    valid = 1;
                } else {
                    printf("Tanggal tidak sesuai dengan jumlah hari di bulan tersebut!\n");
                }
            } else {
                printf("Bulan harus 1-12 dan tahun harus 2026-2035!\n");
            }
        } else {
            bersihkanBuffer();
            printf("Format salah! Gunakan tanda strip, contoh: 09-12-2026\n");
        }
    }
}

// Fitur 1: Menambah data tugas baru
int tambahTugas(struct Tugas daftar[], int jumlah) {
    struct Tugas baru;

    if (jumlah >= MAKS) {
        printf("Maaf, penyimpanan tugas sudah penuh (maksimal %d tugas).\n", MAKS);
        return jumlah;
    }

    printf("Nama tugas  : ");
    scanf(" %49[^\n]", baru.nama);
    bersihkanBuffer();

    printf("Mata kuliah : ");
    scanf(" %29[^\n]", baru.matkul);
    bersihkanBuffer();

    inputTanggal(&baru.hari, &baru.bulan, &baru.tahun);
    baru.selesai = 0; // otomatis diset belum selesai

    daftar[jumlah] = baru;
    printf("Data tugas berhasil disimpan!\n");

    return jumlah + 1;
}

// Fitur 2: Menampilkan semua daftar tugas
void tampilTugas(struct Tugas daftar[], int jumlah) {
    int i;

    if (jumlah == 0) {
        printf("Belum ada data tugas yang tersimpan.\n");
        return;
    }

    printf("\nNo  Nama Tugas             Mata Kuliah    Deadline    Status\n");
    printf("------------------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        printf("%-3d %-22s %-14s %02d-%02d-%04d  ",
               i + 1, daftar[i].nama, daftar[i].matkul,
               daftar[i].hari, daftar[i].bulan, daftar[i].tahun);

        if (daftar[i].selesai == 1) {
            printf("Selesai\n");
        } else {
            printf("Belum\n");
        }
    }
}

// Fitur 3: Mengurutkan tugas dari deadline terdekat (Insertion Sort)
void urutkanDeadline(struct Tugas daftar[], int jumlah) {
    int i, j;
    struct Tugas temp;
    int kunciSekarang, kunciSebelumnya;

    if (jumlah == 0) {
        printf("Belum ada data tugas untuk diurutkan.\n");
        return;
    }

    for (i = 1; i < jumlah; i++) {
        temp = daftar[i];
        kunciSekarang = buatKunciTanggal(temp.hari, temp.bulan, temp.tahun);
        j = i - 1;

        while (j >= 0) {
            kunciSebelumnya = buatKunciTanggal(daftar[j].hari, daftar[j].bulan, daftar[j].tahun);
            if (kunciSebelumnya > kunciSekarang) {
                daftar[j + 1] = daftar[j];
                j = j - 1;
            } else {
                break;
            }
        }
        daftar[j + 1] = temp;
    }

    printf("Daftar tugas berhasil diurutkan berdasarkan deadline terdekat.\n");
}

// Fitur 4: Mencari tugas pada tanggal tertentu (Binary Search)
void cariDeadline(struct Tugas daftar[], int jumlah) {
    int h, b, t;
    int target, tengah, kunciTengah;
    int kiri = 0;
    int kanan = jumlah - 1;
    int ketemu = -1;
    int indeks;

    if (jumlah == 0) {
        printf("Belum ada data tugas yang bisa dicari.\n");
        return;
    }

    printf("Cari tugas pada tanggal berapa?\n");
    inputTanggal(&h, &b, &t);
    target = buatKunciTanggal(h, b, t);

    while (kiri <= kanan) {
        tengah = (kiri + kanan) / 2;
        kunciTengah = buatKunciTanggal(daftar[tengah].hari, daftar[tengah].bulan, daftar[tengah].tahun);

        if (kunciTengah == target) {
            ketemu = tengah;
            break;
        } else if (kunciTengah < target) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    if (ketemu == -1) {
        printf("Tidak ada tugas dengan deadline %02d-%02d-%04d.\n", h, b, t);
        return;
    }

    // Geser ke kiri jika ada lebih dari 1 tugas di tanggal yang sama
    indeks = ketemu;
    while (indeks > 0 && buatKunciTanggal(daftar[indeks - 1].hari, daftar[indeks - 1].bulan, daftar[indeks - 1].tahun) == target) {
        indeks = indeks - 1;
    }

    printf("\nTugas yang ditemukan:\n");
    printf("No  Nama Tugas             Mata Kuliah    Deadline    Status\n");
    printf("------------------------------------------------------------------\n");
    while (indeks < jumlah && buatKunciTanggal(daftar[indeks].hari, daftar[indeks].bulan, daftar[indeks].tahun) == target) {
        printf("%-3d %-22s %-14s %02d-%02d-%04d  ",
               indeks + 1, daftar[indeks].nama, daftar[indeks].matkul,
               daftar[indeks].hari, daftar[indeks].bulan, daftar[indeks].tahun);

        if (daftar[indeks].selesai == 1) {
            printf("Selesai\n");
        } else {
            printf("Belum\n");
        }
        indeks = indeks + 1;
    }
}

// Fitur 5: Menampilkan rekap prioritas berdasarkan sisa hari
void rekapPrioritas(struct Tugas daftar[], int jumlah) {
    int h, b, t;
    int hariIni, hariDeadline, sisaHari;
    int i;
    int terlewat = 0, mendesak = 0, segera = 0, santai = 0;

    if (jumlah == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    urutkanDeadline(daftar, jumlah);
    printf("Masukkan tanggal HARI INI untuk menghitung sisa waktu:\n");
    inputTanggal(&h, &b, &t);
    hariIni = hitungTotalHari(h, b, t);

    printf("\nNama Tugas             Mata Kuliah    Deadline    Sisa Hari   Prioritas\n");
    printf("---------------------------------------------------------------------------\n");
    for (i = 0; i < jumlah; i++) {
        if (daftar[i].selesai == 0) {
            hariDeadline = hitungTotalHari(daftar[i].hari, daftar[i].bulan, daftar[i].tahun);
            sisaHari = hariDeadline - hariIni;

            printf("%-22s %-14s %02d-%02d-%04d  ",
                   daftar[i].nama, daftar[i].matkul,
                   daftar[i].hari, daftar[i].bulan, daftar[i].tahun);

            if (sisaHari < 0) {
                printf("Lewat       TERLEWAT\n");
                terlewat++;
            } else if (sisaHari <= 3) {
                printf("%-2d hari     MENDESAK\n", sisaHari);
                mendesak++;
            } else if (sisaHari <= 7) {
                printf("%-2d hari     SEGERA\n", sisaHari);
                segera++;
            } else {
                printf("%-2d hari     SANTAI\n", sisaHari);
                santai++;
            }
        }
    }

    if (terlewat + mendesak + segera + santai == 0) {
        printf("Semua tugas sudah selesai dikerjakan!\n");
    } else {
        printf("\nRingkasan: %d terlewat, %d mendesak, %d segera, %d santai.\n",
               terlewat, mendesak, segera, santai);
    }
}

// Fitur 6: Menandai tugas yang sudah selesai
void tandaiSelesai(struct Tugas daftar[], int jumlah) {
    int nomor;

    if (jumlah == 0) {
        printf("Belum ada data tugas.\n");
        return;
    }

    tampilTugas(daftar, jumlah);
    printf("\nMasukkan nomor tugas yang sudah selesai: ");
    if (scanf("%d", &nomor) != 1) {
        bersihkanBuffer();
        printf("Input harus berupa angka!\n");
        return;
    }
    bersihkanBuffer();

    if (nomor < 1 || nomor > jumlah) {
        printf("Nomor tugas tidak ditemukan.\n");
    } else if (daftar[nomor - 1].selesai == 1) {
        printf("Tugas tersebut memang sudah selesai.\n");
    } else {
        daftar[nomor - 1].selesai = 1;
        printf("Status tugas berhasil diubah menjadi Selesai.\n");
    }
}

// Fitur 7: Memuat 5 data contoh untuk keperluan demo
int muatDataContoh(struct Tugas daftar[]) {
    strcpy(daftar[0].nama, "Laporan Praktikum");
    strcpy(daftar[0].matkul, "Fisika");
    daftar[0].hari = 12;
    daftar[0].bulan = 12;
    daftar[0].tahun = 2026;
    daftar[0].selesai = 0;

    strcpy(daftar[1].nama, "Makalah");
    strcpy(daftar[1].matkul, "B. Indonesia");
    daftar[1].hari = 5;
    daftar[1].bulan = 12;
    daftar[1].tahun = 2026;
    daftar[1].selesai = 0;

    strcpy(daftar[2].nama, "Soal Latihan");
    strcpy(daftar[2].matkul, "Kalkulus");
    daftar[2].hari = 2;
    daftar[2].bulan = 12;
    daftar[2].tahun = 2026;
    daftar[2].selesai = 0;

    strcpy(daftar[3].nama, "Proyek Akhir");
    strcpy(daftar[3].matkul, "Alprog C");
    daftar[3].hari = 9;
    daftar[3].bulan = 12;
    daftar[3].tahun = 2026;
    daftar[3].selesai = 0;

    strcpy(daftar[4].nama, "Presentasi");
    strcpy(daftar[4].matkul, "Pancasila");
    daftar[4].hari = 9;
    daftar[4].bulan = 12;
    daftar[4].tahun = 2026;
    daftar[4].selesai = 1;

    return 5;
}

int main() {
    struct Tugas daftar[MAKS];
    int jumlah = 0;
    int sudahUrut = 0;
    int pilihan;

    do {
        printf("\n=== PENGINGAT TUGAS KULIAH ===\n");
        printf("1. Tambah tugas\n");
        printf("2. Tampilkan tugas\n");
        printf("3. Urutkan berdasarkan deadline\n");
        printf("4. Cari tugas berdasarkan tanggal deadline\n");
        printf("5. Rekap prioritas\n");
        printf("6. Tandai tugas selesai\n");
        printf("7. Muat data contoh\n");
        printf("0. Keluar\n");
        printf("Pilih menu (0-7): ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            printf("Input tidak valid! Masukkan angka 0 sampai 7.\n");
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                jumlah = tambahTugas(daftar, jumlah);
                sudahUrut = 0;
                break;
            case 2:
                tampilTugas(daftar, jumlah);
                break;
            case 3:
                urutkanDeadline(daftar, jumlah);
                sudahUrut = 1;
                break;
            case 4:
                if (sudahUrut == 0 && jumlah > 0) {
                    printf("Mengurutkan data terlebih dahulu agar pencarian akurat...\n");
                    urutkanDeadline(daftar, jumlah);
                    sudahUrut = 1;
                }
                cariDeadline(daftar, jumlah);
                break;
            case 5:
                rekapPrioritas(daftar, jumlah);
                sudahUrut = 1;
                break;
            case 6:
                tandaiSelesai(daftar, jumlah);
                break;
            case 7:
                jumlah = muatDataContoh(daftar);
                sudahUrut = 0;
                printf("5 data contoh berhasil dimuat!\n");
                break;
            case 0:
                printf("Program selesai. Terima kasih!\n");
                break;
            default:
                printf("Pilihan tidak tersedia. Silakan pilih angka 0-7.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}