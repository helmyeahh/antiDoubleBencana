#include "header.h"

void urutkanPrioritas() {
    Prioritas temp;
    for (int i = 0; i < countPrioritas - 1; i++) {
        for (int j = 0; j < countPrioritas - i - 1; j++) {
            if (listPrioritas[j].tingkatSakit > listPrioritas[j+1].tingkatSakit) {
                temp = listPrioritas[j];
                listPrioritas[j] = listPrioritas[j+1];
                listPrioritas[j+1] = temp;
            }
        }
    }
}

void tampilkanTabelPrioritas(int mode) {
    urutkanPrioritas();
    
    if (mode == 1) printf(COLOR_BOLD "\n%-20s | %-5s | %-15s\n" COLOR_RESET, "NAMA PASIEN", "UMUR", "KONDISI");
    else printf(COLOR_BOLD "\n%-20s | %-5s | %-15s\n" COLOR_RESET, "NAMA PENGUNGSI", "UMUR", "KONDISI");
    
    printf("----------------------------------------------\n");
    
    int adaData = 0;
    for (int i = 0; i < countPrioritas; i++) {
        if (mode == 1) { 
            if (listPrioritas[i].tingkatSakit == 1) {
                printf(COLOR_RED "%-20s | %-5d | SAKIT BERAT" COLOR_RESET "\n", listPrioritas[i].nama, listPrioritas[i].umur);
                adaData = 1;
            } else if (listPrioritas[i].tingkatSakit == 2) {
                printf(COLOR_YELLOW "%-20s | %-5d | SAKIT RINGAN" COLOR_RESET "\n", listPrioritas[i].nama, listPrioritas[i].umur);
                adaData = 1;
            }
        } else { 
             if (listPrioritas[i].tingkatSakit == 3) {
                printf(COLOR_GREEN "%-20s | %-5d | SEHAT" COLOR_RESET "\n", listPrioritas[i].nama, listPrioritas[i].umur);
                adaData = 1;
            }
        }
    }
    if(!adaData) printf("Tidak ada data untuk kategori ini.\n");
    printf("----------------------------------------------\n");
}

void kelolaPrioritas() {
    int pilihan;
    do {
        clearScreen();
        printf("=== SKALA PRIORITAS (TRIASE) ===\n");
        tampilkanTabelPrioritas(1); 

        printf("\nMenu:\n");
        printf("1. Input Pengungsi Baru\n");
        printf("2. Update Kondisi Kesehatan\n");
        printf("3. Lihat Data Orang Sehat\n");
        printf("0. Kembali\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar();

        if (pilihan == 1) prosesInputPrioritas();
        else if (pilihan == 2) updateKesehatan();
        else if (pilihan == 3) {
            clearScreen();
            printf("=== DATA PENGUNGSI SEHAT ===\n");
            tampilkanTabelPrioritas(2); 
            printf("\nTekan Enter kembali..."); getchar();
        }

    } while (pilihan != 0);
}

void prosesInputPrioritas() {
    char namaTemp[50];
    int umurTemp;

    printf("\nNama Pengungsi: ");
    fgets(namaTemp, 50, stdin);
    namaTemp[strcspn(namaTemp, "\n")] = 0;

    printf("Umur: ");
    scanf("%d", &umurTemp);

    for(int i=0; i<countPrioritas; i++) {
        if(strcasecmp(listPrioritas[i].nama, namaTemp) == 0 && listPrioritas[i].umur == umurTemp) {
            printf(COLOR_RED "\nERROR: Pengungsi ini sudah terdata! (Duplikat Nama & Umur)\n" COLOR_RESET);
            getchar(); getchar();
            return;
        }
    }

    printf("Kondisi:\n[1] Sakit Berat (Merah)\n[2] Sakit Ringan (Kuning)\n[3] Sehat (Hijau)\nPilih (1/2/3): ");
    int sakitTemp;
    scanf("%d", &sakitTemp);
    getchar();

    strcpy(listPrioritas[countPrioritas].nama, namaTemp);
    listPrioritas[countPrioritas].umur = umurTemp;
    listPrioritas[countPrioritas].tingkatSakit = sakitTemp;

    countPrioritas++;
    saveAllData();
    printf("Data berhasil disimpan.\n"); getchar();
}

void hapusPengungsi(int index) {
    for (int i = index; i < countPrioritas - 1; i++) {
        listPrioritas[i] = listPrioritas[i + 1];
    }
    countPrioritas--;
}

void updateKesehatan() {
    char nama[50];
    printf("\nNama Pengungsi yang diupdate: ");
    fgets(nama, 50, stdin);
    nama[strcspn(nama, "\n")] = 0;

    for (int i = 0; i < countPrioritas; i++) {
        if (strcasecmp(listPrioritas[i].nama, nama) == 0) {
            printf("Kondisi Sekarang: %d\n", listPrioritas[i].tingkatSakit);
            printf("Update ke:\n[1] Sakit Berat\n[2] Sakit Ringan\n[3] Sehat\n[4] Meninggal\nPilih: ");
            
            int pilihanBaru;
            scanf("%d", &pilihanBaru);
            getchar();

            if (pilihanBaru == 4) {
                printf(COLOR_RED "PERINGATAN: Data akan dipindahkan ke Daftar Orang Meninggal.\n" COLOR_RESET);
                
                strcpy(listOrang[countOrang].nama, listPrioritas[i].nama);
                sprintf(listOrang[countOrang].ttl, "Umur: %d thn", listPrioritas[i].umur);
                strcpy(listOrang[countOrang].status, "Meninggal");
                countOrang++;

                hapusPengungsi(i);
                
                saveAllData();
                printf("Data berhasil dipindahkan ke Daftar Meninggal.\n");
            } else if (pilihanBaru >= 1 && pilihanBaru <= 3) {
                listPrioritas[i].tingkatSakit = pilihanBaru;
                saveAllData();
                printf("Kondisi berhasil diupdate.\n");
            } else {
                printf("Pilihan tidak valid.\n");
            }
            getchar();
            return;
        }
    }
    printf("Nama tidak ditemukan.\n"); getchar();
}