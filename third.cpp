#include <stdio.h>

struct mahasiswa {
    float Tugas;
    float UTS; 
    float UAS;
    float nAkhir;
    char predikat;
};

float nilaiAkhir (float Tugas, float UTS, float UAS) {
    return 0.3 * Tugas + 0.3 * UTS + 0.4 * UAS;
}

float remedial (float nAkhir) {
    float nRemedial;
    if (nAkhir < 60) {
        printf ("Nilai remedial = ");
        scanf ("%f", &nRemedial);

        if (nRemedial > nAkhir) {
            return nRemedial;
        }
    }
return nAkhir;
}

char predikat (float nAkhir) {
    if (nAkhir >= 80){
       return 'A';
    }
	else if (nAkhir >= 70 && nAkhir <= 79){
        return 'B';
    }
    else if (nAkhir >= 60 && nAkhir <=69){
        return 'C';
    }
    else {
        return 'D';
    }
}

float rataRata (int n, struct mahasiswa mhs[]) {
    int i;
    float nTotal = 0;

    for (i = 0; i < n; i++) {
        nTotal = nTotal + mhs[i].nAkhir;
    }
    return nTotal / n;
}

void n_Max_Min (int n, float *max, float *min, struct mahasiswa mhs[]) {

    int i;
    *max = mhs[0].nAkhir;
    *min = mhs[0].nAkhir;

    for (i = 1; i < n; i++) {
        if (mhs[i].nAkhir > *max) {
            *max = mhs[i].nAkhir;
        }

        if (mhs[i].nAkhir < *min) {
            *min = mhs[i].nAkhir;
        }
    }
}

void totalPredikat (int n, struct mahasiswa mhs[], int *A, int *B, int *C, int *D) { 
    int i;
    *A = *B = *C = *D = 0;  
    for (i = 0; i < n; i++) {

        if (mhs[i].predikat == 'A') 
            (*A)++;

        if (mhs[i].predikat == 'B') 
            (*B)++;

        if (mhs[i].predikat == 'C') 
            (*C)++;

        if (mhs[i].predikat == 'D') 
            (*D)++;
    }
}

int main() {

    struct mahasiswa mhs[10];
    int n, i;

    printf ("===== Sistem Rekap Nilai =====");
    printf("Jumlah mahasiswa = ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {

        printf("\nMahasiswa ke-%d\n", i+1);

        printf("Nilai Tugas = ");
        scanf("%f", &mhs[i].Tugas);

        printf("Nilai UTS = ");
        scanf("%f", &mhs[i].UTS);

        printf("Nilai UAS = ");
        scanf("%f", &mhs[i].UAS);

        mhs[i].nAkhir = nilaiAkhir(mhs[i].Tugas, mhs[i].UTS, mhs[i].UAS);

        mhs[i].nAkhir = remedial(mhs[i].nAkhir);

        mhs[i].predikat = predikat(mhs[i].nAkhir);
    }

    float rata = rataRata(n, mhs);

    float max, min;
    n_Max_Min(n, &max, &min, mhs);

    int A, B, C, D;
    totalPredikat(n, mhs, &A, &B, &C, &D);

    printf("\n=== Rekap Nilai ===\n");
    printf("Rata-rata kelas = %.2f\n", rata);
    printf("Nilai tertinggi = %.2f\n", max);
    printf("Nilai terendah = %.2f\n", min);

    printf("\n=== Jumlah Predikat ===\n");
    printf("A = %d\n", A);
    printf("B = %d\n", B);
    printf("C = %d\n", C);
    printf("D = %d\n", D);

}