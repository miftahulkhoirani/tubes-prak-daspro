#include <stdio.h>

/* DATA STASIUN */
char *stasiun[] = {
    "Medan",
    "Binjai",
    "Kisaran",
    "Tebing Tinggi",
    "Pematangsiantar"
};

/* MEMBANDINGKAN DUA TEKS TANPA string.h */
int bandingString(char a[], char b[]) {
    int i = 0;

    while (a[i] == b[i] && a[i] != '\0') {
        i++;
    }

    return a[i] == b[i];
}

/* PENCARIAN KERETA DAN JADWAL */
void cariKereta() {
    int asal, tujuan;
    int pilihan, jumlah = 0;
    int indeks[6];
    char tanggal[20];

    /* DATA JADWAL KERETA */
    struct Kereta jadwal[] = {
        {1, "Sribilah", "Medan", "Kisaran", "", "07:00", "10:30", 50000, 100000, 150000},
        {2, "Sribilah", "Medan", "Tebing Tinggi", "", "07:00", "09:15", 45000, 90000, 135000},
        {3, "Putri Deli", "Medan", "Kisaran", "", "10:00", "13:20", 50000, 100000, 150000},
        {4, "Putri Deli", "Medan", "Tebing Tinggi", "", "10:00", "12:15", 45000, 90000, 135000},
        {5, "Siantar Ekspres", "Medan", "Pematangsiantar", "", "13:00", "17:00", 40000, 80000, 120000},
        {6, "Siantar Ekspres", "Medan", "Tebing Tinggi", "", "13:00", "15:15", 35000, 70000, 105000}
    };

    if (dataPenumpangSiap == 0) {
        printf("\nSilakan isi data penumpang terlebih dahulu!\n");
        return;
    }

    printf("\n===== PENCARIAN KERETA =====\n");

    /* MEMILIH STASIUN ASAL */
    printf("\nPILIH STASIUN ASAL\n");

    for (int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, stasiun[i]);
    }

    printf("Pilihan: ");
    if (scanf("%d", &asal) != 1) {
        printf("Input harus berupa angka!\n");
        bersihkanInput();
        return;
    }

    if (asal < 1 || asal > 5) {
        printf("Pilihan stasiun tidak valid!\n");
        return;
    }

    /* MEMILIH STASIUN TUJUAN */
    printf("\nPILIH STASIUN TUJUAN\n");

    for (int i = 0; i < 5; i++) {
        if (i != asal - 1) {
            printf("%d. %s\n", i + 1, stasiun[i]);
        }
    }

    printf("Pilihan: ");
    if (scanf("%d", &tujuan) != 1) {
        printf("Input harus berupa angka!\n");
        bersihkanInput();
        return;
    }

    if (tujuan < 1 || tujuan > 5 || tujuan == asal) {
        printf("Pilihan stasiun tidak valid!\n");
        return;
    }

    /* MEMASUKKAN TANGGAL */
    printf("\nTanggal keberangkatan (DD-MM-YYYY): ");
    scanf("%19s", tanggal);

    /* MENAMPILKAN JADWAL YANG SESUAI */
    printf("\n===== JADWAL KERETA =====\n");
    printf("Asal   : %s\n", stasiun[asal - 1]);
    printf("Tujuan : %s\n", stasiun[tujuan - 1]);
    printf("Tanggal: %s\n", tanggal);

    for (int i = 0; i < 6; i++) {
        if (bandingString(jadwal[i].stasiun_asal, stasiun[asal - 1]) &&
            bandingString(jadwal[i].stasiun_tujuan, stasiun[tujuan - 1])) {

            indeks[jumlah] = i;
            jumlah++;

            printf("\n%d. %s\n", jumlah, jadwal[i].nama_kereta);
            printf("   Jam Berangkat : %s\n", jadwal[i].jam_berangkat);
            printf("   Jam Tiba      : %s\n", jadwal[i].jam_tiba);
            printf("   Harga Ekonomi : Rp%.0f\n", jadwal[i].harga_ekonomi);
            printf("   Harga Bisnis  : Rp%.0f\n", jadwal[i].harga_bisnis);
            printf("   Harga Eksekutif: Rp%.0f\n", jadwal[i].harga_eksekutif);
        }
    }

    if (jumlah == 0) {
        printf("\nMaaf, jadwal kereta untuk rute tersebut belum tersedia.\n");
        return;
    }

    /* MEMILIH KERETA */
    printf("\nPilih nomor kereta: ");
    if (scanf("%d", &pilihan) != 1) {
        printf("Input harus berupa angka!\n");
        bersihkanInput();
        return;
    }

    if (pilihan < 1 || pilihan > jumlah) {
        printf("Pilihan kereta tidak valid!\n");
        return;
    }

    /* MENYIMPAN KERETA KE DATA PEMESANAN */
    pesananSekarang.kereta = jadwal[indeks[pilihan - 1]];

    for (int i = 0; tanggal[i] != '\0'; i++) {
        pesananSekarang.kereta.tanggal[i] = tanggal[i];
        pesananSekarang.kereta.tanggal[i + 1] = '\0';
    }

    keretaDipilih = 1;
    kursiDipilih = 0;
    pembayaranSiap = 0;

    printf("\n===== KERETA BERHASIL DIPILIH =====\n");
    printf("Nama Kereta    : %s\n", pesananSekarang.kereta.nama_kereta);
    printf("Stasiun Asal   : %s\n", pesananSekarang.kereta.stasiun_asal);
    printf("Stasiun Tujuan : %s\n", pesananSekarang.kereta.stasiun_tujuan);
    printf("Tanggal        : %s\n", pesananSekarang.kereta.tanggal);
    printf("Jam Berangkat  : %s\n", pesananSekarang.kereta.jam_berangkat);
    printf("Jam Tiba       : %s\n", pesananSekarang.kereta.jam_tiba);
}
