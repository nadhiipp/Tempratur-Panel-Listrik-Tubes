#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "sensor.h"

int samaIgnoreCase(const char a[], const char b[]) {
    int i = 0;
    if (a == NULL || b == NULL) {
        return 0;
    }
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

const char *normalisasiJenisSensor(const char jenis[]) {
    if (samaIgnoreCase(jenis, "celsius") || samaIgnoreCase(jenis, "celcius")) {
        return "Celsius";
    }
    if (samaIgnoreCase(jenis, "fahrenheit")) {
        return "Fahrenheit";
    }
    if (samaIgnoreCase(jenis, "kelvin")) {
        return "Kelvin";
    }
    return NULL;
}

void initSensor(Sensor *s, const char kode[], const char nama[],
                const char jenis[], float nilai, float batas) {
    const char *jenisResmi = normalisasiJenisSensor(jenis);
    strcpy(s->kode, kode);
    strcpy(s->namaPanel, nama);
    if (jenisResmi != NULL) {
        strcpy(s->jenisSensor, jenisResmi);
    } else if (jenis != NULL) {
        strncpy(s->jenisSensor, jenis, sizeof(s->jenisSensor) - 1);
        s->jenisSensor[sizeof(s->jenisSensor) - 1] = '\0';
    } else {
        s->jenisSensor[0] = '\0';
    }
    s->nilaiSensor = nilai;
    s->batasTemp = batas;
    s->tempAktual = 0.0f;
    s->persentase = 0.0f;
    s->kelebihan = 0.0f;
    strcpy(s->status, "BELUM_DIHITUNG");
}

int isValidSensor(const char kode[], const char nama[],
                const char jenis[], float nilai, float batas) {
    if (strlen(kode) == 0 || strlen(nama) == 0) {
        return 0;
    }
    if (normalisasiJenisSensor(jenis) == NULL) {
        return 0;
    }
    if (nilai <= 0 || batas <= 0) {
        return 0;
    }
    return 1;
}

void inputSatuSensor(Sensor *s, int nomorUrut) {
    char kode[10];
    char nama[50];
    char jenis[15];
    float nilai, batas;
    int valid;

    do {
        printf("\n--- Input Data Sensor ke-%d ---\n", nomorUrut);
        printf("Kode Sensor (cth: T0%d)                  : ", nomorUrut);
        scanf(" %9[^\n]", kode);

        printf("Nama Panel                               : ");
        scanf(" %49[^\n]", nama);

        printf("Jenis Sensor (Celsius/Fahrenheit/Kelvin) : ");
        scanf(" %14[^\n]", jenis);

        printf("Nilai Sensor                             : ");
        scanf("%f", &nilai);

        printf("Batas Temperatur (C)                     : ");
        scanf("%f", &batas);

        valid = isValidSensor(kode, nama, jenis, nilai, batas);
        if (!valid) {
            printf("Data Sensor tidak Valid!\n");
            printf("Ulangi pengisian data.\n");
        }
    } while (!valid);

    initSensor(s, kode, nama, jenis, nilai, batas);
}