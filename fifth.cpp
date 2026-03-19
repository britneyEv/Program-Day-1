#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char jabatan [20];
    char username [20];
    int password;
} daftar_t, login_t;

typedef struct {
    char kode  [50];
    char nama [50];
    char kategori [50];
    int stok;
    int harga;
} barang_t;

barang_t listBarang [50];
int n_Barang = 0;

void bacaSemuaBarang() {
    FILE *infile = fopen("daftar_barang.txt", "r");
    if (!infile) {
        n_Barang = 0;
        return;
    }
    int i = 0;
    while (fscanf(infile, "%s %s %s %d %d", listBarang[i].kode, listBarang[i].nama,
                  listBarang[i].kategori, &listBarang[i].stok, &listBarang[i].harga) != EOF) {
                  i = i + 1;
    }
    n_Barang = i;
    fclose(infile);
}

void daftar() {
    FILE *outfile = fopen("daftarLogin_data.txt", "a");
    char jabatan[20], username[20];
    int password;
    printf("--- Masukkan Data ---\n");
    printf("Jabatan  = "); scanf("%s", jabatan);
    printf("Username = "); scanf("%s", username);
    printf("Password = "); scanf("%d", &password);
    fprintf(outfile, "%s %s %d\n", jabatan, username, password);
    fclose(outfile);
    printf("Daftar berhasil. Silahkan login dengan data yang sama.\n");
}

int login() {
    char jabatan[20], username[20];
    int password;
    char jabatan_file[20], username_file[20];
    int password_file;
    int berhasil = 0;

    do {
        FILE *infile = fopen("daftarLogin_data.txt", "r");
        if (!infile) {
            printf("File login tidak ditemukan.\n");
            return 0;
        }
        printf("=== Masukkan Data Login ===\n");
        printf("Jabatan  = "); scanf("%s", jabatan);
        printf("Username = "); scanf("%s", username);
        printf("Password = "); scanf("%d", &password);

        berhasil = 0;
        while (fscanf(infile, "%s %s %d", jabatan_file, username_file, &password_file) != EOF) {
            if (strcmp(jabatan, jabatan_file) == 0 && 
                strcmp(username, username_file) == 0 &&
                password == password_file) {
                berhasil = 1;
                printf("Login berhasil.\n");
                break; 
            }
        }
        fclose(infile);
        if (!berhasil) {
            printf("Data tidak ditemukan. Silakan coba lagi!\n\n");
        }
    } while (!berhasil);
    return 1;
}

void tambahBarang(char kodeBaru[], char namaBaru[],
                 char kategoriBaru[], int stokBaru, int hargaBaru) {
    bacaSemuaBarang();
    int duplikasi = 0;

    for (int i = 0; i < n_Barang; i++) {
        if (strcmp(listBarang[i].kode, kodeBaru) == 0) {
            duplikasi = 1;
            break;
        }
    }
    if (duplikasi == 1) {
        printf("Kode barang sudah ada.\n");
        return;
    }
    if (duplikasi == 0) {
        strcpy(listBarang[n_Barang].kode, kodeBaru);
        strcpy(listBarang[n_Barang].nama, namaBaru);
        strcpy(listBarang[n_Barang].kategori, kategoriBaru);
                listBarang[n_Barang].stok = stokBaru;
                listBarang[n_Barang].harga = hargaBaru;
        n_Barang = n_Barang + 1;
    }

    FILE *outfile = fopen("daftar_barang.txt", "w"); 
    if (!outfile) {
        printf("Gagal membuka file untuk menyimpan.\n");
        return;
    }
        for (int i = 0; i < n_Barang; i++) {
            fprintf(outfile, "%s %s %s %d %d\n",
            listBarang[i].kode, listBarang[i].nama, listBarang[i].kategori,
            listBarang[i].stok, listBarang[i].harga);
        }
    fclose(outfile);
    printf("Barang berhasil ditambahkan dan disimpan.\n");
}

void hapusBarang(char dicari[]) {
    bacaSemuaBarang();
    int ditemukan = 0;
    char namaDihapus[20];

    for (int i = 0; i < n_Barang; i++) {
        if (strcmp(listBarang[i].kode, dicari) == 0 || strcmp(listBarang[i].nama, dicari) == 0) {
            strcpy(namaDihapus, listBarang[i].nama);
            for (int j = i; j < n_Barang - 1; j++)
                listBarang[j] = listBarang[j + 1];
                n_Barang = n_Barang - 1;
                ditemukan = 1;
            break;
        }
    }
    if (!ditemukan) {
        printf("Barang tidak tersedia.\n");
        return;
    }
    FILE *outfile = fopen("daftar_barang.txt", "w");
    for (int i = 0; i < n_Barang; i++) {
        fprintf(outfile, "%s %s %s %d %d\n", listBarang[i].kode, listBarang[i].nama,
                  listBarang[i].kategori, listBarang[i].stok, listBarang[i].harga);
    }

    fclose(outfile);
    printf("%s berhasil dihapus.\n", namaDihapus);
}

void cariBarang(int tipePencarian, char dataDicari[]) {
    bacaSemuaBarang();
    int ditemukan = 0;
    for (int i = 0; i < n_Barang; i++) {
        if ((tipePencarian == 1 && strcmp (listBarang[i].kode, dataDicari) == 0) ||
            (tipePencarian == 2 && strcmp (listBarang[i].nama, dataDicari) == 0)) {
            printf("Barang ditemukan: %s, %s, %s, %d, %d\n", listBarang[i].kode, listBarang[i].nama,
                   listBarang[i].kategori, listBarang[i].stok, listBarang[i].harga);
            ditemukan = 1;
            break; 
        }
    }
    if (!ditemukan) {
        printf("Barang tidak tersedia.\n");
    }
}

void ubahData(char kodeBarang[], int pilihan) {
    bacaSemuaBarang();
    int ditemukan = 0;
    int tambah, kurang, hargaBaru;

    for (int i = 0; i < n_Barang; i++) {
        if (strcmp(listBarang[i].kode, kodeBarang) == 0) {
            ditemukan = 1;
            if (pilihan == 1) {
                int stokAwal = listBarang[i].stok;
                printf("Tambah stok = "); scanf("%d", &tambah);
                listBarang[i].stok += tambah;
                printf("Stok %d diubah menjadi %d\n", stokAwal, listBarang[i].stok);
            } 
            else if (pilihan == 2) {
                int stokAwal = listBarang[i].stok;
                printf("Kurangi stok = "); scanf("%d", &kurang);
                listBarang[i].stok -= kurang;
                printf("Stok %d berhasil diubah menjadi %d\n", stokAwal, listBarang[i].stok);
            } 
            else if (pilihan == 3) {
                int hargaAwal = listBarang[i].harga;
                printf("Ganti harga = "); scanf("%d", &hargaBaru);
                listBarang[i].harga = hargaBaru;
                printf("Harga %d berhasil diubah menjadi %d\n", hargaAwal, listBarang[i].harga);
            }
            break;
        }
    }
    if (!ditemukan) {
        printf("Barang tidak tersedia.\n");
        return;
    }
    FILE *outfile = fopen("daftar_barang.txt", "w");
    for (int i = 0; i < n_Barang; i++) {
        fprintf(outfile, "%s %s %s %d %d\n", listBarang[i].kode, listBarang[i].nama,
                  listBarang[i].kategori, listBarang[i].stok, listBarang[i].harga);
    }
    fclose(outfile);
    printf("Perubahan barang berhasil disimpan.\n");
}

void urutkanBarang (int pilihan) {
    bacaSemuaBarang();
    barang_t temp;
    for (int i = 0; i < n_Barang - 1; i++) {
        for (int j = i + 1; j < n_Barang; j++) {
            if ((pilihan == 1 && strcmp(listBarang[i].nama, listBarang[j].nama) > 0) || 
                (pilihan == 2 && listBarang[i].harga > listBarang[j].harga) ||       
                (pilihan == 3 && listBarang[i].stok < listBarang[j].stok)) {    
                temp = listBarang[i];
                listBarang[i] = listBarang[j];
                listBarang[j] = temp;
            }
        }
    }
    FILE *outfile = fopen("daftar_barang.txt", "w");
    for (int i = 0; i < n_Barang; i++) {
        fprintf(outfile, "%s %s %s %d %d\n", listBarang[i].kode, listBarang[i].nama,
                  listBarang[i].kategori, listBarang[i].stok, listBarang[i].harga);
    }
    fclose(outfile);
    printf("Barang berhasil diurutkan dan disimpan.\n");
}

void tampilkanBarang() {
    printf("%-6s %-15s %-10s %5s %8s\n", "Kode", "Nama", "Kategori", "Stok", "Harga");
    bacaSemuaBarang();

    for (int i = 0; i < n_Barang; i++) {
        printf("%-6s %-15s %-10s %5d %7d\n",
               listBarang[i].kode, listBarang[i].nama, listBarang[i].kategori,
               listBarang[i].stok, listBarang[i].harga);
    }
}

void simpan() {
    bacaSemuaBarang();
    FILE *outfile = fopen("daftar_barang.txt", "w");
    for (int i = 0; i < n_Barang; i++) {
        fprintf(outfile, "%s %s %s %d %d\n", listBarang[i].kode, listBarang[i].nama,
                  listBarang[i].kategori, listBarang[i].stok, listBarang[i].harga);
    }
    fclose(outfile);
}

int main() {
    int menuAwal;
    int programJalan = 1;

    while (programJalan) {
        printf("\n==== Program Aplikasi Database Pengelolaan Data Barang Toko====\n");
        printf("1. Daftar\n2. Login\n3. Keluar\nPilihan: ");
        scanf("%d", &menuAwal);

        if (menuAwal == 1) {
            daftar();
            if (!login()) continue;
        }
        else if (menuAwal == 2) {
            if (!login()) continue;
        }
        else if (menuAwal == 3) {
            printf("Program selesai.\n");
            break;
        }

        int pilihan, tipePencarian, subPilihan;
        char kodeDicari[10], namaDicari[50];

        do {
            printf("\n=== Menu Utama ===\n");
            printf("1. Tambah Barang\n2. Hapus Barang\n3. Cari Barang\n");
            printf("4. Ubah Data\n5. Urutkan Barang\n6. Tampilkan Barang\n");
            printf("7. Simpan\n8. Keluar\nPilihan: ");
            scanf("%d", &pilihan);

            switch (pilihan) {
                case 1: {
                    char kodeBaru[50], namaBaru[50], kategoriBaru[50];
                    int stokBaru, hargaBaru;

                    printf("\n--- Masukkan Data Barang Baru ---\n");
                    printf("Kode = "); scanf("%s", kodeBaru);
                    printf("Nama = "); scanf("%s", namaBaru);
                    printf("Kategori = "); scanf("%s", kategoriBaru);
                    printf("Stok = "); scanf("%d", &stokBaru);
                    printf("Harga = "); scanf("%d", &hargaBaru);
                    tambahBarang(kodeBaru, namaBaru, kategoriBaru, stokBaru, hargaBaru);
                    break;
                }
                case 2:
                    printf("\n--- Hapus Barang ---\n");
                    printf("Masukkan kode atau nama yang ingin dihapus = ");
                    scanf("%s", kodeDicari);
                    hapusBarang(kodeDicari);
                    break;

                case 3:
                    printf("\n--- Cari Barang ---\n"); 
                    printf("1. Kode\n2. Nama\nCari Berdasarkan: "); 
                    scanf("%d", &tipePencarian); 
                    printf("Masukkan data yang dicari: "); 
                    scanf("%s", namaDicari);
                    cariBarang(tipePencarian, namaDicari);
                    break;

                case 4:
                    printf("\n--- Ubah Data Barang ---\n");
                    printf("Masukkan kode barang = "); 
                    scanf("%s", kodeDicari);
                    printf("1. Tambah stok\n2. Kurangi stok\n3. Ganti harga\nPilihan: ");
                    scanf("%d", &subPilihan);
                    ubahData(kodeDicari, subPilihan);
                    break;

                case 5:
                    printf("\n--- Urutkan Barang ---\n");
                    printf("1. Nama (A-Z)\n2. Harga (Murah-Mahal)\n3. Stok (Banyak-Sedikit)\nUrutkan berdasarkan: ");
                    scanf("%d", &subPilihan);
                    urutkanBarang(subPilihan);
                    break;

                case 6:
                    printf("\n--- Tampilan Semua Barang ---\n");
                    tampilkanBarang();
                    break;

                case 7:
                    printf("Berhasil disimpan.\n");
                    simpan();
                    break;

                case 8:
                    printf("Program Selesai.\n");
                    break;

                default:
                    printf("Pilihan tidak valid.\n");
            }

        } while (pilihan != 8);
    }
    return 0;
}