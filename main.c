#include <stdio.h>

struct DataPenumpang {
    char nama[50];
    char nik[20];
    char no_hp[20];
};

struct JadwalKereta {
    int id;
    char nama_kereta[30];
    char rute[40];
    char jam[10];
    int harga_dasar;
};

struct KursiInfo {
    char kelas[15];
    int jumlah_tiket;
    int nomor_kursi[5]; // Array untuk menampung banyak kursi
};

struct PembayaranInfo {
    int total_harga;
    char metode_bayar[20];
    int uang_bayar;
    int kembalian;
};

struct Tiket {
    int id_tiket;
    struct DataPenumpang penumpang;
    struct JadwalKereta kereta;
    struct KursiInfo kursi;
    struct PembayaranInfo pembayaran;
    int status; 
};

#include "data_penumpang.h"
#include "kereta.h"
#include "kursi.h"
#include "pembayaran.h"
#include "pemesanan.h"

int main() {
    int menu;
    char input_menu[50];

    muat_status_kursi();

    while (1) {
        printf("\n=========================================\n");
        printf("    SISTEM PEMESANAN TIKET KERETA API    \n");
        printf("=========================================\n");
        printf("1. Pesan Tiket Baru\n");
        printf("2. Lihat Riwayat Pemesanan\n");
        printf("3. Batalkan Tiket\n");
        printf("4. Keluar Program\n");
        printf("=========================================\n");
        printf("Pilih Menu (1-4): ");

        scanf(" %[^\n]", input_menu);
        bersihkan_buffer();

        if (cek_angka_semua(input_menu) == 0) {
            printf("[ERROR] Input tidak valid! Masukkan angka murni 1 - 4 tanpa huruf.\n");
            continue;
        }

        menu = 0;
        int i = 0;
        while (input_menu[i] != '\0') {
            menu = (menu * 10) + (input_menu[i] - '0');
            i++;
        }

        if (menu < 1 || menu > 4) {
            printf("[ERROR] Pilihan menu tidak valid! Masukkan angka 1 - 4.\n");
            continue;
        }

        if (menu == 1) {
            struct Tiket tiket_baru;
            tiket_baru.id_tiket = generate_id_tiket();

            input_data_penumpang(&tiket_baru.penumpang);
            pilih_kereta(&tiket_baru.kereta, &tiket_baru.pembayaran.total_harga);
            pilih_kelas_dan_kursi(&tiket_baru.kursi, &tiket_baru.pembayaran.total_harga, tiket_baru.kereta.id, tiket_baru.kereta.nama_kereta);
            
            if (proses_pembayaran(&tiket_baru) == 1) {
                simpan_ke_file(tiket_baru);
            }

        } else if (menu == 2) {
            lihat_riwayat();
        } else if (menu == 3) {
            batalkan_tiket();
        } else if (menu == 4) {
            printf("\nTerima kasih telah menggunakan layanan Kereta Api!\n");
            break;
        }
    }

    return 0;
}