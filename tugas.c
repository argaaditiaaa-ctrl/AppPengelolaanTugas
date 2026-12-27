/* Aplikasi Pengelolaan Tugas Praktikum - C11 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include <time.h>

#define MAX_TUGAS 1000
#define MAX_TEKS 101
#ifndef FILE_DATA
#define FILE_DATA "data_tugas.txt"
#endif

typedef struct {
    int nomor;
    char nama[MAX_TEKS];
    char mataKuliah[MAX_TEKS];
    long long menit;
    char deadline[11]; /* DD/MM/YYYY */
    int selesai; /* 0: Belum Selesai, 1: Selesai */
} Tugas;

Tugas daftar[MAX_TUGAS];
int jumlah = 0;

/* Menghapus spasi di awal dan akhir teks. */
void rapikanTeks(char *teks) {
    char *awal = teks;
    while (isspace((unsigned char)*awal)) awal++;
    memmove(teks, awal, strlen(awal) + 1);
    size_t n = strlen(teks);
    while (n > 0 && isspace((unsigned char)teks[n-1])) teks[--n] = '\0';
}

/* 1: berhasil, 0: EOF, -1: terlalu panjang. */
int bacaBaris(const char *pesan, char *teks, int kapasitas) {
    int c;
    printf("%s", pesan);
    if (fgets(teks, kapasitas, stdin) == NULL) return 0;
    if (strchr(teks, '\n') == NULL) {
        c = getchar();
        if (c != '\n' && c != EOF) {
            while (c != '\n' && c != EOF) c = getchar();
            return -1;
        }
    }
    rapikanTeks(teks);
    return 1;
}

int validasiTeks(const char *teks) {
    int adaIsi = 0;
    if (strlen(teks) >= MAX_TEKS || strchr(teks, '|') != NULL) return 0;
    for (int i = 0; teks[i] != '\0'; i++) {
        if (iscntrl((unsigned char)teks[i])) return 0;
        if (!isspace((unsigned char)teks[i])) adaIsi = 1;
    }
    return adaIsi;
}

int angkaBulat(const char *teks, int *nilai) {
    char *akhir;
    errno = 0;
    long angka = strtol(teks, &akhir, 10);
    if (teks == akhir || *akhir != '\0' || errno == ERANGE ||
        angka < INT_MIN || angka > INT_MAX) return 0;
    *nilai = (int)angka;
    return 1;
}

/* Input: jam bulat atau J:MM (contoh 0:30). */
int validasiJam(const char *teks, long long *totalMenit) {
    int jam, menit = 0;
    const char *pemisah = strchr(teks, ':');
    if (pemisah == NULL) {
        if (!angkaBulat(teks, &jam) || jam <= 0) return 0;
    } else {
        char bagianJam[32];
        size_t panjang = (size_t)(pemisah - teks);
        if (panjang == 0 || panjang >= sizeof bagianJam) return 0;
        memcpy(bagianJam, teks, panjang);
        bagianJam[panjang] = '\0';
        if (!angkaBulat(bagianJam, &jam) ||
            !angkaBulat(pemisah + 1, &menit) ||
            jam < 0 || menit < 0 || menit > 59 ||
            (jam == 0 && menit == 0)) return 0;
    }
    *totalMenit = 60LL * jam + menit;
    return 1;
}

/* Mengubah menit menjadi teks jam dan menit. */
void formatDurasi(long long menit, char *hasil, size_t kapasitas) {
    if (menit % 60 == 0)
        snprintf(hasil, kapasitas, "%lld jam", menit / 60);
    else
        snprintf(hasil, kapasitas, "%lld jam %lld menit", menit / 60, menit % 60);
}

int nomorTugas(const char *teks) {
    int angka;
    if (teks[0] != 'T' || !isdigit((unsigned char)teks[1])) return 0;
    if (!angkaBulat(teks + 1, &angka) || angka <= 0) return 0;
    return angka;
}

int cariTugas(int nomor) {
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].nomor == nomor) return i;
    return -1;
}

int buatNomor(void) {
    int terbesar = 0;
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].nomor > terbesar) terbesar = daftar[i].nomor;
    return terbesar == INT_MAX ? 0 : terbesar + 1;
}

const char *namaStatus(int selesai) {
    return selesai == 1 ? "Selesai" : "Belum Selesai";
}

int hitungJumlah(void) {
    return jumlah;
}

int hitungSelesai(void) {
    int hasil = 0;
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].selesai == 1) hasil++;
    return hasil;
}

int hitungBelumSelesai(void) {
    int hasil = 0;
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].selesai == 0) hasil++;
    return hasil;
}

long long hitungSisaMenit(void) {
    long long hasil = 0;
    for (int i = 0; i < jumlah; i++)
        if (daftar[i].selesai == 0) hasil += daftar[i].menit;
    return hasil;
}

double hitungProgres(void) {
    if (hitungJumlah() == 0) return 0.0;
    return 100.0 * hitungSelesai() / hitungJumlah();
}


/* Tanggal valid dikonversi menjadi YYYYMMDD agar mudah dibandingkan. */
int kodeTanggal(const char *tanggal) {
    if (strlen(tanggal) != 10 || tanggal[2] != '/' || tanggal[5] != '/')
        return 0;

    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)tanggal[i]))
            return 0;
    }

    int hari = (tanggal[0] - '0') * 10 + tanggal[1] - '0';
    int bulan = (tanggal[3] - '0') * 10 + tanggal[4] - '0';
    int tahun = (tanggal[6] - '0') * 1000 +
                (tanggal[7] - '0') * 100 +
                (tanggal[8] - '0') * 10 + tanggal[9] - '0';

    if (tahun < 1 || bulan < 1 || bulan > 12 || hari < 1)
        return 0;

    int hariPerBulan[] = {31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

    if (tahun % 400 == 0 || (tahun % 4 == 0 && tahun % 100 != 0))
        hariPerBulan[1] = 29;

    if (hari > hariPerBulan[bulan - 1])
        return 0;

    return tahun * 10000 + bulan * 100 + hari;
}

/* Mengambil tanggal hari ini berdasarkan waktu lokal komputer. */
int tanggalHariIni(void) {
    time_t sekarang = time(NULL);
    if (sekarang == (time_t)-1) return 0;
    struct tm *tanggal = localtime(&sekarang);
    if (tanggal == NULL) return 0;
    return (tanggal->tm_year + 1900) * 10000 +
           (tanggal->tm_mon + 1) * 100 + tanggal->tm_mday;
}

/* Menentukan keterangan deadline berdasarkan status dan tanggal. */
const char *statusDeadline(Tugas tugas, int hariIni) {
    if (tugas.selesai == 1) return "Selesai";
    int deadline = kodeTanggal(tugas.deadline);
    if (deadline == 0) return "Belum diatur";
    if (hariIni == 0) return "Waktu tidak tersedia";
    if (deadline < hariIni) return "Terlambat";
    if (deadline == hariIni) return "Hari ini";
    return "Belum jatuh tempo";
}

/* Menghitung tugas belum selesai yang melewati deadline. */
int hitungTerlambat(int hariIni) {
    int hasil = 0;
    for (int i = 0; i < jumlah; i++)
        if (strcmp(statusDeadline(daftar[i], hariIni), "Terlambat") == 0)
            hasil++;
    return hasil;
}

void tampilRekap(void) {
    printf("\nJumlah Tugas              : %d\n", hitungJumlah());
    printf("Jumlah Tugas Selesai      : %d\n", hitungSelesai());
    printf("Jumlah Tugas Belum Selesai: %d\n", hitungBelumSelesai());
    char durasi[64];
    formatDurasi(hitungSisaMenit(), durasi, sizeof durasi);
    printf("Sisa jam pengerjaan       : %s\n", durasi);
    printf("Progres pengerjaan        : %.2f%%\n", hitungProgres());
    int hariIni = tanggalHariIni();
    if (hariIni != 0) printf("Jumlah tugas terlambat    : %d\n", hitungTerlambat(hariIni));
    else puts("Jumlah tugas terlambat    : waktu tidak tersedia");
}

void tampilDaftar(void) {
    puts("\n================ LAPORAN PEMANTAUAN TUGAS PRAKTIKUM ================");
    if (jumlah == 0) puts("Belum ada data tugas.");
    else {
        /* Lebar mengikuti data agar nama disimpan dan ditampilkan secara utuh. */
        int lebarNama = 20, lebarMK = 15;
        int hariIni = tanggalHariIni();
        for (int i = 0; i < jumlah; i++) {
            if ((int)strlen(daftar[i].nama) > lebarNama) lebarNama = (int)strlen(daftar[i].nama);
            if ((int)strlen(daftar[i].mataKuliah) > lebarMK) lebarMK = (int)strlen(daftar[i].mataKuliah);
        }
        printf("%-12s %-*s %-*s %-24s %-12s %-15s %s\n", "No", lebarNama, "Nama Tugas",
               lebarMK, "Mata Kuliah", "Estimasi", "Deadline", "Status", "Keterangan");
        for (int i = 0; i < jumlah; i++) {
            char id[16], durasi[64];
            formatDurasi(daftar[i].menit, durasi, sizeof durasi);
            snprintf(id, sizeof id, "T%d", daftar[i].nomor);
            printf("%-12s %-*s %-*s %-24s %-12s %-15s %s\n", id, lebarNama, daftar[i].nama,
                   lebarMK, daftar[i].mataKuliah, durasi, daftar[i].deadline,
                   namaStatus(daftar[i].selesai), statusDeadline(daftar[i], hariIni));
        }
    }
    tampilRekap();
}

int simpanData(void) {
    FILE *file = fopen(FILE_DATA, "w");
    if (file == NULL) return 0;
    int berhasil = 1;
    for (int i = 0; i < jumlah; i++) {
        char durasi[64];
        long long menit = daftar[i].menit;
        if (menit % 60 == 0)
            snprintf(durasi, sizeof durasi, "%lld", menit / 60);
        else
            snprintf(durasi, sizeof durasi, "%lld:%02lld", menit / 60, menit % 60);
        if (fprintf(file, "T%d|%s|%s|%s|%s|%s\n", daftar[i].nomor, daftar[i].nama,
                    daftar[i].mataKuliah, durasi, namaStatus(daftar[i].selesai), daftar[i].deadline) < 0) {
            berhasil = 0;
            break;
        }
    }
    if (fclose(file) != 0) berhasil = 0;
    return berhasil;
}

/* Membaca format lama (5 kolom) atau terbaru (6 kolom). */
int uraikanData(char *baris, Tugas *tugas) {
    char *kolom[5];
    kolom[0] = baris;
    for (int i = 1; i < 5; i++) {
        char *pemisah = strchr(kolom[i-1], '|');
        if (pemisah == NULL) return 0;
        *pemisah = '\0';
        kolom[i] = pemisah + 1;
    }
    char *deadline = strchr(kolom[4], '|');
    if (deadline != NULL) {
        *deadline = '\0';
        deadline++;
        if (strchr(deadline, '|') != NULL) return 0;
        rapikanTeks(deadline);
        if (strcmp(deadline, "-") != 0 && kodeTanggal(deadline) == 0)
            return 0;
        strcpy(tugas->deadline, deadline);
    } else {
        strcpy(tugas->deadline, "-");
    }
    for (int i = 0; i < 5; i++) rapikanTeks(kolom[i]);
    tugas->nomor = nomorTugas(kolom[0]);
    if (!tugas->nomor || !validasiTeks(kolom[1]) || !validasiTeks(kolom[2]) ||
        !validasiJam(kolom[3], &tugas->menit)) return 0;
    if (strcmp(kolom[4], "Selesai") == 0) tugas->selesai = 1;
    else if (strcmp(kolom[4], "Belum Selesai") == 0) tugas->selesai = 0;
    else return 0;
    strcpy(tugas->nama, kolom[1]);
    strcpy(tugas->mataKuliah, kolom[2]);
    return 1;
}

int muatData(void) {
    jumlah = 0;
    FILE *file = fopen(FILE_DATA, "r");
    if (file == NULL) {
        if (errno != ENOENT) return 0;
        return simpanData();
    }
    char baris[512];
    int berhasil = 1;
    while (fgets(baris, sizeof baris, file) != NULL) {
        Tugas tugas;
        if (jumlah >= MAX_TUGAS || !uraikanData(baris, &tugas) || cariTugas(tugas.nomor) >= 0) {
            berhasil = 0;
            break;
        }
        daftar[jumlah++] = tugas;
    }
    if (ferror(file)) berhasil = 0;
    if (fclose(file) != 0) berhasil = 0;
    if (!berhasil) jumlah = 0;
    return berhasil;
}

int inputTeks(const char *pesan, char *hasil) {
    char teks[256];
    int baca;
    do {
        baca = bacaBaris(pesan, teks, sizeof teks);
        if (baca == 0) return 0;
        if (baca == 1 && validasiTeks(teks)) {
            strcpy(hasil, teks);
            return 1;
        }
        puts("Error: teks wajib diisi, maksimal 100 byte, tanpa | atau karakter kontrol.");
    } while (1);
}

int inputJam(long long *menit) {
    char teks[128];
    while (1) {
        int baca = bacaBaris("Estimasi pengerjaan (J:MM, contoh 0:30): ", teks, sizeof teks);
        if (baca == 0) return 0;
        if (baca == 1 && validasiJam(teks, menit)) return 1;
        puts("Error: masukkan jam bulat positif atau J:MM (menit 0-59, durasi > 0).");
    }
}

/* Meminta deadline hingga tanggal yang valid dimasukkan. */
int inputDeadline(char *deadline) {
    char teks[128];
    while (1) {
        int baca = bacaBaris("Deadline (DD/MM/YYYY): ", teks, sizeof teks);
        if (baca == 0) return 0;
        if (baca == 1 && kodeTanggal(teks) != 0) {
            strcpy(deadline, teks);
            return 1;
        }
        puts("Error: tanggal deadline tidak valid. Contoh 31/12/2026.");
    }
}

/* Menambah data baru ke array. */
int tambahData(Tugas tugas) {
    if (jumlah >= MAX_TUGAS || tugas.nomor <= 0 || cariTugas(tugas.nomor) >= 0 ||
        !validasiTeks(tugas.nama) || !validasiTeks(tugas.mataKuliah) ||
        tugas.menit <= 0 || kodeTanggal(tugas.deadline) == 0 || tugas.selesai != 0) return 0;
    daftar[jumlah++] = tugas;
    return 1;
}

/* Mengubah status satu tugas yang belum selesai. */
int ubahStatus(int indeks) {
    if (indeks < 0 || indeks >= jumlah || daftar[indeks].selesai != 0) return 0;
    daftar[indeks].selesai = 1;
    return 1;
}

int tambahTugas(void) {
    Tugas baru;
    baru.nomor = buatNomor();
    if (jumlah >= MAX_TUGAS || baru.nomor == 0) {
        puts("Error: kapasitas atau nomor tugas telah habis.");
        return 1;
    }
    if (!inputTeks("Nama tugas: ", baru.nama) ||
        !inputTeks("Mata kuliah: ", baru.mataKuliah) ||
        !inputJam(&baru.menit) ||
        !inputDeadline(baru.deadline)) return 0;
    baru.selesai = 0;
    if (!tambahData(baru)) {
        puts("Error: tugas gagal ditambahkan.");
        return 1;
    }
    if (!simpanData()) {
        jumlah--;
        puts("Error: penyimpanan gagal. Program dihentikan; periksa file data.");
        return -1;
    }
    printf("Tugas T%d berhasil ditambahkan.\n", baru.nomor);
    tampilRekap();
    return 1;
}

int tandaiTugas(void) {
    char teks[128];
    if (hitungBelumSelesai() == 0) {
        puts("Tidak ada tugas yang belum selesai.");
        return 1;
    }
    while (1) {
        int baca = bacaBaris("Nomor tugas (contoh T1): ", teks, sizeof teks);
        if (baca == 0) return 0;
        int indeks = baca == 1 ? cariTugas(nomorTugas(teks)) : -1;
        if (indeks < 0) puts("Error: nomor tugas tidak ditemukan.");
        else if (!ubahStatus(indeks)) puts("Error: tugas sudah selesai.");
        else {
            if (!simpanData()) {
                daftar[indeks].selesai = 0;
                puts("Error: penyimpanan gagal. Program dihentikan; periksa file data.");
                return -1;
            }
            printf("Tugas T%d berhasil ditandai selesai.\n", daftar[indeks].nomor);
            return 1;
        }
    }
}

void tampilMenu(void) {
    puts("\n========== PENGELOLAAN TUGAS PRAKTIKUM ==========");
    puts("1. Tambah Tugas");
    puts("2. Tandai Tugas Selesai");
    puts("3. Tampilkan Daftar Tugas");
    puts("4. Keluar Program");
}

int pilihMenu(void) {
    char teks[128];
    int opsi;
    while (1) {
        int baca = bacaBaris("Pilih menu (1-4): ", teks, sizeof teks);
        if (baca == 0) return 4;
        if (baca == 1 && angkaBulat(teks, &opsi) && opsi >= 1 && opsi <= 4)
            return opsi;
        puts("Nilai opsi menu tidak valid, masukan nilai 1, 2, 3 atau 4.");
    }
}

int main(void) {
    if (!muatData()) {
        puts("Error: file data tidak dapat dibaca atau format tidak valid.");
        return 1;
    }
    int opsi, lanjut = 1;
    do {
        tampilMenu();
        opsi = pilihMenu();
        switch (opsi) {
            case 1: lanjut = tambahTugas(); break;
            case 2: lanjut = tandaiTugas(); break;
            case 3: tampilDaftar(); break;
            case 4: lanjut = 0; break;
        }
    } while (lanjut > 0);
    puts("Program selesai.");
    return lanjut < 0 ? 1 : 0;
}
