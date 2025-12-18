#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Definisi Konstanta
#define MAX_ITEMS 100
#define MAX_PEOPLE 100

// --- STRUKTUR DATA (STRUCT) ---

// Struct untuk Barang (Obat, Makanan, Pakaian)
typedef struct {
    char nama[50];
    char kategori[20]; // Obat, Makanan, Pakaian
    int jumlah;
} Barang;

// Struct untuk Orang
typedef struct {
    char nama[50];
    char status[20]; // Di Posko, Hilang, Meninggal
    int prioritas;   // 1 (Darurat), 2 (Sedang), 3 (Normal) - Hanya untuk yang di posko
} Orang;

// --- VARIABEL GLOBAL ---
Barang daftarBarang[MAX_ITEMS];
Orang daftarOrang[MAX_PEOPLE];
int jumlahBarang = 0;
int jumlahOrang = 0;

// --- FUNGSI BANTUAN ---

void clearScreen() {
    // Gunakan "cls" untuk Windows, "clear" untuk Linux/Mac
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pressEnterToContinue() {
    printf("\nTekan Enter untuk kembali ke menu...");
    getchar(); // Menangkap enter sebelumnya
    getchar(); // Menunggu input baru
}

// --- FITUR 1: BROADCAST ---
void menuBroadcast() {
    char pesan[200];
    clearScreen();
    printf("=== FITUR BROADCAST ===\n");
    printf("Masukkan pesan untuk disiarkan ke seluruh posko:\n> ");
    scanf(" %[^\n]", pesan); // Membaca string dengan spasi

    printf("\n[MENGIRIM SINYAL...]\n");
    printf("##################################################\n");
    printf("📢 BROADCAST: %s\n", pesan);
    printf("##################################################\n");
    printf("Pesan berhasil dikirim ke semua relawan.\n");
}

// --- FITUR 3: PENDATAAN BARANG ---
void menuInputBarang() {
    clearScreen();
    if (jumlahBarang >= MAX_ITEMS) {
        printf("Gudang penuh!\n");
        return;
    }

    printf("=== PENDATAAN LOGISTIK ===\n");
    printf("Nama Barang: ");
    scanf(" %[^\n]", daftarBarang[jumlahBarang].nama);

    printf("Pilih Kategori (1.Obat / 2.Makanan / 3.Pakaian): ");
    int kat;
    scanf("%d", &kat);
    if (kat == 1) strcpy(daftarBarang[jumlahBarang].kategori, "Obat");
    else if (kat == 2) strcpy(daftarBarang[jumlahBarang].kategori, "Makanan");
    else strcpy(daftarBarang[jumlahBarang].kategori, "Pakaian");

    printf("Jumlah unit: ");
    scanf("%d", &daftarBarang[jumlahBarang].jumlah);

    jumlahBarang++;
    printf("\nData barang berhasil disimpan!\n");
}

// --- FITUR 5: PENDATAAN ORANG (Posko/Hilang/Meninggal) ---
void menuInputOrang() {
    clearScreen();
    if (jumlahOrang >= MAX_PEOPLE) {
        printf("Database orang penuh!\n");
        return;
    }

    printf("=== PENDATAAN ORANG ===\n");
    printf("Nama Orang: ");
    scanf(" %[^\n]", daftarOrang[jumlahOrang].nama);

    printf("Status Kondisi:\n");
    printf("1. Di Posko (Selamat)\n");
    printf("2. Hilang\n");
    printf("3. Meninggal\n");
    printf("Pilihan (1-3): ");
    
    int stat;
    scanf("%d", &stat);
    
    if (stat == 1) {
        strcpy(daftarOrang[jumlahOrang].status, "Di Posko");
        // FITUR 4: SKALA PRIORITAS (Input saat pendataan selamat)
        printf("\n--- Skala Prioritas Penanganan ---\n");
        printf("1. Kritis/Darurat (Butuh Medis Segera)\n");
        printf("2. Rentan (Lansia/Anak-anak)\n");
        printf("3. Normal (Sehat)\n");
        printf("Tentukan Prioritas (1-3): ");
        scanf("%d", &daftarOrang[jumlahOrang].prioritas);
    } 
    else if (stat == 2) {
        strcpy(daftarOrang[jumlahOrang].status, "Hilang");
        daftarOrang[jumlahOrang].prioritas = 0; // Tidak berlaku
    } 
    else {
        strcpy(daftarOrang[jumlahOrang].status, "Meninggal");
        daftarOrang[jumlahOrang].prioritas = 0; // Tidak berlaku
    }

    jumlahOrang++;
    printf("\nData orang berhasil disimpan!\n");
}

// --- FITUR 2: SEARCHING ---
void menuSearching() {
    char keyword[50];
    int found = 0;
    
    clearScreen();
    printf("=== PENCARIAN DATA ===\n");
    printf("Masukkan nama Barang atau Orang yang dicari: ");
    scanf(" %[^\n]", keyword);

    printf("\n--- Hasil Pencarian Barang ---\n");
    for (int i = 0; i < jumlahBarang; i++) {
        // strstr untuk mencari kata di dalam kata (case sensitive sederhana)
        if (strstr(daftarBarang[i].nama, keyword) != NULL) {
            printf("- [Barang] %s | Kategori: %s | Stok: %d\n", 
                   daftarBarang[i].nama, daftarBarang[i].kategori, daftarBarang[i].jumlah);
            found = 1;
        }
    }

    printf("\n--- Hasil Pencarian Orang ---\n");
    for (int i = 0; i < jumlahOrang; i++) {
        if (strstr(daftarOrang[i].nama, keyword) != NULL) {
            printf("- [Orang] %s | Status: %s", daftarOrang[i].nama, daftarOrang[i].status);
            if (strcmp(daftarOrang[i].status, "Di Posko") == 0) {
                printf(" | Prioritas: %d", daftarOrang[i].prioritas);
            }
            printf("\n");
            found = 1;
        }
    }

    if (!found) printf("Data tidak ditemukan.\n");
}

// --- FITUR 4: LIHAT SKALA PRIORITAS (Output View) ---
void menuLihatPrioritas() {
    clearScreen();
    printf("=== DAFTAR PRIORITAS PENANGANAN (TRIAGE) ===\n");
    printf("Menampilkan pengungsi di posko berdasarkan urgensi:\n\n");

    int adaData = 0;
    // Loop 3 kali untuk mengurutkan dari prioritas 1 (Tinggi) ke 3 (Rendah)
    for (int p = 1; p <= 3; p++) {
        char level[20];
        if(p==1) strcpy(level, "DARURAT (MEDIS)");
        else if(p==2) strcpy(level, "RENTAN");
        else strcpy(level, "NORMAL");

        printf("--- KELOMPOK %s ---\n", level);
        for (int i = 0; i < jumlahOrang; i++) {
            if (strcmp(daftarOrang[i].status, "Di Posko") == 0 && daftarOrang[i].prioritas == p) {
                printf(" -> %s\n", daftarOrang[i].nama);
                adaData = 1;
            }
        }
        printf("\n");
    }

    if (!adaData) printf("Belum ada data pengungsi di posko.\n");
}

// --- PROGRAM UTAMA ---
int main() {
    int pilihan;
    
    do {
        clearScreen();
        printf("==========================================\n");
        printf("   SISTEM MANAJEMEN POSKO BENCANA\n");
        printf("==========================================\n");
        printf("1. Broadcast Informasi\n");
        printf("2. Cari Data (Barang/Orang)\n");
        printf("3. Input Data Barang (Obat/Makanan/Pakaian)\n");
        printf("4. Input Data Orang (Termasuk Hilang/Meninggal)\n");
        printf("5. Lihat Skala Prioritas Penanganan\n");
        printf("0. Keluar\n");
        printf("==========================================\n");
        printf("Pilihan Anda: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1: menuBroadcast(); pressEnterToContinue(); break;
            case 2: menuSearching(); pressEnterToContinue(); break;
            case 3: menuInputBarang(); pressEnterToContinue(); break;
            case 4: menuInputOrang(); pressEnterToContinue(); break;
            case 5: menuLihatPrioritas(); pressEnterToContinue(); break;
            case 0: printf("\nKeluar dari sistem. Tetap waspada!\n"); break;
            default: printf("\nPilihan tidak valid.\n"); pressEnterToContinue(); break;
        }
    } while (pilihan != 0);

    return 0;
}