void inputPenumpang() {
    int i;

    printf("\n--- DATA PENUMPANG ---\n");
    printf("Jumlah penumpang (1-%d): ", MAX_PENUMPANG);
    if (scanf("%d", &pesananSekarang.jumlah_penumpang) != 1 ||
        pesananSekarang.jumlah_penumpang < 1 ||
        pesananSekarang.jumlah_penumpang > MAX_PENUMPANG) {
        printf("Jumlah penumpang tidak valid.\n");
        bersihkanInput();
        pesananSekarang.jumlah_penumpang = 0;
        dataPenumpangSiap = 0;
        return;
    }

    for (i = 0; i < pesananSekarang.jumlah_penumpang; i++) {
        printf("\nPenumpang ke-%d\n", i + 1);
        printf("Nama: ");
        scanf(" %49[^\n]", pesananSekarang.penumpang[i].nama);
        printf("NIK: ");
        scanf(" %19s", pesananSekarang.penumpang[i].nik);
        printf("Umur: ");
        if (scanf("%d", &pesananSekarang.penumpang[i].umur) != 1 ||
            pesananSekarang.penumpang[i].umur < 0) {
            printf("Umur tidak valid. Silakan ulangi input data penumpang.\n");
            bersihkanInput();
            dataPenumpangSiap = 0;
            return;
        }
    }

    dataPenumpangSiap = 1;
    pembayaranSiap = 0;
    kursiDipilih = 0;
    printf("Data penumpang berhasil disimpan sementara.\n");
}
