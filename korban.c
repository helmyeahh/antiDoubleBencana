#include "header.h"

void tampilkanTabelOrang() {
    printf(COLOR_BOLD "\n%-20s | %-15s | %-10s\n" COLOR_RESET, "NAMA", "TTL/UMUR", "STATUS");
    printf("----------------------------------------------------\n");
    if(countOrang == 0) printf("Data kosong.\n");
    for(int i=0; i<countOrang; i++) {
        printf("%-20s | %-15s | %s\n", listOrang[i].nama, listOrang[i].ttl, listOrang[i].status);
    }
    printf("----------------------------------------------------\n");
}

void pendataanOrang() {
    int pilihan;
    do {
        clearScreen();
        printf("=== PENDATAAN KORBAN (HILANG/MENINGGAL) ===\n");
        tampilkanTabelOrang(); 

        printf("\nMenu:\n");
        printf("1. Input Data Korban Baru\n");
        printf("2. Update Status Korban\n");
        printf("0. Kembali\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar();

        if (pilihan == 1) prosesInputOrang();
        else if (pilihan == 2) updateStatusOrang();
    } while (pilihan != 0);
}

void prosesInputOrang() {
    char namaTemp[50], ttlTemp[50], statusCode;
    
    printf("\nNama: "); fgets(namaTemp, 50, stdin);
    namaTemp[strcspn(namaTemp, "\n")] = 0;

    printf("TTL (Kota dd-mm-yyyy): "); 
    fgets(ttlTemp, 50, stdin);
    ttlTemp[strcspn(ttlTemp, "\n")] = 0;

    for(int i=0; i<countOrang; i++) {
        if(strcasecmp(listOrang[i].nama, namaTemp) == 0 && strcasecmp(listOrang[i].ttl, ttlTemp) == 0) {
            printf(COLOR_RED "\nERROR: Data orang ini sudah ada! (Duplikat Nama & TTL)\n" COLOR_RESET);
            getchar();
            return;
        }
    }

    printf("Status: [H] Hilang | [M] Meninggal\nInput (H/M): ");
    scanf(" %c", &statusCode);
    getchar();

    strcpy(listOrang[countOrang].nama, namaTemp);
    strcpy(listOrang[countOrang].ttl, ttlTemp);

    if (statusCode == 'H' || statusCode == 'h') strcpy(listOrang[countOrang].status, "Hilang");
    else if (statusCode == 'M' || statusCode == 'm') strcpy(listOrang[countOrang].status, "Meninggal");
    else { strcpy(listOrang[countOrang].status, "Hilang"); }

    countOrang++;
    saveAllData();
    printf("Data tersimpan.\n"); getchar();
}

void updateStatusOrang() {
    char nama[50], code;
    printf("\nMasukkan Nama Orang yang diupdate: ");
    fgets(nama, 50, stdin);
    nama[strcspn(nama, "\n")] = 0;

    for (int i = 0; i < countOrang; i++) {
        if (strcasecmp(listOrang[i].nama, nama) == 0) {
            if (strcasecmp(listOrang[i].status, "Meninggal") == 0) {
                printf(COLOR_RED "DATA TERKUNCI: Orang ini tercatat MENINGGAL. Tidak dapat diubah.\n" COLOR_RESET);
                getchar();
                return;
            }

            printf("Status Sekarang: %s\n", listOrang[i].status);
            printf("Update ke: [D] Ditemukan | [H] Hilang | [M] Meninggal\nInput (D/H/M): ");
            scanf(" %c", &code);
            getchar();

            if (code == 'D' || code == 'd') strcpy(listOrang[i].status, "Ditemukan");
            else if (code == 'H' || code == 'h') strcpy(listOrang[i].status, "Hilang");
            else if (code == 'M' || code == 'm') strcpy(listOrang[i].status, "Meninggal");
            else printf("Kode salah, status tidak berubah.\n");
            
            saveAllData();
            printf("Status berhasil diupdate.\n"); getchar();
            return;
        }
    }
    printf("Nama tidak ditemukan.\n"); getchar();
}

void cariOrangPosko() {
    char keyword[50];
    printf("\nCari Nama Lengkap: ");
    fgets(keyword, 50, stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    printf("\n--- HASIL DATA KORBAN (HILANG/MENINGGAL) ---\n");
    for(int i=0; i<countOrang; i++) {
        if (strcasecmp(listOrang[i].nama, keyword) == 0) {
            printf("- %s | Status: %s\n", listOrang[i].nama, listOrang[i].status);
        }
    }

    printf("\n--- HASIL DATA PENGUNGSI (PRIORITAS) ---\n");
    for(int i=0; i<countPrioritas; i++) {
        if (strcasecmp(listPrioritas[i].nama, keyword) == 0) {
            char statusSehat[20];
            if(listPrioritas[i].tingkatSakit == 1) strcpy(statusSehat, "Sakit Berat");
            else if(listPrioritas[i].tingkatSakit == 2) strcpy(statusSehat, "Sakit Ringan");
            else strcpy(statusSehat, "Sehat");
            
            printf("- %s | Umur: %d | Kondisi: %s\n", listPrioritas[i].nama, listPrioritas[i].umur, statusSehat);
        }
    }
    getchar();
}