#include "header.h"

void tambahBroadcast() {
    if (countBroadcast >= MAX_DATA) return;
    printf("\n--- KIRIM BROADCAST ---\n");
    printf("Masukkan Pesan: ");
    fgets(listBroadcast[countBroadcast].pesan, 200, stdin);
    listBroadcast[countBroadcast].pesan[strcspn(listBroadcast[countBroadcast].pesan, "\n")] = 0;
    getCurrentTime(listBroadcast[countBroadcast].waktu);
    strcpy(listBroadcast[countBroadcast].pengirim, "BNPB");
    countBroadcast++;
    saveAllData();
    printf("Broadcast Terkirim!\n"); getchar();
}

void showRecentBroadcast() {
    printf(COLOR_YELLOW "=== BROADCAST DARI BNPB ===" COLOR_RESET "\n");
    if (countBroadcast == 0) printf("- Tidak ada pesan -\n");
    else {
        int start = countBroadcast - 1;
        int end = countBroadcast - 2;
        if (end < 0) end = 0;
        for (int i = start; i >= end; i--) printf("[%s] %s: %s\n", listBroadcast[i].waktu, listBroadcast[i].pengirim, listBroadcast[i].pesan);
    }
    printf("--------------------------------------\n");
}