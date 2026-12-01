// void inputPenumpang() {
//     int i;

//     printf("\n--- DATA PENUMPANG ---\n");
//     printf("Jumlah penumpang (1-%d): ", MAX_PENUMPANG);
//     if (scanf("%d", &pesananSekarang.jumlah_penumpang) != 1 ||
//         pesananSekarang.jumlah_penumpang < 1 ||
//         pesananSekarang.jumlah_penumpang > MAX_PENUMPANG) {
//         printf("Jumlah penumpang tidak valid.\n");
//         bersihkanInput();
//         pesananSekarang.jumlah_penumpang = 0;
//         dataPenumpangSiap = 0;
//         return;
//     }

//     for (i = 0; i < pesananSekarang.jumlah_penumpang; i++) {
//         printf("\nPenumpang ke-%d\n", i + 1);
//         printf("Nama: ");
//         scanf(" %49[^\n]", pesananSekarang.penumpang[i].nama);
//         printf("NIK: ");
//         scanf(" %19s", pesananSekarang.penumpang[i].nik);
//         printf("Umur: ");
//         if (scanf("%d", &pesananSekarang.penumpang[i].umur) != 1 ||
//             pesananSekarang.penumpang[i].umur < 0) {
//             printf("Umur tidak valid. Silakan ulangi input data penumpang.\n");
//             bersihkanInput();
//             dataPenumpangSiap = 0;
//             return;
//         }
//     }

//     dataPenumpangSiap = 1;
//     pembayaranSiap = 0;
//     kursiDipilih = 0;
//     printf("Data penumpang berhasil disimpan sementara.\n");
// }

#include <stdio.h>

#define MAX_PENUMPANG 5

// 1. Struct Data Penumpang
struct Penumpang {
    char nama[50];
    char nik[20];
    int umur;
};

// Fungsi manual untuk menghapus newline '\n' dari fgets
void hapusNewline(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
        i++;
    }
}

// Fungsi untuk menginput data penumpang dengan validasi lengkap
void inputDataPenumpang(struct Penumpang penumpang[], int *jumlah_penumpang) {
    char buffer[100];
    int valid = 0;

    printf("\n========================================\n");
    printf("          INPUT DATA PENUMPANG          \n");
    printf("========================================\n");
    
    // Validasi input jumlah penumpang
    while (!valid) {
        printf("Masukkan jumlah penumpang (1 - %d): ", MAX_PENUMPANG);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            // Mengubah string input menjadi integer menggunakan sscanf
            if (sscanf(buffer, "%d", jumlah_penumpang) == 1) {
                if (*jumlah_penumpang >= 1 && *jumlah_penumpang <= MAX_PENUMPANG) {
                    valid = 1; // Input valid, keluar dari perulangan
                } else {
                    printf("Error: Jumlah penumpang harus antara 1 sampai %d!\n\n", MAX_PENUMPANG);
                }
            } else {
                printf("Error: Masukkan angka yang valid!\n\n");
            }
        }
    }

    // Perulangan untuk mengisi data setiap penumpang
    for (int i = 0; i < *jumlah_penumpang; i++) {
        printf("\n--- Data Penumpang ke-%d ---\n", i + 1);
        
        // Input Nama
        printf("Nama Lengkap : ");
        fgets(penumpang[i].nama, sizeof(penumpang[i].nama), stdin);
        hapusNewline(penumpang[i].nama);

        // Input NIK
        printf("NIK          : ");
        fgets(penumpang[i].nik, sizeof(penumpang[i].nik), stdin);
        hapusNewline(penumpang[i].nik);

        // Validasi Input Umur (harus angka positif)
        valid = 0;
        while (!valid) {
            printf("Umur         : ");
            if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
                hapusNewline(buffer);
                if (sscanf(buffer, "%d", &penumpang[i].umur) == 1) {
                    if (penumpang[i].umur > 0 && penumpang[i].umur <= 120) {
                        valid = 1;
                    } else {
                        printf("Error: Umur harus di antara 1 dan 120 tahun!\n");
                    }
                } else {
                    printf("Error: Masukkan angka untuk umur!\n");
                }
            }
        }
    }
    printf("\n[SUKSES] Data seluruh penumpang berhasil disimpan!\n");
}
