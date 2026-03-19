#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int secret, guess, attempts = 0;

    printf ("===== Game Tebak Angka 1-10 ===== \n");

    srand (time(NULL)); 
    secret = rand() % 10 + 1;


    do {
        printf ("Tebak angka = ");
        scanf ("%d", &guess);
        attempts++;

        if (guess == 99) break;

        if (guess < secret) {
            printf ("terlalu kecil \n");
        
        } else if (guess > secret) {
            printf ("terlalu besar \n");
        
        } else {
            printf ("Benar! Angkanya adalah %d \n", secret);
            printf ("Jumlah percobaan = %d \n", attempts++);
        }

    } while (guess != secret); //Tidak sama dengan

return 0;
}