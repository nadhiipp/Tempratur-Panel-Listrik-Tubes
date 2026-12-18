
#include <stdio.h>
#include <stdlib.h>
#include "sensor.h"
#include "monitoring.h"

#define FILE_DATA "data_sensor.txt"


static void bersihkanBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* sengaja kosong: hanya membuang karakter */
    }
}

/* Baca 1 baris lalu ubah jadi integer. Gagal/bukan angka -> 0 (tidak valid). */
static int bacaInteger(void)
{
    char baris[100];
    int nilai;

    if (fgets(baris, sizeof(baris), stdin) == NULL) {
        printf("\nInput berakhir. Program berhenti.\n");
        exit(1);
    }
    if (sscanf(baris, "%d", &nilai) != 1) return 0;
    return nilai;
}

int main(void)
{
    Sensor daftar[MAX_SENSOR];   /* LOKAL di main, bukan global */
    int jumlah = 0;              /* banyak data yang sudah tercatat */
    int batasN;                  /* N = kapasitas sensor dari user  */
    int pilihan;

    /* 1) Baca N sampai valid (1..20) */
    do {
        printf("Masukkan jumlah sensor (1-20): ");
        batasN = bacaInteger();
        if (batasN < 1 || batasN > MAX_SENSOR) {
            printf("Jumlah sensor tidak valid! Masukkan jumlah sensor antara 1 sampai 20\n");
        }
    } while (batasN < 1 || batasN > MAX_SENSOR);

    /* 2) Muat data lama dari file (jika ada) */
    muatDataDariFile(daftar, &jumlah, FILE_DATA);
    if (jumlah > batasN) batasN = jumlah;      /* jangan buang data lama */
    if (jumlah > 0) printf("%d data lama dimuat dari %s\n", jumlah, FILE_DATA);

    /* 3) Loop menu */
    do {
        printf("\nSISTEM MONITORING SENSOR TEMPERATUR PANEL LISTRIK\n");
        printf("Jenis Sensor: Celsius | Fahrenheit | Kelvin\n");
        printf("\nMenu\n1. Input Data\n2. Cetak Data\n3. Keluar Program\n");
        printf("Pilihan : ");
        pilihan = bacaInteger();

        switch (pilihan) {
        case 1:
            if (jumlah >= batasN) {
                printf("Kapasitas sensor penuh (%d dari %d).\n", jumlah, batasN);
            } else {
                inputSatuSensor(&daftar[jumlah], jumlah + 1);
                bersihkanBuffer();                      /* rapikan sisa scanf */
                prosesKomputasiSensor(&daftar[jumlah]); /* hitung data baru   */
                jumlah++;
                simpanDataKeFile(daftar, jumlah, FILE_DATA);
                printf("Data berhasil ditambahkan dan disimpan.\n");
            }
            break;
        case 2:
            if (jumlah == 0) {
                printf("Belum ada data sensor.\n");
            } else {
                tampilkanTabelSensor(daftar, jumlah);
                tampilkanRekapitulasi(daftar, jumlah);
            }
            break;
        case 3:
            printf("Program selesai.\n");
            break;
        default:
            printf("nilai opsi menu tidak valid, masukkan nilai 1, 2 atau 3.\n");
        }
    } while (pilihan != 3);

    return 0;
}