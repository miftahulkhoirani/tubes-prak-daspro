#include <stdio.h> 

#define MAX_PENUMPANG 5
#define MAX_PEMESANAN 500

/* 1. STRUCT DATA PENUMPANG */
struct Penumpang {
    char nama[50];
    char nik[20];
    int umur;
};

// /* 2. STRUCT DATA KERETA */
// struct Kereta {
//     int id_kereta;
//     char nama_kereta[50];
//     char stasiun_asal[50];
//     char stasiun_tujuan[50];
//     char tanggal[20];
//     char jam_berangkat[10];
//     char jam_tiba[10];
//     float harga_ekonomi;
//     float harga_bisnis;
//     float harga_eksekutif;
// };

// /* 3. STRUCT DATA KURSI */
// struct Kursi {
//     char kelas[20];
//     char nomor_kursi[10];
// };

// /* 4. STRUCT DATA PEMESANAN */
// struct Pemesanan {
//     int kode_booking;
//     struct Kereta kereta;
//     struct Penumpang penumpang[MAX_PENUMPANG];
//     struct Kursi kursi[MAX_PENUMPANG];
//     int jumlah_penumpang;
//     float total_harga;
//     char metode_pembayaran[30];
//     char status_pembayaran[20];
//     char status_pemesanan[20];
// };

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

int main() {
    printf("\n==================================\n");
    printf("    PEMESANAN TIKET KERETA API\n");
    printf("==================================\n");
    return 0;
}