#ifndef SENSOR_H
#define SENSOR_H

#define MAX_SENSOR 20

typedef struct {
    char kode[10];
    char namaPanel[50];
    char jenisSensor[15]; /* "Celsius", "Fahrenheit", "Kelvin" */
    float nilaiSensor;
    float batasTemp;
    float tempAktual;
    float persentase;
    float kelebihan;
    char status[15];      /* "NORMAL", "WARNING", "OVERHEAT" */
} Sensor;

/* Init & Input */
void initSensor(Sensor *s, const char kode[], const char nama[],
                const char jenis[], float nilai, float batas);
void inputSatuSensor(Sensor *s, int nomorUrut);

/* Validator */
int isValidSensor(const char kode[], const char nama[],
                const char jenis[], float nilai, float batas);

/* Helper Jenis Sensor */
int samaIgnoreCase(const char a[], const char b[]);
const char *normalisasiJenisSensor(const char jenis[]);

/* Komputasi */
float konversiKeCelsius(const char jenis[], float nilai);
float hitungPersentase(float tempAktual, float batas);
void tentukanStatus(float persentase, char status[]);
float hitungKelebihan(float tempAktual, float batas, float persentase);
void prosesKomputasiSensor(Sensor *s);

#endif