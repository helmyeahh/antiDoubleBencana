#include "header.h"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void headerApp() {
    printf(COLOR_CYAN "============================================\n");
    printf("     APLIKASI TANGGAP DARURAT BENCANA       \n");
    printf("============================================\n" COLOR_RESET);
}

void getCurrentTime(char *buffer) {
    time_t rawtime;
    struct tm * timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, 50, "%d-%m-%Y %H:%M", timeinfo);
}

void lihatStatistik() {
    clearScreen();
    printf("--- STATISTIK DATA DARI LAPANGAN ---\n");
    printf("Total Jenis Barang      : %d item\n", countBarang);
    printf("Total Laporan Hilang/Meninggal: %d orang\n", countOrang);
    printf("Total Pengungsi Terdata : %d orang\n", countPrioritas);
    
    int sakitBerat = 0, sakitRingan = 0, sehat = 0;
    for(int i=0; i<countPrioritas; i++) {
        if(listPrioritas[i].tingkatSakit == 1) sakitBerat++;
        else if(listPrioritas[i].tingkatSakit == 2) sakitRingan++;
        else sehat++;
    }
    
    printf("\nDetail Kesehatan Pengungsi:\n");
    printf(COLOR_RED "- Sakit Berat (Merah) : %d\n" COLOR_RESET, sakitBerat);
    printf(COLOR_YELLOW "- Sakit Ringan (Kuning): %d\n" COLOR_RESET, sakitRingan);
    printf(COLOR_GREEN "- Sehat (Hijau)       : %d\n" COLOR_RESET, sehat);
    
    printf("\nTekan Enter kembali..."); getchar();
}