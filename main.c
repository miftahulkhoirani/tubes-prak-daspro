#include <stdio.h>
#include <pemesanan.h>

#define MAX_PENUMPANG 5
#define MAX_PEMESANAN 500

/* 1. STRUCT DATA PENUMPANG */
struct Penumpang {
    char nama[50];
    char nik[20];
    int umur;
};

<<<<<<< HEAD
/* 2. STRUCT DATA KERETA */
struct Kereta {
    int id_kereta;
    char nama_kereta[50];
    char stasiun_asal[50];
    char stasiun_tujuan[50];
    char tanggal[20];
    char jam_berangkat[10];
    char jam_tiba[10];
    float harga_ekonomi;
    float harga_bisnis;
    float harga_eksekutif;
};

/* 3. STRUCT DATA KURSI */
=======
// /* 2. STRUCT DATA KERETA */
struct Kereta {
int id_kereta;
char nama_kereta[50];
char stasiun_asal[50];
char stasiun_tujuan[50];
char tanggal[20];
char jam_berangkat[10];
char jam_tiba[10];
float harga_ekonomi;
float harga_bisnis;
float harga_eksekutif;
};

// /* 3. STRUCT DATA KURSI */
>>>>>>> reza
struct Kursi {
    char kelas[20];
    char nomor_kursi[10];
};

<<<<<<< HEAD
/* 4. STRUCT DATA PEMESANAN */
=======
// /* 4. STRUCT DATA PEMESANAN */
>>>>>>> reza
struct Pemesanan {
    int kode_booking;
    struct Kereta kereta;
    struct Penumpang penumpang[MAX_PENUMPANG];
    struct Kursi kursi[MAX_PENUMPANG];
    int jumlah_penumpang;
    float total_harga;
    char metode_pembayaran[30];
    char status_pembayaran[20];
    char status_pemesanan[20];
};

/* Data sementara yang digunakan bersama oleh semua file header. */
struct Pemesanan pesananSekarang;
int dataPenumpangSiap = 0;
int keretaDipilih = 0;
int kursiDipilih = 0;
int pembayaranSiap = 0;

void bersihkanInput() {
    int karakter;
    while ((karakter = getchar()) != '\n' && karakter != EOF) {
    }
}

#include "data_penumpang.h"
#include "kereta.h"
#include "kursi.h"  
#include "tiket.h"
#include "pemesanan.h"
#include "kereta.h"

int main() {
    int pilihan;

    do {
        printf("\n==================================\n");
        printf("    PEMESANAN TIKET KERETA API\n");
        printf("==================================\n");
        printf("1. Data Penumpang\n");
        printf("2. Cari Kereta dan Jadwal\n");
        printf("3. Pilih Kelas dan Kursi\n");
        printf("4. Perhitungan Harga dan Pembayaran\n");
        printf("5. Konfirmasi Pemesanan\n");
        printf("6. Lihat Riwayat Pemesanan\n");
        printf("7. Batalkan Pemesanan\n");
        printf("8. Keluar\n");
        printf("==================================\n");
        printf("Pilih Menu: ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input harus berupa angka!\n");
            bersihkanInput();
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                inputPenumpang();
                break;
            case 2:
                cariKereta();
                break;
            case 3:
                pilihKursi();
                break;
            case 4:
                pembayaran();
                break;
            case 5:
                konfirmasiPemesanan();
                break;
            case 6:
                riwayatPemesanan();
                break;
            case 7:
                batalkanPemesanan();
                break;
            case 8:
                printf("Terima kasih telah menggunakan layanan kami.\n");
                break;
            default:
                printf("Pilihan tidak tersedia!\n");
        }
    } while (pilihan != 8);

    return 0;
}
