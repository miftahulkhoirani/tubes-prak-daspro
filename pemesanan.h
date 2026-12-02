void hapus_newline(char *str) {
    int i = 0;
    while (str[i] != '\0' && str[i] != '\n' && str[i] != '\r') i++;
    str[i] = '\0';
}

void format_teks(char *sumber, char *tujuan, char c1, char c2) {
    int i = 0;
    while (sumber[i] != '\0') {
        tujuan[i] = (sumber[i] == c1) ? c2 : sumber[i];
        i++;
    }
    tujuan[i] = '\0';
}

int baca_database(struct Tiket daftar[]) {
    FILE *fp = fopen("database_tiket.txt", "r");
    if (!fp) return 0;

    int total = 0;
    char k_nama[30], k_rute[40], p_metode[20];
    while (fscanf(fp, "%d %49s %19s %19s %d %29s %39s %9s %14s %d",
        &daftar[total].id_tiket, daftar[total].penumpang.nama, daftar[total].penumpang.nik, daftar[total].penumpang.no_hp,
        &daftar[total].kereta.id, k_nama, k_rute, daftar[total].kereta.jam,
        daftar[total].kursi.kelas, &daftar[total].kursi.jumlah_tiket) == 10) {
        
        for (int j = 0; j < daftar[total].kursi.jumlah_tiket; j++) {
            fscanf(fp, "%d", &daftar[total].kursi.nomor_kursi[j]);
        }
        fscanf(fp, "%d %19s %d", &daftar[total].pembayaran.total_harga, p_metode, &daftar[total].status);

        format_teks(k_nama, daftar[total].kereta.nama_kereta, '_', ' ');
        format_teks(k_rute, daftar[total].kereta.rute, '_', ' ');
        format_teks(p_metode, daftar[total].pembayaran.metode_bayar, '_', ' ');
        total++;
    }
    fclose(fp);
    return total;
}

void tulis_database(struct Tiket daftar[], int total) {
    FILE *fp = fopen("database_tiket.txt", "w");
    if (!fp) return;

    for (int i = 0; i < total; i++) {
        char s_nama[30], s_rute[40], s_metode[20];
        format_teks(daftar[i].kereta.nama_kereta, s_nama, ' ', '_');
        format_teks(daftar[i].kereta.rute, s_rute, ' ', '_');
        format_teks(daftar[i].pembayaran.metode_bayar, s_metode, ' ', '_');

        fprintf(fp, "%d %s %s %s %d %s %s %s %s %d",
            daftar[i].id_tiket, daftar[i].penumpang.nama, daftar[i].penumpang.nik, daftar[i].penumpang.no_hp,
            daftar[i].kereta.id, s_nama, s_rute, daftar[i].kereta.jam,
            daftar[i].kursi.kelas, daftar[i].kursi.jumlah_tiket);

        for (int j = 0; j < daftar[i].kursi.jumlah_tiket; j++) {
            fprintf(fp, " %d", daftar[i].kursi.nomor_kursi[j]);
        }
        fprintf(fp, " %d %s %d\n", daftar[i].pembayaran.total_harga, s_metode, daftar[i].status);
    }
    fclose(fp);
}

void simpan_ke_file(struct Tiket tiket) {
    struct Tiket daftar[100];
    int total = baca_database(daftar);
    daftar[total] = tiket;
    tulis_database(daftar, total + 1);
}

int generate_id_tiket() {
    struct Tiket daftar[100];
    return 1001 + baca_database(daftar);
}

void muat_status_kursi() {
    struct Tiket daftar[100];
    int total = baca_database(daftar);
    for (int i = 0; i < total; i++) {
        if (daftar[i].status == 1) {
            for (int j = 0; j < daftar[i].kursi.jumlah_tiket; j++) {
                status_kursi_global[daftar[i].kereta.id][daftar[i].kursi.nomor_kursi[j]] = 1;
            }
        }
    }
}

void lihat_riwayat() {
    struct Tiket daftar[100];
    int total = baca_database(daftar);

    printf("\n=== RIWAYAT PEMESANAN TIKET ===\n");
    if (total == 0) {
        printf("Belum ada data pemesanan.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("-------------------------------------------------\n");
        printf("Kode Booking : KAI-%d\n", daftar[i].id_tiket);
        printf("Penumpang    : %s (NIK: %s)\n", daftar[i].penumpang.nama, daftar[i].penumpang.nik);
        printf("Kereta       : %s [%s]\n", daftar[i].kereta.nama_kereta, daftar[i].kursi.kelas);
        printf("Nomor Kursi  : ");
        for (int j = 0; j < daftar[i].kursi.jumlah_tiket; j++) {
            printf("No. %02d", daftar[i].kursi.nomor_kursi[j]);
            if (j < daftar[i].kursi.jumlah_tiket - 1) printf(", ");
        }
        printf(" (%d Tiket)\n", daftar[i].kursi.jumlah_tiket);
        printf("Rute & Jam   : %s (%s)\n", daftar[i].kereta.rute, daftar[i].kereta.jam);
        printf("Total Bayar  : Rp %d\n", daftar[i].pembayaran.total_harga);
        printf("Status       : %s\n", daftar[i].status == 1 ? "AKTIF" : "DIBATALKAN");
    }
    printf("-------------------------------------------------\n");
}

void batalkan_tiket() {
    struct Tiket daftar[100];
    int total = baca_database(daftar);

    printf("\n=== PEMBATALAN TIKET ===\n");
    if (total == 0) {
        printf("Database kosong, tidak ada tiket yang bisa dibatalkan.\n");
        return;
    }

    int cari_id;
    printf("Masukkan angka Kode Booking (contoh: 1001): ");
    if (input_angka_aman(1000, 99999, &cari_id) == 0) {
        printf("[ERROR] Kode booking harus berupa angka murni!\n");
        return;
    }

    int ditemukan = 0;
    for (int i = 0; i < total; i++) {
        if (daftar[i].id_tiket == cari_id) {
            ditemukan = 1;
            if (daftar[i].status == 0) {
                printf("[INFO] Tiket KAI-%d memang sudah dibatalkan sebelumnya.\n", cari_id);
            } else {
                daftar[i].status = 0;
                for (int j = 0; j < daftar[i].kursi.jumlah_tiket; j++) {
                    status_kursi_global[daftar[i].kereta.id][daftar[i].kursi.nomor_kursi[j]] = 0;
                }
                printf("[SUKSES] Tiket KAI-%d atas nama %s berhasil dibatalkan.\n", cari_id, daftar[i].penumpang.nama);
            }
            break;
        }
    }

    if (!ditemukan) {
        printf("[ERROR] Kode Booking KAI-%d tidak ditemukan!\n", cari_id);
        return;
    }

    tulis_database(daftar, total);
}