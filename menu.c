#include "header.h"

void loginSystem() {
    char username[50];
    char password[50];
    int loginSuccess = 0;

    do {
        clearScreen();
        headerApp();
        printf("SILAKAN LOGIN\n");
        printf("---------------------------\n");
        printf("Username: "); scanf("%s", username);
        printf("Password: "); scanf("%s", password);
        getchar(); 

        // Hardcoded Login
        if (strcmp(username, "bnpb") == 0 && strcmp(password, "123") == 0) {
            menuBNPB();
            loginSuccess = 1;
        } else if (strcmp(username, "posko") == 0 && strcmp(password, "123") == 0) {
            menuPJPosko();
            loginSuccess = 1;
        } else {
            printf(COLOR_RED "\nUsername atau Password Salah!\n" COLOR_RESET);
            printf("Tekan Enter untuk mencoba lagi...");
            getchar();
        }
    } while (!loginSuccess);
}

void menuBNPB() {
    int pilihan;
    do {
        clearScreen();
        printf(COLOR_BOLD "=== DASHBOARD BNPB (PUSAT) ===\n" COLOR_RESET);
        printf("Login sebagai: bnpb\n\n");
        printf("1. Buat Broadcast ke Posko\n");
        printf("2. Lihat Data Statistik Lapangan\n");
        printf("0. Logout\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar();

        switch (pilihan) {
            case 1: tambahBroadcast(); break;
            case 2: lihatStatistik(); break;
            case 0: loginSystem(); break;
        }
    } while (pilihan != 0);
}

void menuPJPosko() {
    int pilihan;
    do {
        clearScreen();
        headerApp();
        showRecentBroadcast();

        printf(COLOR_BOLD "\n=== MENU PJ POSKO ===\n" COLOR_RESET);
        printf("1. Pendataan Barang (Logistik)\n");
        printf("2. Pendataan Orang Hilang & Meninggal\n");
        printf("3. Skala Prioritas (Triase Pengungsi)\n");
        printf("4. Cari Barang / Orang\n");
        printf("5. Lihat Ringkasan Data\n");
        printf("6. Riwayat Broadcast\n");
        printf("0. Logout\n");
        printf("Pilihan: ");
        scanf("%d", &pilihan);
        getchar();

        switch (pilihan) {
            case 1: pendataanBarang(); break;
            case 2: pendataanOrang(); break;
            case 3: kelolaPrioritas(); break;
            case 4: 
                printf("\n1. Cari Barang\n2. Cari Orang\nPilih: ");
                int sub; scanf("%d", &sub); getchar();
                if(sub==1) cariBarang(); else cariOrangPosko();
                break;
            case 5: lihatStatistik(); break;
            case 6: 
                clearScreen();
                for(int i=countBroadcast-1; i>=0; i--) printf("[%s] %s\n", listBroadcast[i].waktu, listBroadcast[i].pesan);
                getchar(); break;
            case 0: loginSystem(); break;
        }
    } while (pilihan != 0);
}