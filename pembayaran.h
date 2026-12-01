void pembayaran() {
    int bayar, metode, konfirmasi;
    float hargaSatuan = 0, total = 0;

    /* Validasi apakah tahapan sebelumnya sudah diselesaikan */
    if (dataPenumpangSiap == 0 || keretaDipilih == 0 || kursiDipilih == 0) {
        printf("\nSilakan lengkapi Data Penumpang, Pilih Kereta, dan Pilih Kursi terlebih dahulu!\n");
        return;
    }

    /* Mengambil harga otomatis berdasarkan kelas yang dipilih di menu kursi */
    if (bandingString(pesananSekarang.kursi[0].kelas, "Ekonomi")) {
        hargaSatuan = pesananSekarang.kereta.harga_ekonomi;
    } 
    else if (bandingString(pesananSekarang.kursi[0].kelas, "Bisnis")) {
        hargaSatuan = pesananSekarang.kereta.harga_bisnis;
    } 
    else if (bandingString(pesananSekarang.kursi[0].kelas, "Eksekutif")) {
        hargaSatuan = pesananSekarang.kereta.harga_eksekutif;
    }

    total = hargaSatuan * pesananSekarang.jumlah_penumpang;
    pesananSekarang.total_harga = total;

    printf("\n===== PERHITUNGAN HARGA DAN PEMBAYARAN =====\n");
    printf("Nama Pemesan : %s\n", pesananSekarang.penumpang[0].nama);
    printf("Rute         : %s - %s\n", pesananSekarang.kereta.stasiun_asal, pesananSekarang.kereta.stasiun_tujuan);
    printf("Kereta       : %s\n", pesananSekarang.kereta.nama_kereta);
    printf("Kelas        : %s\n", pesananSekarang.kursi[0].kelas);
    printf("Tanggal      : %s\n", pesananSekarang.kereta.tanggal);
    printf("Jumlah       : %d orang\n", pesananSekarang.jumlah_penumpang);
    printf("Total Harga  : Rp%.0f\n", total);

    printf("\nLanjut bayar? (1. Ya / 2. Tidak): ");
    if (scanf("%d", &konfirmasi) != 1) {
        printf("Input tidak valid!\n");
        bersihkanInput();
        return;
    }
    if (konfirmasi != 1) return;

    printf("\n===== METODE PEMBAYARAN =====\n");
    printf("1. QRIS\n2. Transfer Bank\n3. E-Wallet\n");
    printf("Pilihan: ");
    
    if (scanf("%d", &bayar) != 1) {
        printf("Input harus berupa angka!\n");
        bersihkanInput();
        return;
    }

    if (bayar == 1) {
        printf("\nQRIS SIMULASI [QR CODE]\n");
        sprintf(pesananSekarang.metode_pembayaran, "QRIS");
    }
    else if (bayar == 2) {
        printf("\nPILIH BANK\n1. BCA\n2. BRI\n3. BNI\n4. Mandiri\n");
        printf("Pilihan: ");
        if (scanf("%d", &metode) != 1 || metode < 1 || metode > 4) {
            printf("Pilihan bank tidak valid!\n");
            bersihkanInput();
            return;
        }

        printf("Nomor VA: 88081234567890\n");
        sprintf(pesananSekarang.metode_pembayaran, "Transfer Bank");
    }
    else if (bayar == 3) {
        printf("\nPILIH E-WALLET\n1. DANA\n2. OVO\n3. GoPay\n4. ShopeePay\n");
        printf("Pilihan: ");
        if (scanf("%d", &metode) != 1 || metode < 1 || metode > 4) {
            printf("Pilihan e-wallet tidak valid!\n");
            bersihkanInput();
            return;
        }

        printf("Nomor pembayaran: 081234567890\n");
        sprintf(pesananSekarang.metode_pembayaran, "E-Wallet");
    }
    else {
        printf("Pilihan pembayaran tidak tersedia!\n");
        return;
    }

    printf("Total pembayaran: Rp%.0f\n", total);
    printf("\n1. Sudah bayar\n2. Belum bayar\nPilihan: ");
    if (scanf("%d", &konfirmasi) != 1) {
        printf("Input tidak valid!\n");
        bersihkanInput();
        return;
    }

    if (konfirmasi == 1) {
        pembayaranSiap = 1;
        sprintf(pesananSekarang.status_pembayaran, "LUNAS");
        
        printf("\n===== E-TICKET KERETA =====\n");
        printf("Nama   : %s\n", pesananSekarang.penumpang[0].nama);
        printf("Rute   : %s - %s\n", pesananSekarang.kereta.stasiun_asal, pesananSekarang.kereta.stasiun_tujuan);
        printf("Kereta : %s (%s)\n", pesananSekarang.kereta.nama_kereta, pesananSekarang.kursi[0].kelas);
        printf("Tanggal: %s\n", pesananSekarang.kereta.tanggal);
        printf("Total  : Rp%.0f\n", total);
        printf("Status : LUNAS (SIMULASI)\n");
        printf("===========================\n");
    } else {
        sprintf(pesananSekarang.status_pembayaran, "BELUM LUNAS");
        printf("\nPembayaran belum selesai.\n");
    }
}