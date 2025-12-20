#include "header.h"

void tampilkanTabelBarang() {
    printf(COLOR_BOLD "\n%-20s | %-15s | %-10s\n" COLOR_RESET, "NAMA BARANG", "KATEGORI", "JUMLAH");
    printf("----------------------------------------------------\n");
    if(countBarang == 0) printf("Data kosong.\n");
    for(int i=0; i<countBarang; i++) {
        printf("%-20s | %-15s | %d\n", listBarang[i].nama, listBarang[i].kategori, listBarang[i].jumlah);
    }
    printf("----------------------------------------------------\n");
}

void pendataanBarang() {
    int pilihan;
    do {
        clearScreen();
        printf("=== PENDATAAN LOGISTIK ===\n");
        tampilkanTabelBarang(); 
        
        printf("\nMenu:\n");
        printf("1. Input Barang (Baru/Tambah/Kurang)\n");
        printf("0. Kembali\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar();

        if (pilihan == 1) prosesInputBarang();
    } while (pilihan != 0);
}

void prosesInputBarang() {
    char nama[50], katCode;
    char kategoriLengkap[20];
    int jumlahInput;
    char aksi;

    printf("\nMasukkan Kategori Barang:\n");
    printf("[o] Obat\n[m] Makanan\n[p] Pakaian\n");
    printf("Input (o/m/p): ");
    scanf(" %c", &katCode);
    getchar();

    switch(katCode) {
        case 'o': case 'O': strcpy(kategoriLengkap, "Obat"); break;
        case 'm': case 'M': strcpy(kategoriLengkap, "Makanan"); break;
        case 'p': case 'P': strcpy(kategoriLengkap, "Pakaian"); break;
        default: printf("Kategori tidak valid!\n"); getchar(); return;
    }

    printf("Masukkan Nama Barang: ");
    fgets(nama, 50, stdin);
    nama[strcspn(nama, "\n")] = 0;

    int foundIdx = -1;
    for(int i=0; i<countBarang; i++) {
        if(strcasecmp(listBarang[i].nama, nama) == 0 && strcasecmp(listBarang[i].kategori, kategoriLengkap) == 0) {
            foundIdx = i;
            break;
        }
    }

    if (foundIdx != -1) {
        printf("\nBarang '%s' ditemukan. Stok saat ini: %d\n", listBarang[foundIdx].nama, listBarang[foundIdx].jumlah);
        printf("Aksi: [T] Tambahkan | [K] Kurangi\nInput (T/K): ");
        scanf(" %c", &aksi);
        
        printf("Masukkan Jumlah: ");
        scanf("%d", &jumlahInput);
        getchar();

        if (aksi == 'K' || aksi == 'k') {
            if (jumlahInput > listBarang[foundIdx].jumlah) {
                printf(COLOR_RED "ERROR: Jumlah pengurangan melebihi stok tersedia!\n" COLOR_RESET);
            } else {
                listBarang[foundIdx].jumlah -= jumlahInput;
                printf("Stok berhasil dikurangi.\n");
            }
        } else if (aksi == 'T' || aksi == 't') {
            listBarang[foundIdx].jumlah += jumlahInput;
            printf("Stok berhasil ditambahkan.\n");
        } else {
            printf("Input salah.\n");
        }
    } else {
        printf("Barang baru. Masukkan Jumlah Awal: ");
        scanf("%d", &jumlahInput);
        getchar();

        strcpy(listBarang[countBarang].nama, nama);
        strcpy(listBarang[countBarang].kategori, kategoriLengkap);
        listBarang[countBarang].jumlah = jumlahInput;
        countBarang++;
        printf("Barang baru berhasil dicatat.\n");
    }
    saveAllData();
    getchar();
}

void cariBarang() {
    char keyword[50];
    printf("\nMasukkan Nama Barang: ");
    fgets(keyword, 50, stdin);
    keyword[strcspn(keyword, "\n")] = 0;
    
    printf("\n--- HASIL PENCARIAN ---\n");
    for (int i = 0; i < countBarang; i++) {
        if (strcasecmp(listBarang[i].nama, keyword) == 0) {
             printf("- %s | %s | Jumlah: %d\n", listBarang[i].nama, listBarang[i].kategori, listBarang[i].jumlah);
        }
    }
    getchar();
}