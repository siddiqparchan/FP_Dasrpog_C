#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "key.h"

typedef struct {
    char nama[100];
    char kelompok[50];
    char deskripsi[200];
    int harga;
} Item;

void tambah_data() {
    Item item;

    disable_raw_mode();

    printf("[Tambah Data]\n");
    printf("Kelompok: semen, cat, keramik, sanitasi, elektronik\n\n");

    printf("Nama barang: ");
    scanf(" %[^\n]", item.nama);

    printf("Kelompok: ");
    scanf(" %[^\n]", item.kelompok);

    printf("Deskripsi: ");
    scanf(" %[^\n]", item.deskripsi);

    printf("Harga: ");
    scanf("%d", &item.harga);

    FILE *fp = fopen("inventory.txt", "a");
    if (!fp) {
        printf("Gagal membuka inventory.txt\n");
        enable_raw_mode();
        return;
    }

    fprintf(fp, "%s|%s|%s|%d\n", item.nama, item.kelompok, item.deskripsi, item.harga);
    fclose(fp);

    printf("\nData tersimpan ke inventory.txt\n");
    enable_raw_mode();
}

// void tampilkan_data() {
//     FILE *fp = fopen("inventory.txt", "r");
//     if (!fp) {
//         printf("Belum ada data (inventory.txt tidak ditemukan)\n");
//         return;
//     }
//
//     char baris[400];
//     int no = 0;
//
//     printf("[Tampilkan Data]\n\n");
//
//     while (fgets(baris, 400, fp)) {
//         char nama[100];
//         char kelompok[50];
//         char deskripsi[200];
//         int harga;
//
//         if (sscanf(baris, "%[^|]|%[^|]|%[^|]|%d", nama, kelompok, deskripsi, &harga) == 4) {
//             no++;
//             printf("%d. %s | %s | %s | Rp %d\n", no, nama, kelompok, deskripsi, harga);
//         }
//     }
//
//     if (no == 0) {
//         printf("Data kosong.\n");
//     }
//
//     fclose(fp);
// }

void tampilkan_data() {
    FILE *fp = fopen("inventory.txt", "r");
    if (!fp) {
        printf("Belum ada data (inventory.txt tidak ditemukan)\n");
        return;
    }

    Item data[200];
    int n = 0;
    char baris[400];

    while (n < 200 && fgets(baris, sizeof(baris), fp)) {
        if (sscanf(baris, "%[^|]|%[^|]|%[^|]|%d",
                   data[n].nama, data[n].kelompok, data[n].deskripsi, &data[n].harga) == 4) {
            n++;
        }
    }
    fclose(fp);

    if (n == 0) {
        printf("Data kosong.\n");
        return;
    }

    const char *kelompok_list[] = {"semen", "cat", "keramik", "sanitasi", "elektronik"};
    int jumlah_kelompok = 5;

    printf("[Tampilkan Data]\n\n");

    for (int k = 0; k < jumlah_kelompok; k++) {
        int no = 0;
        int ada_header = 0;

        for (int i = 0; i < n; i++) {
            if (strcmp(data[i].kelompok, kelompok_list[k]) == 0) {
                if (!ada_header) {
                    printf("%s:\n", kelompok_list[k]);
                    ada_header = 1;
                }
                no++;
                printf("%d. Nama: %s\n", no, data[i].nama);
                printf("-> Deskripsi: %s\n", data[i].deskripsi);
                printf("-> Harga: %d\n\n", data[i].harga);
            }
        }
    }
}

void hapus_data() {
    FILE *fp = fopen("inventory.txt", "r");
    if (!fp) {
        printf("Belum ada data (inventory.txt tidak ditemukan)\n");
        return;
    }

    Item data[200];
    int n = 0;
    char baris[400];

    while (n < 200 && fgets(baris, sizeof(baris), fp)) {
        if (sscanf(baris, "%[^|]|%[^|]|%[^|]|%d",
                   data[n].nama, data[n].kelompok, data[n].deskripsi, &data[n].harga) == 4) {
            n++;
        }
    }
    fclose(fp);

    if (n == 0) {
        printf("Data kosong.\n");
        return;
    }

    disable_raw_mode();

    char kelompok[50];
    int nomor;

    printf("[Hapus Data]\n");
    printf("Kelompok: semen, cat, keramik, sanitasi, elektronik\n\n");

    printf("Kelompok yang ingin dihapus: ");
    scanf(" %[^\n]", kelompok);

    printf("Nomor data di kelompok tersebut (0 batal): ");
    scanf("%d", &nomor);

    if (nomor <= 0) {
        printf("Penghapusan dibatalkan.\n");
        enable_raw_mode();
        return;
    }

    int cocok = 0;
    int idx_hapus = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(data[i].kelompok, kelompok) == 0) {
            cocok++;
            if (cocok == nomor) {
                idx_hapus = i;
                break;
            }
        }
    }

    if (idx_hapus == -1) {
        printf("Data tidak ditemukan.\n");
        enable_raw_mode();
        return;
    }

    fp = fopen("inventory.txt", "w");
    if (!fp) {
        printf("Gagal menulis ulang inventory.txt\n");
        enable_raw_mode();
        return;
    }

    for (int i = 0; i < n; i++) {
        if (i == idx_hapus) continue;
        fprintf(fp, "%s|%s|%s|%d\n", data[i].nama, data[i].kelompok, data[i].deskripsi, data[i].harga);
    }
    fclose(fp);

    printf("\nData \"%s\" berhasil dihapus.\n", data[idx_hapus].nama);
    enable_raw_mode();
}

void ubah_data() {
    FILE *fp = fopen("inventory.txt", "r");
    if (!fp) {
        printf("Belum ada data (inventory.txt tidak ditemukan)\n");
        return;
    }

    Item data[200];
    int n = 0;
    char baris[400];

    while (n < 200 && fgets(baris, sizeof(baris), fp)) {
        if (sscanf(baris, "%[^|]|%[^|]|%[^|]|%d",
                   data[n].nama, data[n].kelompok, data[n].deskripsi, &data[n].harga) == 4) {
            n++;
        }
    }
    fclose(fp);

    if (n == 0) {
        printf("Data kosong.\n");
        return;
    }

    disable_raw_mode();

    char kelompok[50];
    int nomor;

    printf("[Ubah Data]\n");
    printf("Kelompok: semen, cat, keramik, sanitasi, elektronik\n\n");

    printf("Kelompok data yang ingin diubah: ");
    scanf(" %[^\n]", kelompok);

    printf("Nomor data di kelompok tersebut (0 batal): ");
    scanf("%d", &nomor);

    if (nomor <= 0) {
        printf("Perubahan dibatalkan.\n");
        enable_raw_mode();
        return;
    }

    int cocok = 0;
    int idx_ubah = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(data[i].kelompok, kelompok) == 0) {
            cocok++;
            if (cocok == nomor) {
                idx_ubah = i;
                break;
            }
        }
    }

    if (idx_ubah == -1) {
        printf("Data tidak ditemukan.\n");
        enable_raw_mode();
        return;
    }

    printf("\nData lama: %s | %s | %s | Rp %d\n\n",
           data[idx_ubah].nama,
           data[idx_ubah].kelompok,
           data[idx_ubah].deskripsi,
           data[idx_ubah].harga);

    printf("Nama barang baru: ");
    scanf(" %[^\n]", data[idx_ubah].nama);

    printf("Kelompok baru: ");
    scanf(" %[^\n]", data[idx_ubah].kelompok);

    printf("Deskripsi baru: ");
    scanf(" %[^\n]", data[idx_ubah].deskripsi);

    printf("Harga baru: ");
    scanf("%d", &data[idx_ubah].harga);

    fp = fopen("inventory.txt", "w");
    if (!fp) {
        printf("Gagal menulis ulang inventory.txt\n");
        enable_raw_mode();
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%s|%s|%s|%d\n",
                data[i].nama, data[i].kelompok, data[i].deskripsi, data[i].harga);
    }
    fclose(fp);

    printf("\nData berhasil diubah.\n");
    enable_raw_mode();
}

int main() {
    const char *menus[5] = {
        "(T)ambah Data",
        "(U)bah Data",
        "(H)apus Data",
        "Tampi(l)kan Data",
        "(K)eluar"
    };
    const char keys[5] = {'t', 'u', 'h', 'l', 'k'};
    int sel = 0;

    enable_raw_mode();

    while (1) {
        system("clear");
        for (int i = 0; i < 5; i++) {
            printf("%s %s\n", i == sel ? ">" : " ", menus[i]);
        }

        int ch = getch_linux();
        if (ch == KEY_UP) {
            sel = (sel - 1 + 5) % 5;
            continue;
        }
        if (ch == KEY_DOWN) {
            sel = (sel + 1) % 5;
            continue;
        }
        if (ch == '\x1b') continue;

        char act;
        if (ch == KEY_ENTER) {
            act = keys[sel];
        } else {
            act = (char)tolower((unsigned char)ch);
        }

        system("clear");
        if (act == 'k') break;
        else if (act == 't') tambah_data();
        else if (act == 'u') ubah_data();
        else if (act == 'h') hapus_data();
        else if (act == 'l') tampilkan_data();
        else printf("Invalid input\n");

        printf("Tekan tombol apa saja...");
        fflush(stdout);
        getch_linux();
    }

    disable_raw_mode();
    return 0;
}