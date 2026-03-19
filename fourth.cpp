#include <stdio.h>

int tambah (int a, int b);
int kurang (int a, int b);
int kali (int a, int b);
float bagi (int a, int b);

int main() {
    int angka1, angka2;
    int operasi;
    char lanjutAtauTidak;

    do {
        printf("Masukkan angka pertama = ");
        scanf("%d", &angka1);
        printf("Masukkan angka kedua = ");
        scanf("%d", &angka2);

        printf("Masukkan operasi yang diinginkan (0 tambah, 1 kurang, 2 kali, 3 bagi) = ");
        scanf("%d", &operasi);

        switch (operasi) {
            case 0:
                printf("Hasil = %d + %d = %d\n", angka1, angka2, tambah(angka1, angka2));
                break;
            case 1:
                printf("Hasil = %d - %d = %d\n", angka1, angka2, kurang(angka1, angka2));
                break;
            case 2:
                printf("Hasil = %d x %d = %d\n", angka1, angka2, kali(angka1, angka2));
                break;
            case 3:
                if (angka2 == 0) {
                    printf("Tidak bisa dibagi dengan nol\n");
                } else {
                    printf("Hasil = %d / %d = %.2f\n", angka1, angka2, bagi(angka1, angka2));
                }
                break;
            default:
                printf("Pilihan operasi tidak memenuhi!\n");
        }

        printf("Apakah masih ingin melanjutkan program? (y or n) = ");
        scanf(" %c", &lanjutAtauTidak);
    } while (lanjutAtauTidak == 'y');
    printf("==Program selesai.==\n");
    return 0;
}

int tambah(int a, int b) {
    return a + b;
}
int kurang(int a, int b) {
    return a - b;
}
int kali(int a, int b) {
    return a * b;
}
float bagi(int a, int b) {
    return (float) a / b;
}