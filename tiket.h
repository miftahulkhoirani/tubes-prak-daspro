void pembayaran() {
    int kelas;
    int bayar, metode, konfirmasi, harga, total;

    /* Validasi apakah data penumpang dan kereta sudah diisi */
    if (dataPenumpangSiap == 0 || keretaDipilih == 0) {
        printf("\nSilakan isi data penumpang dan pilih kereta terlebih dahulu!\n");
        return;
    }

    printf("\n===== PERHITUNGAN HARGA DAN PEMBAYARAN =====\n");
    printf("Nama Pemesan : %s\n", pesananSekarang.penumpang[0].nama);
    printf("Rute         : %s - %s\n", pesananSekarang.kereta.stasiun_asal, pesananSekarang.kereta.stasiun_tujuan);
    printf("Kereta       : %s\n", pesananSekarang.kereta.nama_kereta);
    printf("Tanggal      : %s\n", pesananSekarang.kereta.tanggal);
    printf("Jumlah       : %d orang\n", pesananSekarang.jumlah_penumpang);

    printf("\nPILIH KELAS\n");
    printf("1. Ekonomi   (Rp%.0f)\n", pesananSekarang.kereta.harga_ekonomi);
    printf("2. Bisnis    (Rp%.0f)\n", pesananSekarang.kereta.harga_bisnis);
    printf("3. Eksekutif (Rp%.0f)\n", pesananSekarang.kereta.harga_eksekutif);
    printf("Pilihan: ");
    scanf("%d", &kelas);

    if (kelas == 1) {
        harga = pesananSekarang.kereta.harga_ekonomi;
    }
    else if (kelas == 2) {
        harga = pesananSekarang.kereta.harga_bisnis;
    }
    else if (kelas == 3) {
        harga = pesananSekarang.kereta.harga_eksekutif;
    }
    else {
        printf("Pilihan kelas tidak valid!\n");
        return;
    }

    total = harga * pesananSekarang.jumlah_penumpang;
    pesananSekarang.total_harga = total;

    printf("\n===== RINGKASAN PESANAN =====\n");
    printf("Total Harga : Rp%d\n", total);

    printf("\nLanjut bayar? (1.Ya / 2.Tidak): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) return;

    printf("\n===== METODE PEMBAYARAN =====\n");
    printf("1. QRIS\n2. Transfer Bank\n3. E-Wallet\n");
    printf("Pilihan: ");
    scanf("%d", &bayar);

    if (bayar == 1) {
        printf("\nQRIS SIMULASI [QR CODE]\n");
    }
    else if (bayar == 2) {
        printf("\nPILIH BANK\n1. BCA\n2. BRI\n3. BNI\n4. Mandiri\n");
        printf("Pilihan: ");
        scanf("%d", &metode);

        if (metode < 1 || metode > 4) return;

        printf("Nomor VA: 88081234567890\n");
    }
    else if (bayar == 3) {
        printf("\nPILIH E-WALLET\n1. DANA\n2. OVO\n3. GoPay\n4. ShopeePay\n");
        printf("Pilihan: ");
        scanf("%d", &metode);

        if (metode < 1 || metode > 4) return;

        printf("Nomor pembayaran: 081234567890\n");
    }
    else return;

    printf("Total pembayaran: Rp%d\n", total);
    printf("\n1. Sudah bayar\n2. Belum bayar\nPilihan: ");
    scanf("%d", &konfirmasi);

    if (konfirmasi == 1) {
        pembayaranSiap = 1;
        printf("\n===== E-TICKET KERETA =====\n");
        printf("Nama   : %s\n", pesananSekarang.penumpang[0].nama);
        printf("Rute   : %s - %s\n", pesananSekarang.kereta.stasiun_asal, pesananSekarang.kereta.stasiun_tujuan);
        printf("Kereta : %s\n", pesananSekarang.kereta.nama_kereta);
        printf("Tanggal: %s\n", pesananSekarang.kereta.tanggal);
        printf("Total  : Rp%d\n", total);
        printf("Status : LUNAS (SIMULASI)\n");
        printf("===========================\n");
    } else {
        printf("\nPembayaran belum selesai.\n");
    }
}
