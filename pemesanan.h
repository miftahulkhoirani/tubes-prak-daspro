#include <stdio.h>
#include <string.h>

#ifndef PEMESANAN_H
#define PEMESANAN_H


/* DATA RIWAYAT PEMESANAN */

struct Pemesanan riwayatPemesanan[MAX_PEMESANAN];
int jumlahRiwayat = 0;


/* ==================================
   1. MENYIMPAN RIWAYAT PEMESANAN
   ================================== */

void simpanRiwayatPemesanan() {

    if (pembayaranSiap == 0) {
        printf("\nPembayaran belum berhasil!\n");
        return;
    }

    if (jumlahRiwayat >= MAX_PEMESANAN) {
        printf("\nRiwayat pemesanan penuh!\n");
        return;
    }

    pesananSekarang.kode_booking = 1001 + jumlahRiwayat;

    strcpy(pesananSekarang.status_pemesanan, "Berhasil");

    riwayatPemesanan[jumlahRiwayat] = pesananSekarang;

    jumlahRiwayat++;

    printf("\nPemesanan berhasil disimpan!\n");
    printf("Kode Booking: %d\n", pesananSekarang.kode_booking);
}


/* ==================================
   2. MENAMPILKAN RIWAYAT PEMESANAN
   ================================== */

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

        printf("\nJam Berangkat : %s",
               riwayatPemesanan[i].kereta.jam_berangkat);

        printf("\nJumlah Penumpang : %d",
               riwayatPemesanan[i].jumlah_penumpang);

        printf("\nTotal Harga : Rp %.0f",
               riwayatPemesanan[i].total_harga);

        printf("\nMetode Pembayaran : %s",
               riwayatPemesanan[i].metode_pembayaran);

        printf("\nStatus Pemesanan : %s\n",
               riwayatPemesanan[i].status_pemesanan);

        printf("--------------------------------\n");
    }
}


/* ==================================
   3. MEMBATALKAN PEMESANAN
   ================================== */

void batalkanPemesanan() {

    int kode, pilihan, i;
    int ditemukan = 0;

    if (jumlahRiwayat == 0) {
        printf("\nBelum ada pemesanan!\n");
        return;
    }

    printf("\n===== PEMBATALAN PEMESANAN =====\n");

    printf("Masukkan Kode Booking: ");
    scanf("%d", &kode);

    for (i = 0; i < jumlahRiwayat; i++) {

        if (riwayatPemesanan[i].kode_booking == kode) {

            ditemukan = 1;

            if (strcmp(riwayatPemesanan[i].status_pemesanan,
                       "Dibatalkan") == 0) {

                printf("\nTiket sudah dibatalkan!\n");
                return;
            }

            printf("\nNama Kereta: %s",
                   riwayatPemesanan[i].kereta.nama_kereta);

            printf("\nTotal Harga: Rp %.0f",
                   riwayatPemesanan[i].total_harga);

            printf("\n\nYakin ingin membatalkan tiket?");
            printf("\n1. Ya");
            printf("\n2. Tidak");
            printf("\nPilihan: ");

            scanf("%d", &pilihan);

            if (pilihan == 1) {

                strcpy(riwayatPemesanan[i].status_pemesanan,
                       "Dibatalkan");

                printf("\nPemesanan berhasil dibatalkan!\n");

            } else {
                printf("\nPembatalan dibatalkan.\n");
            }

            break;
        }
    }

    if (ditemukan == 0) {
        printf("\nKode booking tidak ditemukan!\n");
    }
}

#endif
