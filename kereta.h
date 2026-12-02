void pilih_kereta(struct JadwalKereta *ptr, int *harga_dasar_ref) {
    struct JadwalKereta daftar[4] = {
        {1, "Sri Lelawangsa", "Medan - Binjai", "08:30", 15000},
        {2, "Siantar Ekspres", "Medan - Pematangsiantar", "07:20", 25000},
        {3, "Putri Deli", "Medan - Tanjung Balai", "09:10", 35000},
        {4, "Sribilah Utama", "Medan - Rantau Prapat", "10:15", 110000}
    };

    printf("\n=== 2. JADWAL & PENCARIAN KERETA (SUMATERA UTARA) ===\n");
    printf("-------------------------------------------------------------------------\n");
    printf("No | Nama Kereta        | Rute                      | Jam   | Harga Dasar\n");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < 4; i++) {
        printf("%-2d | %-18s | %-25s | %-5s | Rp %d\n", 
               daftar[i].id, daftar[i].nama_kereta, daftar[i].rute, daftar[i].jam, daftar[i].harga_dasar);
    }
    printf("-------------------------------------------------------------------------\n");

    int pilihan;
    while (1) {
        printf("Pilih Nomor Kereta (1-4): ");
        if (input_angka_aman(1, 4, &pilihan) == 0) {
            printf("[ERROR] Masukkan angka murni antara 1 sampai 4 tanpa huruf!\n");
            continue;
        }

        int idx = pilihan - 1;
        (*ptr).id = daftar[idx].id;
        salin_teks((*ptr).nama_kereta, daftar[idx].nama_kereta);
        salin_teks((*ptr).rute, daftar[idx].rute);
        salin_teks((*ptr).jam, daftar[idx].jam);
        (*ptr).harga_dasar = daftar[idx].harga_dasar;
        
        *harga_dasar_ref = daftar[idx].harga_dasar;
        break;
    }
}