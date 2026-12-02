int proses_pembayaran(struct Tiket *ptr) {
    printf("\n=== 4. PEMBAYARAN & KONFIRMASI ===\n");
    printf("Kereta       : %s (%s)\n", (*ptr).kereta.nama_kereta, (*ptr).kursi.kelas);
    printf("Jumlah Tiket : %d\n", (*ptr).kursi.jumlah_tiket);
    printf("Total Tagihan: Rp %d\n", (*ptr).pembayaran.total_harga);
    printf("----------------------------------\n");
    printf("Metode Pembayaran:\n");
    printf("1. Transfer Virtual Account\n");
    printf("2. E-Wallet (QRIS)\n");
    printf("3. Tunai di Loket\n");

    int metode;
    while (1) {
        printf("Pilih Metode (1-3): ");
        if (input_angka_aman(1, 3, &metode) == 0) {
            printf("[ERROR] Pilih metode angka murni 1 sampai 3!\n");
            continue;
        }

        if (metode == 1) salin_teks((*ptr).pembayaran.metode_bayar, "Virtual Account");
        else if (metode == 2) salin_teks((*ptr).pembayaran.metode_bayar, "QRIS");
        else salin_teks((*ptr).pembayaran.metode_bayar, "Tunai Loket");
        break;
    }

    int uang_bayar;
    while (1) {
        printf("Masukkan Nominal Pembayaran (Rp): ");
        if (input_angka_aman((*ptr).pembayaran.total_harga, 2000000000, &uang_bayar) == 0) {
            printf("[ERROR] Nominal pembayaran harus berupa angka murni dan minimal Rp %d!\n", (*ptr).pembayaran.total_harga);
            continue;
        }
        
        int kembalian = uang_bayar - (*ptr).pembayaran.total_harga;
        printf("\n[SUKSES] Pembayaran Berhasil! Kembalian: Rp %d\n", kembalian);
        (*ptr).status = 1;
        break;
    }

    printf("\n=========================================\n");
    printf("          E-TICKET KERETA API            \n");
    printf("=========================================\n");
    printf("Kode Booking : KAI-%d\n", (*ptr).id_tiket);
    printf("Nama         : %s\n", (*ptr).penumpang.nama);
    printf("NIK          : %s\n", (*ptr).penumpang.nik);
    printf("Kereta       : %s (%s)\n", (*ptr).kereta.nama_kereta, (*ptr).kursi.kelas);
    printf("Rute & Jam   : %s | %s WIB\n", (*ptr).kereta.rute, (*ptr).kereta.jam);
    printf("Kursi / Jml  : ");
    for (int j = 0; j < (*ptr).kursi.jumlah_tiket; j++) {
        printf("No. %02d", (*ptr).kursi.nomor_kursi[j]);
        if (j < (*ptr).kursi.jumlah_tiket - 1) printf(", ");
    }
    printf(" (%d Tiket)\n", (*ptr).kursi.jumlah_tiket);
    printf("Total Bayar  : Rp %d (%s)\n", (*ptr).pembayaran.total_harga, (*ptr).pembayaran.metode_bayar);
    printf("Status       : LUNAS / AKTIF\n");
    printf("=========================================\n");

    return 1;
}