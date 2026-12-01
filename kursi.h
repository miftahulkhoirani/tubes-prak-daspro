#include <stdio.h>

int main() {
    int kursi[4][4] = {0};
    int baris, kolom;
    int pilihan;

    printf("====================================\n");
    printf("       PEMILIHAN KURSI KERETA\n");
    printf("====================================\n");

    do {
        printf("\nDENAH KURSI KERETA\n");
        printf("     A   B   C   D\n");

        for (int i = 0; i < 4; i++) {
            printf("%d    ", i + 1);

            for (int j = 0; j < 4; j++) {
                if (kursi[i][j] == 0)
                    printf("[O] ");
                else
                    printf("[X] ");
            }
            printf("\n");
        }

        printf("\nKeterangan: O = Kosong | X = Terisi\n");

        printf("\nMasukkan nomor baris (1-4): ");
        scanf("%d", &baris);

        printf("Pilih kolom (1=A, 2=B, 3=C, 4=D): ");
        scanf("%d", &kolom);

        if (baris < 1 || baris > 4 ||
            kolom < 1 || kolom > 4) {
            printf("\nNomor kursi tidak valid!\n");
        }
        else if (kursi[baris-1][kolom-1] == 1) {
            printf("\nMaaf, kursi sudah terisi!\n");
        }
        else {
            kursi[baris-1][kolom-1] = 1;
            printf("\nKursi berhasil dipilih!\n");
            printf("Nomor kursi: %d%c\n",
                   baris, 'A' + kolom - 1);
        }

        printf("\nPilih kursi lagi?\n");
        printf("1. Ya\n");
        printf("0. Tidak\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);

    } while (pilihan == 1);

    printf("\n====================================\n");
    printf("       PEMESANAN SELESAI\n");
    printf("====================================\n");

    printf("Denah akhir kursi:\n");
    printf("     A   B   C   D\n");

    for (int i = 0; i < 4; i++) {
        printf("%d    ", i + 1);

        for (int j = 0; j < 4; j++) {
            if (kursi[i][j] == 0)
                printf("[O] ");
            else
                printf("[X] ");
        }
        printf("\n");
    }

    return 0;
}
