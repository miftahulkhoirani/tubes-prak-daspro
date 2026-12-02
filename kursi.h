void pilihKursi() {
    int kursi[4][4] = {0};
    int baris, kolom, pilihan, pilihanKelas;
    char namaKelas[20];

    if (dataPenumpangSiap == 0 || keretaDipilih == 0) {
        printf("\nSilakan isi data penumpang dan pilih kereta terlebih dahulu!\n");
        return;
    }

    printf("====================================\n");
    printf("       PEMILIHAN KELAS & KURSI\n");
    printf("====================================\n");

    /* Memilih kelas kereta terlebih dahulu */
    printf("\nPILIH KELAS KERETA\n");
    printf("1. Ekonomi   (Rp%.0f)\n", pesananSekarang.kereta.harga_ekonomi);
    printf("2. Bisnis    (Rp%.0f)\n", pesananSekarang.kereta.harga_bisnis);
    printf("3. Eksekutif (Rp%.0f)\n", pesananSekarang.kereta.harga_eksekutif);
    printf("Pilihan Kelas: ");
    
    if (scanf("%d", &pilihanKelas) != 1) {
        printf("Input harus berupa angka!\n");
        bersihkanInput();
        return;
    }

    if (pilihanKelas == 1) {
        sprintf(namaKelas, "Ekonomi");
    } else if (pilihanKelas == 2) {
        sprintf(namaKelas, "Bisnis");
    } else if (pilihanKelas == 3) {
        sprintf(namaKelas, "Eksekutif");
    } else {
        printf("Pilihan kelas tidak valid!\n");
        return;
    }

    do {
        printf("\nDENAH KURSI KERETA (%s)\n", namaKelas);
        printf("     A   B   C   D\n");

        for (int i = 0; i < 4; i++) {
            printf("%d    ", i + 1);
            for (int j = 0; j < 4; j++) {
                if (kursi[i][j] == 0) printf("[O] ");
                else printf("[X] ");
            }
            printf("\n");
        }

        printf("\nMasukkan nomor baris (1-4): ");
        if (scanf("%d", &baris) != 1) {
            printf("Input harus berupa angka!\n");
            bersihkanInput();
            continue;
        }

        printf("Pilih kolom (1=A, 2=B, 3=C, 4=D): ");
        if (scanf("%d", &kolom) != 1) {
            printf("Input harus berupa angka!\n");
            bersihkanInput();
            continue;
        }

        if (baris < 1 || baris > 4 || kolom < 1 || kolom > 4) {
            printf("\nNomor kursi tidak valid!\n");
        } else if (kursi[baris-1][kolom-1] == 1) {
            printf("\nMaaf, kursi sudah terisi!\n");
        } else {
            kursi[baris-1][kolom-1] = 1;
            kursiDipilih = 1;
            
            /* Menyimpan kelas yang dipilih ke data pemesanan penumpang */
            for(int i = 0; i < pesananSekarang.jumlah_penumpang; i++) {
                sprintf(pesananSekarang.kursi[i].kelas, "%s", namaKelas);
                sprintf(pesananSekarang.kursi[i].nomor_kursi, "%d%c", baris, 'A' + kolom - 1);
            }

            printf("\nKursi berhasil dipilih!\n");
            printf("Nomor Kursi: %d%c (%s)\n", baris, 'A' + kolom - 1, namaKelas);
        }

        printf("\nPilih kursi lagi? (1. Ya / 0. Selesai): ");
        if (scanf("%d", &pilihan) != 1) {
            bersihkanInput();
            break;
        }

    } while (pilihan == 1);

    printf("\n====================================\n");
    printf("       PEMILIHAN KURSI SELESAI\n");
    printf("====================================\n");
}