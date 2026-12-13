#ifndef SENSOR_H
#define SENSOR_H

#define MAX_SENSOR 20

typedef struct {
    char kode[10];
    char namaPanel[50];
    int jenisSensor;      /* 1 = Celsius, 2 = Fahrenheit, 3 = Kelvin */
    float nilaiSensor;
    float batasTemp;
    float tempAktual;
    float persentase;
    float kelebihan;
    char status[15];      /* "NORMAL", "WARNING", "OVERHEAT" */
} Sensor;

#endif