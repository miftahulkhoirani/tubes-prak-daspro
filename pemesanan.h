#include <stdio.h>
#include <string.h>

#define MAX_PENUMPANG 5

#ifndef PEMESANAN_H
#define PEMESANAN_H

/* 1. RIWAYAT PEMESANAN */

struct Pemesanan riwayatPemesanan[MAX_PEMESANAN];
int jumlahRiwayat = 0;

void tampilkanRiwayatPemesanan() {

    int i;

    if (jumlahRiwayat == 0) {
        printf("\nBelum ada riwayat pemesanan!\n");
        return;
    }

    printf("\n===== RIWAYAT PEMESANAN =====\n");

    for (i = 0; i < jumlahRiwayat; i++) {

        printf("\nKode Booking : %d",
               riwayatPemesanan[i].kode_booking);

        printf("\nNama Kereta : %s",
               riwayatPemesanan[i].kereta.nama_kereta);

        printf("\nStasiun Asal : %s",
               riwayatPemesanan[i].kereta.stasiun_asal);

        printf("\nStasiun Tujuan : %s",
               riwayatPemesanan[i].kereta.stasiun_tujuan);

        printf("\nTanggal : %s",
               riwayatPemesanan[i].kereta.tanggal);

        printf("\nJumlah Penumpang : %d",
               riwayatPemesanan[i].jumlah_penumpang);

        printf("\nTotal Harga : Rp %.0f",
               riwayatPemesanan[i].total_harga);

        printf("\nStatus : %s\n",
               riwayatPemesanan[i].status_pemesanan);

        printf("-----------------------------\n");
    }
}


/* 2. PEMBATALAN PEMESANAN */

void batalkanPemesanan() {

    int kode, i, ditemukan = 0;

    printf("\nMasukkan Kode Booking : ");
    scanf("%d", &kode);

    for (i = 0; i < jumlahRiwayat; i++) {

        if (riwayatPemesanan[i].kode_booking == kode) {

            ditemukan = 1;

            if (strcmp(riwayatPemesanan[i].status_pemesanan,
                       "Dibatalkan") == 0) {
                printf("\nTiket sudah dibatalkan!\n");
                return;
            }

            strcpy(riwayatPemesanan[i].status_pemesanan,
                   "Dibatalkan");

            printf("\nTiket berhasil dibatalkan!\n");
            break;
        }
    }

    if (ditemukan == 0) {
        printf("\nKode booking tidak ditemukan!\n");
    }
}

#endif