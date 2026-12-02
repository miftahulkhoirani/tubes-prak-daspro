void bersihkan_buffer() {
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void salin_teks(char *tujuan, char *sumber) {
    int i = 0;
    while (*(sumber + i) != '\0') {
        *(tujuan + i) = *(sumber + i);
        i++;
    }
    *(tujuan + i) = '\0';
}

int panjang_teks(char *teks) {
    int len = 0;
    while (*(teks + len) != '\0') {
        len++;
    }
    return len;
}

int cek_angka_semua(char *teks) {
    int i = 0;
    if (teks[0] == '\0') return 0;
    while (teks[i] != '\0') {
        if (teks[i] < '0' || teks[i] > '9') {
            return 0;
        }
        i++;
    }
    return 1;
}

int input_angka_aman(int min, int max, int *hasil) {
    char buffer[100];
    scanf(" %[^\n]", buffer);
    bersihkan_buffer();

    if (cek_angka_semua(buffer) == 0) {
        return 0; 
    }

    int nilai = 0;
    int i = 0;
    while (buffer[i] != '\0') {
        nilai = (nilai * 10) + (buffer[i] - '0');
        i++;
    }

    if (nilai < min || nilai > max) {
        return 0; 
    }

    *hasil = nilai;
    return 1; 
}

void input_data_penumpang(struct DataPenumpang *ptr) {
    printf("\n=== 1. INPUT DATA PENUMPANG ===\n");
    
    while (1) {
        printf("Masukkan Nama Lengkap : ");
        scanf(" %[^\n]", (*ptr).nama);
        bersihkan_buffer();
        if (panjang_teks((*ptr).nama) >= 3) {
            break;
        }
        printf("[ERROR] Nama minimal 3 karakter!\n");
    }

    while (1) {
        printf("Masukkan NIK (16 digit): ");
        scanf(" %[^\n]", (*ptr).nik);
        bersihkan_buffer();
        if (cek_angka_semua((*ptr).nik) == 1 && panjang_teks((*ptr).nik) == 16) {
            break;
        }
        printf("[ERROR] NIK harus berupa angka murni dan tepat 16 digit!\n");
    }

    while (1) {
        printf("Masukkan No. HP        : ");
        scanf(" %[^\n]", (*ptr).no_hp);
        bersihkan_buffer();
        int p = panjang_teks((*ptr).no_hp);
        if (cek_angka_semua((*ptr).no_hp) == 1 && p >= 10 && p <= 13) {
            break;
        }
        printf("[ERROR] Nomor HP harus berupa angka murni (10-13 digit)!\n");
    }
}