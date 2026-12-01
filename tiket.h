#include <stdio.h>

int main() {
    int asal, tujuan, kereta, kelas, jumlah;
    int bayar, metode, konfirmasi, harga, total;
    char nama[50], tanggal[20];

    char *kota[] = {"Medan", "Binjai", "Kisaran",
                    "Tebing Tinggi", "Siantar"};
    char *keretaNama[] = {"Sribilah", "Putri Deli",
                          "Siantar Ekspres"};

    printf("\n===== RAIL TICKET BOOKING =====\n");

    printf("\nPILIH KOTA ASAL\n");
    for (int i = 0; i < 5; i++)
        printf("%d. %s\n", i + 1, kota[i]);
    printf("Pilihan: ");
    scanf("%d", &asal);

    if (asal < 1 || asal > 5) return 0;

    printf("\nPILIH KOTA TUJUAN\n");
    for (int i = 0; i < 5; i++)
        if (i != asal - 1)
            printf("%d. %s\n", i + 1, kota[i]);
    printf("Pilihan: ");
    scanf("%d", &tujuan);

    if (tujuan < 1 || tujuan > 5 || tujuan == asal)
        return 0;

    printf("\nTanggal (DD-MM-YYYY): ");
    scanf("%19s", tanggal);

    printf("\nPILIH KERETA\n");
    for (int i = 0; i < 3; i++)
        printf("%d. %s\n", i + 1, keretaNama[i]);
    printf("Pilihan: ");
    scanf("%d", &kereta);

    if (kereta < 1 || kereta > 3) return 0;

    printf("\nPILIH KELAS\n");
    printf("1. Ekonomi   Rp50000\n");
    printf("2. Bisnis    Rp100000\n");
    printf("3. Eksekutif Rp150000\n");
    printf("Pilihan: ");
    scanf("%d", &kelas);

    if (kelas == 1) harga = 50000;
    else if (kelas == 2) harga = 100000;
    else if (kelas == 3) harga = 150000;
    else return 0;

    printf("Jumlah penumpang: ");
    scanf("%d", &jumlah);

    if (jumlah < 1 || jumlah > 10) return 0;

    printf("Nama pemesan: ");
    scanf(" %49[^\n]", nama);

    total = harga * jumlah;

    printf("\n===== RINGKASAN PESANAN =====\n");
    printf("Nama   : %s\n", nama);
    printf("Rute   : %s - %s\n", kota[asal-1], kota[tujuan-1]);
    printf("Kereta : %s\n", keretaNama[kereta-1]);
    printf("Tanggal: %s\n", tanggal);
    printf("Jumlah : %d orang\n", jumlah);
    printf("Total  : Rp%d\n", total);

    printf("\nLanjut bayar? (1.Ya / 2.Tidak): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) return 0;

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

        if (metode < 1 || metode > 4) return 0;

        printf("Nomor VA: 88081234567890\n");
    }
    else if (bayar == 3) {
        printf("\nPILIH E-WALLET\n1. DANA\n2. OVO\n3. GoPay\n4. ShopeePay\n");
        printf("Pilihan: ");
        scanf("%d", &metode);

        if (metode < 1 || metode > 4) return 0;

        printf("Nomor pembayaran: 081234567890\n");
    }
    else return 0;

    printf("Total pembayaran: Rp%d\n", total);
    printf("\n1. Sudah bayar\n2. Belum bayar\nPilihan: ");
    scanf("%d", &konfirmasi);

    if (konfirmasi == 1) {
        printf("\n===== E-TICKET KERETA =====\n");
        printf("Nama   : %s\n", nama);
        printf("Rute   : %s - %s\n", kota[asal-1], kota[tujuan-1]);
        printf("Kereta : %s\n", keretaNama[kereta-1]);
        printf("Tanggal: %s\n", tanggal);
        printf("Total  : Rp%d\n", total);
        printf("Status : LUNAS (SIMULASI)\n");
        printf("===========================\n");
    } else {
        printf("\nPembayaran belum selesai.\n");
    }

    return 0;
}
