
#include <stdio.h>
#include <string.h>
#include "monitoring.h"

/* ---- helper internal: ubah kode jenis (1/2/3) menjadi teks ---- */
static const char *namaJenis(int jenis)
{
    if (jenis == 1) return "Celsius";
    if (jenis == 2) return "Fahrenheit";
    if (jenis == 3) return "Kelvin";
    return "Tidak dikenal";
}

/* ==================== 4 FUNCTION REKAPITULASI ==================== */

/* Rata-rata = total tempAktual / n.  const = array hanya dibaca. */
float hitungRataRataTemp(const Sensor arr[], int n)
{
    float total = 0.0f;
    int i;

    if (n <= 0) return 0.0f;                  /* cegah pembagian dengan 0 */
    for (i = 0; i < n; i++) {
        total += arr[i].tempAktual;
    }
    return total / n;
}

/* Jumlahkan kelebihan, HANYA untuk sensor berstatus OVERHEAT. */
float hitungTotalKelebihan(const Sensor arr[], int n)
{
    float total = 0.0f;
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(arr[i].status, "OVERHEAT") == 0) {
            total += arr[i].kelebihan;
        }
    }
    return total;
}

/* Hitung berapa sensor yang statusnya sama dengan target. */
int hitungJumlahByStatus(const Sensor arr[], int n, const char target[])
{
    int jumlah = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(arr[i].status, target) == 0) {
            jumlah++;
        }
    }
    return jumlah;
}

/* Cari INDEKS sensor dengan tempAktual terbesar. -1 jika array kosong. */
int cariIndexTempTertinggi(const Sensor arr[], int n)
{
    int idxMax = 0;
    int i;

    if (n <= 0) return -1;
    for (i = 1; i < n; i++) {
        if (arr[i].tempAktual > arr[idxMax].tempAktual) {
            idxMax = i;
        }
    }
    return idxMax;
}

/* ==================== 2 PROSEDUR TAMPILAN ==================== */

void tampilkanTabelSensor(const Sensor arr[], int n)
{
    int i;

    printf("==========================================================================================\n");
    printf("                     MONITORING SENSOR TEMPERATUR PANEL LISTRIK\n");
    printf("==========================================================================================\n");
    printf("%-6s %-26s %-12s %12s %10s %10s  %-8s\n",
           "Kode", "Nama Panel", "Jenis Sensor", "Nilai Sensor",
           "Batas(C)", "Temp(C)", "Status");
    printf("------------------------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-6s %-26s %-12s %12.2f %10.2f %10.2f  %-8s\n",
               arr[i].kode,
               arr[i].namaPanel,
               namaJenis(arr[i].jenisSensor),
               arr[i].nilaiSensor,
               arr[i].batasTemp,
               arr[i].tempAktual,
               arr[i].status);
    }
    printf("------------------------------------------------------------------------------------------\n");
}

void tampilkanRekapitulasi(const Sensor arr[], int n)
{
    int idx;

    printf("Rata-rata Temperatur : %.2f °C\n", hitungRataRataTemp(arr, n));
    printf("Total Kelebihan      : %.2f °C\n", hitungTotalKelebihan(arr, n));
    printf("Jumlah Sensor:\n");
    printf("  NORMAL   : %d\n", hitungJumlahByStatus(arr, n, "NORMAL"));
    printf("  WARNING  : %d\n", hitungJumlahByStatus(arr, n, "WARNING"));
    printf("  OVERHEAT : %d\n", hitungJumlahByStatus(arr, n, "OVERHEAT"));

    idx = cariIndexTempTertinggi(arr, n);
    if (idx >= 0) {
        printf("Sensor dengan Temperatur Tertinggi:\n");
        printf("  Kode Sensor          : %s\n",       arr[idx].kode);
        printf("  Nama Panel           : %s\n",       arr[idx].namaPanel);
        printf("  Jenis Sensor         : %s\n",       namaJenis(arr[idx].jenisSensor));
        printf("  Temperatur Aktual    : %.2f °C\n",  arr[idx].tempAktual);
        printf("  Batas Temperatur     : %.2f °C\n",  arr[idx].batasTemp);
        printf("  Kelebihan Temperatur : %.2f °C\n",  arr[idx].kelebihan);
    } else {
        printf("Belum ada data sensor.\n");
    }
    printf("==========================================================================================\n");
}

/* ==================== 2 PROSEDUR FILE ==================== */

void simpanDataKeFile(const Sensor arr[], int n, const char *namaFile)
{
    FILE *fp;
    int i;

    fp = fopen(namaFile, "w");
    if (fp == NULL) {                          /* gagal membuka file */
        printf("Gagal membuka file %s untuk ditulis!\n", namaFile);
        return;
    }
    for (i = 0; i < n; i++) {
        fprintf(fp, "%s;%s;%d;%.2f;%.2f;%.2f;%.2f;%.2f;%s\n",
                arr[i].kode, arr[i].namaPanel, arr[i].jenisSensor,
                arr[i].nilaiSensor, arr[i].batasTemp, arr[i].tempAktual,
                arr[i].persentase, arr[i].kelebihan, arr[i].status);
    }
    fclose(fp);                                /* WAJIB ditutup */
}

/* Baca file baris demi baris sampai EOF, isi arr[] dan *n. */
void muatDataDariFile(Sensor arr[], int *n, const char *namaFile)
{
    FILE *fp;
    char baris[200];
    Sensor tmp;
    int terbaca;

    *n = 0;                                    /* mulai dari kosong */
    fp = fopen(namaFile, "r");
    if (fp == NULL) {                          /* file belum ada = bukan error */
        return;
    }

    while (*n < MAX_SENSOR && fgets(baris, sizeof(baris), fp) != NULL) {
        terbaca = sscanf(baris,
                         "%9[^;];%49[^;];%d;%f;%f;%f;%f;%f;%14[^\n]",
                         tmp.kode, tmp.namaPanel, &tmp.jenisSensor,
                         &tmp.nilaiSensor, &tmp.batasTemp, &tmp.tempAktual,
                         &tmp.persentase, &tmp.kelebihan, tmp.status);
        if (terbaca == 9) {                   
            arr[*n] = tmp;
            (*n)++;
        }
    }
    fclose(fp);                               
}