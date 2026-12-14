/* ==========================================================
 * monitoring.h  -  ADT Monitoring (bagian ORANG B)
 * Isi: prototipe rekapitulasi, tampilan, dan operasi file.
 * Memakai tipe Sensor dari sensor.h.
 * ========================================================== */
#ifndef MONITORING_H
#define MONITORING_H

#include "sensor.h"

/* ---- FUNCTION: menghasilkan 1 nilai, tidak mengubah data ---- */
float hitungRataRataTemp(const Sensor arr[], int n);
float hitungTotalKelebihan(const Sensor arr[], int n);
int   hitungJumlahByStatus(const Sensor arr[], int n, const char target[]);
int   cariIndexTempTertinggi(const Sensor arr[], int n);

/* ---- PROSEDUR: aksi tampilan layar ---- */
void  tampilkanTabelSensor(const Sensor arr[], int n);
void  tampilkanRekapitulasi(const Sensor arr[], int n);

/* ---- PROSEDUR: operasi file ---- */
void  simpanDataKeFile(const Sensor arr[], int n, const char *namaFile);
void  muatDataDariFile(Sensor arr[], int *n, const char *namaFile);

#endif