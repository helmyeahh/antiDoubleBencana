#include "header.h"

void loadAllData() {
    FILE *fp;
    char buffer[255];

    fp = fopen(FILE_BROADCAST, "r");
    countBroadcast = 0;
    if (fp != NULL) {
        while (fgets(buffer, 255, fp)) {
            char *token = strtok(buffer, "|");
            if(token) strcpy(listBroadcast[countBroadcast].pesan, token);
            token = strtok(NULL, "|");
            if(token) strcpy(listBroadcast[countBroadcast].waktu, token);
            token = strtok(NULL, "\n");
            if(token) strcpy(listBroadcast[countBroadcast].pengirim, token);
            countBroadcast++;
        }
        fclose(fp);
    }

    fp = fopen(FILE_BARANG, "r");
    countBarang = 0;
    if (fp != NULL) {
        while (fgets(buffer, 255, fp)) {
            sscanf(buffer, "%[^|]|%[^|]|%d", 
                listBarang[countBarang].nama, 
                listBarang[countBarang].kategori, 
                &listBarang[countBarang].jumlah);
            countBarang++;
        }
        fclose(fp);
    }

    fp = fopen(FILE_ORANG, "r");
    countOrang = 0;
    if (fp != NULL) {
        while (fgets(buffer, 255, fp)) {
            sscanf(buffer, "%[^|]|%[^|]|%[^\n]", 
                listOrang[countOrang].nama, 
                listOrang[countOrang].ttl, 
                listOrang[countOrang].status);
            countOrang++;
        }
        fclose(fp);
    }

    fp = fopen(FILE_PRIORITAS, "r");
    countPrioritas = 0;
    if (fp != NULL) {
        while (fgets(buffer, 255, fp)) {
            sscanf(buffer, "%[^|]|%d|%d", 
                listPrioritas[countPrioritas].nama, 
                &listPrioritas[countPrioritas].umur, 
                &listPrioritas[countPrioritas].tingkatSakit);
            countPrioritas++;
        }
        fclose(fp);
    }
}

void saveAllData() {
    FILE *fp;
    int i;

    fp = fopen(FILE_BROADCAST, "w");
    for (i = 0; i < countBroadcast; i++) fprintf(fp, "%s|%s|%s\n", listBroadcast[i].pesan, listBroadcast[i].waktu, listBroadcast[i].pengirim);
    fclose(fp);

    fp = fopen(FILE_BARANG, "w");
    for (i = 0; i < countBarang; i++) fprintf(fp, "%s|%s|%d\n", listBarang[i].nama, listBarang[i].kategori, listBarang[i].jumlah);
    fclose(fp);

    fp = fopen(FILE_ORANG, "w");
    for (i = 0; i < countOrang; i++) fprintf(fp, "%s|%s|%s\n", listOrang[i].nama, listOrang[i].ttl, listOrang[i].status);
    fclose(fp);

    fp = fopen(FILE_PRIORITAS, "w");
    for (i = 0; i < countPrioritas; i++) fprintf(fp, "%s|%d|%d\n", listPrioritas[i].nama, listPrioritas[i].umur, listPrioritas[i].tingkatSakit);
    fclose(fp);
}