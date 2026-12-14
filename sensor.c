#include <stdio.h>
#include <string.h>
#include "sensor.h"

void initSensor(Sensor *s, const char kode[], const char nama[],
                int jenis, float nilai, float batas) {
    strcpy(s->kode, kode);
    strcpy(s->namaPanel, nama);
    s->jenisSensor = jenis;
    s->nilaiSensor = nilai;
    s->batasTemp = batas;
    s->tempAktual = 0.0f;
    s->persentase = 0.0f;
    s->kelebihan = 0.0f;
    strcpy(s->status, "BELUM_DIHITUNG");
}

int isValidSensor(const char kode[], const char nama[],
                int jenis, float nilai, float batas) {
    if (strlen(kode) == 0 || strlen(nama) == 0) {
        return 0;
    }
    if (jenis < 1 || jenis > 3) {
        return 0;
    }
    if (nilai <= 0 || batas <= 0) {
        return 0;
    }
    return 1;
}