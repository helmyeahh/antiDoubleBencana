#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <strings.h>

#ifdef _WIN32
    #define strcasecmp _stricmp
#endif

#define MAX_DATA 100
#define FILE_BROADCAST "db_broadcast.txt"
#define FILE_BARANG "db_barang.txt"
#define FILE_ORANG "db_orang.txt"
#define FILE_PRIORITAS "db_prioritas.txt"

#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_BOLD    "\033[1m"

typedef struct {
    char pesan[200];
    char waktu[50];
    char pengirim[20];
} Broadcast;

typedef struct {
    char nama[50];
    char kategori[20];
    int jumlah;
} Barang;

typedef struct {
    char nama[50];
    char ttl[50];
    char status[20];
} Orang;

typedef struct {
    char nama[50];
    int umur;
    int tingkatSakit;
} Prioritas;

extern Broadcast listBroadcast[MAX_DATA];
extern int countBroadcast;

extern Barang listBarang[MAX_DATA];
extern int countBarang;

extern Orang listOrang[MAX_DATA];
extern int countOrang;

extern Prioritas listPrioritas[MAX_DATA];
extern int countPrioritas;


void clearScreen();
void headerApp();
void getCurrentTime(char *buffer);
void lihatStatistik();

void loadAllData();
void saveAllData();

void tambahBroadcast();
void showRecentBroadcast();

void pendataanBarang();
void tampilkanTabelBarang();
void prosesInputBarang();
void cariBarang();

void pendataanOrang();
void tampilkanTabelOrang();
void prosesInputOrang();
void updateStatusOrang();
void cariOrangPosko(); 

void kelolaPrioritas();
void tampilkanTabelPrioritas(int mode);
void prosesInputPrioritas();
void updateKesehatan();
void hapusPengungsi(int index);
void urutkanPrioritas();

void loginSystem();
void menuBNPB();
void menuPJPosko();

#endif