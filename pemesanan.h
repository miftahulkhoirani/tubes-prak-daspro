
#ifndef PEMESANAN_H
#define PEMESANAN_H

#include <stdio.h>
#include <string.h>

#define FILE_RIWAYAT "riwayat_pemesanan.dat"

/* Menyimpan data riwayat pemesanan */
struct Pemesanan riwayatPemesanan[MAX_PEMESANAN];
int jumlahRiwayat = 0;


/* 1. MENYIMPAN RIWAYAT KE FILE */
void simpanRiwayatPemesanan() {

    FILE *file;

    file = fopen(FILE_RIWAYAT, "wb");

    if (file == NULL) {
        printf("Gagal menyimpan riwayat pemesanan!\n");
        return;
    }

    fwrite(&jumlahRiwayat, sizeof(int), 1, file);

    fwrite(riwayatPemesanan,
           sizeof(struct Pemesanan),
           jumlahRiwayat, file);

    fclose(file);
}


/* 2. MEMBACA RIWAYAT DARI FILE */
void muatRiwayatPemesanan() {

    FILE *file;

    file = fopen(FILE_RIWAYAT, "rb");

    if (file == NULL) {
        jumlahRiwayat = 0;
        return;
    }

    if (fread(&jumlahRiwayat, sizeof(int), 1, file) != 1 ||
        jumlahRiwayat < 0 ||
        jumlahRiwayat > MAX_PEMESANAN) {

        jumlahRiwayat = 0;
        fclose(file);
        return;
    }

    if (fread(riwayatPemesanan,
              sizeof(struct Pemesanan),
              jumlahRiwayat, file) != jumlahRiwayat) {

        jumlahRiwayat = 0;
    }

    fclose(file);
}


/* 3. MENAMBAHKAN PEMESANAN KE RIWAYAT */
void tambahRiwayatPemesanan(struct Pemesanan data) {

    if (jumlahRiwayat >= MAX_PEMESANAN) {
        printf("\nRiwayat pemesanan sudah penuh!\n");
        return;
    }

    riwayatPemesanan[jumlahRiwayat] = data;

    jumlahRiwayat++;

    simpanRiwayatPemesanan();

    printf("\nPemesanan berhasil disimpan ke riwayat!\n");
}


/* 4. MENAMPILKAN RIWAYAT PEMESANAN */
void tampilkanRiwayatPemesanan() {

    int i, j;

    if (jumlahRiwayat == 0) {
        printf("\nBelum ada riwayat pemesanan.\n");
        return;
    }

    printf("\n====================================\n");
    printf("       RIWAYAT PEMESANAN TIKET\n");
    printf("====================================\n");

    for (i = 0; i < jumlahRiwayat; i++) {

        printf("\nKode Booking     : %d\n",
               riwayatPemesanan[i].kode_booking);

        printf("Nama Kereta      : %s\n",
               riwayatPemesanan[i].kereta.nama_kereta);

        printf("Stasiun Asal     : %s\n",
               riwayatPemesanan[i].kereta.stasiun_asal);

        printf("Stasiun Tujuan   : %s\n",
               riwayatPemesanan[i].kereta.stasiun_tujuan);

        printf("Tanggal          : %s\n",
               riwayatPemesanan[i].kereta.tanggal);

        printf("Jam Berangkat    : %s\n",
               riwayatPemesanan[i].kereta.jam_berangkat);

        printf("Jumlah Penumpang : %d\n",
               riwayatPemesanan[i].jumlah_penumpang);

        for (j = 0;
             j < riwayatPemesanan[i].jumlah_penumpang;
             j++) {

            printf("  Penumpang %d    : %s\n",
                   j + 1,
                   riwayatPemesanan[i].penumpang[j].nama);
        }

        printf("Total Harga      : Rp %.2f\n",
               riwayatPemesanan[i].total_harga);

        printf("Metode Pembayaran: %s\n",
               riwayatPemesanan[i].metode_pembayaran);

        printf("Status Pembayaran: %s\n",
               riwayatPemesanan[i].status_pembayaran);

        printf("Status Pemesanan : %s\n",
               riwayatPemesanan[i].status_pemesanan);

        printf("------------------------------------\n");
    }
}


/* 5. PEMBATALAN PEMESANAN */
void batalkanPemesanan() {

    int kode, i;
    int ditemukan = 0;

    printf("\n====================================\n");
    printf("        PEMBATALAN PEMESANAN\n");
    printf("====================================\n");

    if (jumlahRiwayat == 0) {
        printf("Belum ada pemesanan yang tersedia.\n");
        return;
    }

    printf("Masukkan kode booking: ");
    scanf("%d", &kode);

    for (i = 0; i < jumlahRiwayat; i++) {

        if (riwayatPemesanan[i].kode_booking == kode) {

            ditemukan = 1;

            if (strcmp(
                riwayatPemesanan[i].status_pemesanan,
                "Dibatalkan") == 0) {

                printf("\nPemesanan sudah dibatalkan sebelumnya.\n");
                return;
            }

            strcpy(
                riwayatPemesanan[i].status_pemesanan,
                "Dibatalkan"
            );

            simpanRiwayatPemesanan();

            printf("\nPemesanan berhasil dibatalkan!\n");
            printf("Kode Booking : %d\n", kode);
            printf("Status       : Dibatalkan\n");

            break;
        }
    }

    if (ditemukan == 0) {
        printf("\nKode booking tidak ditemukan!\n");
    }
}

#endif