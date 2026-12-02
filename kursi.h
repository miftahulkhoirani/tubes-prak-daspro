int status_kursi_global[5][21] = {0};

void pilih_kelas_dan_kursi(struct KursiInfo *ptr, int *total_harga_ref, int id_kereta, char *nama_kereta) {
    int pilih_kelas;
    
    printf("\n=== 3. PEMILIHAN KELAS & KURSI ===\n");
    printf("1. Ekonomi   (Harga Normal)\n");
    printf("2. Bisnis    (+ Rp 100.000 / tiket)\n");
    printf("3. Eksekutif (+ Rp 250.000 / tiket)\n");

    while (1) {
        printf("Pilih Kelas (1-3): ");
        if (input_angka_aman(1, 3, &pilih_kelas) == 0) {
            printf("[ERROR] Pilihan kelas tidak valid! Masukkan angka murni 1 - 3.\n");
            continue;
        }

        if (pilih_kelas == 1) {
            salin_teks((*ptr).kelas, "Ekonomi");
        } else if (pilih_kelas == 2) {
            salin_teks((*ptr).kelas, "Bisnis");
            *total_harga_ref += 100000;
        } else {
            salin_teks((*ptr).kelas, "Eksekutif");
            *total_harga_ref += 250000;
        }
        break;
    }

    while (1) {
        printf("Jumlah Tiket (1-4): ");
        if (input_angka_aman(1, 4, &(*ptr).jumlah_tiket) == 0) {
            printf("[ERROR] Jumlah tiket minimal 1 dan maksimal 4 (angka murni)!\n");
            continue;
        }
        break;
    }

    *total_harga_ref = (*total_harga_ref) * (*ptr).jumlah_tiket;

    // Perulangan memilih kursi sebanyak jumlah tiket
    for (int k = 0; k < (*ptr).jumlah_tiket; k++) {
        printf("\nDenah Kursi Kereta %s ([XX] = Terisi):\n", nama_kereta);
        for (int i = 1; i <= 20; i++) {
            if (status_kursi_global[id_kereta][i] == 1) {
                printf("[XX] ");
            } else {
                printf("[%02d] ", i);
            }
            if (i % 4 == 0) printf("\n");
        }

        int kursi;
        while (1) {
            printf("Pilih Nomor Kursi ke-%d (1-20): ", k + 1);
            if (input_angka_aman(1, 20, &kursi) == 0) {
                printf("[ERROR] Nomor kursi tidak valid! Masukkan angka murni 1 - 20.\n");
                continue;
            }

            int sudah_dipilih = 0;
            for (int j = 0; j < k; j++) {
                if ((*ptr).nomor_kursi[j] == kursi) {
                    sudah_dipilih = 1;
                    break;
                }
            }

            if (sudah_dipilih) {
                printf("[ERROR] Kursi %02d sudah kamu pilih untuk tiket lain dalam pesanan ini!\n", kursi);
            } else if (status_kursi_global[id_kereta][kursi] == 0) {
                (*ptr).nomor_kursi[k] = kursi;
                status_kursi_global[id_kereta][kursi] = 1;
                break;
            } else {
                printf("[ERROR] Kursi %02d sudah terisi oleh penumpang lain!\n", kursi);
            }
        }
    }
}