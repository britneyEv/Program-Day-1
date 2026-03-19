#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char nama [50];
    int jumlah;
} Item;

int main() {
    Item item;
    FILE *fp;
    int pilihan;

    printf ("===== Program Shopping List =====\n");
    while(1) {
        printf("1. Tambah Item\n");
        printf("2. Tampilkan Shopping List\n");
        printf("3. Keluar\n");
        printf("Pilihan = ");
        scanf("%d", &pilihan);
        getchar(); 

        if(pilihan == 1) {
            fp = fopen("ShoppingList.txt", "a");
            printf("Masukkan nama item = ");
            fgets(item.nama, sizeof(item.nama), stdin);

            for (int i = 0; item.nama[i] != '\0'; i++) {
                if (item.nama[i] == '\n') {
                    item.nama[i] = '\0';
                    break;
                }
            }

            printf("Masukkan jumlah item = ");
            scanf("%d", &item.jumlah);
            getchar ();

            fprintf(fp,"%s %d\n", item.nama, item.jumlah);
            fclose(fp);
            printf("Item ditambahkan.\n");
        }
        else if (pilihan == 2) {
            fp = fopen("ShoppingList.txt", "r");
            if (fp == NULL) {
                printf("Tidak ada data shopping list.\n");
            } else {
                printf("\n== Daftar Shopping List ==\n");

                char line [50];
                while(fgets(line, sizeof(line), fp) != NULL) {
                    printf("%s", line);
                }
                fclose(fp);
            }
        }
        else if(pilihan == 3) {
            printf("Program selesai.\n");
            break;
        }
    }
return 0;
}