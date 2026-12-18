
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "sensor.h"
#include "monitoring.h"

static int lulus = 0, gagal = 0;

static void cekAngka(const char *nama, float hasil, float harapan)
{
    if (fabs(hasil - harapan) < 0.01) { printf("[LULUS] %s = %.2f\n", nama, hasil); lulus++; }
    else { printf("[GAGAL] %s: hasil %.2f, harapan %.2f\n", nama, hasil, harapan); gagal++; }
}
static void cekInt(const char *nama, int hasil, int harapan)
{
    if (hasil == harapan) { printf("[LULUS] %s = %d\n", nama, hasil); lulus++; }
    else { printf("[GAGAL] %s: hasil %d, harapan %d\n", nama, hasil, harapan); gagal++; }
}
static void cekTeks(const char *nama, const char *hasil, const char *harapan)
{
    if (strcmp(hasil, harapan) == 0) { printf("[LULUS] %s = %s\n", nama, hasil); lulus++; }
    else { printf("[GAGAL] %s: hasil %s, harapan %s\n", nama, hasil, harapan); gagal++; }
}

int main(void)
{
    Sensor data[MAX_SENSOR], muat[MAX_SENSOR];
    int jumlahMuat = 0, i;
    char status[15];

    printf("=== UJI MODUL SENSOR (Orang A) ===\n");
    cekAngka("konversi Celsius 40",  konversiKeCelsius("Celsius", 40.0f), 40.0f);
    cekAngka("konversi 122 F",       konversiKeCelsius("Fahrenheit", 122.0f), 50.0f);
    cekAngka("konversi 343.15 K",    konversiKeCelsius("Kelvin", 343.15f), 70.0f);
    cekAngka("konversi huruf besar", konversiKeCelsius("KELVIN", 343.15f), 70.0f);
    cekAngka("persentase 70/60",     hitungPersentase(70.0f, 60.0f), 116.67f);
    tentukanStatus(66.67f, status);  cekTeks("status 66.67%", status, "NORMAL");
    tentukanStatus(80.0f, status);   cekTeks("status 80% (batas bawah)", status, "WARNING");
    tentukanStatus(100.0f, status);  cekTeks("status 100% (batas atas)", status, "WARNING");
    tentukanStatus(116.67f, status); cekTeks("status 116.67%", status, "OVERHEAT");
    cekAngka("kelebihan OVERHEAT",       hitungKelebihan(70.0f, 60.0f, 116.67f), 10.0f);
    cekAngka("kelebihan bukan OVERHEAT", hitungKelebihan(50.0f, 60.0f, 83.33f), 0.0f);
    cekInt("valid: data benar",    isValidSensor("T01", "Panel", "Celsius", 40, 60), 1);
    cekInt("valid: nama kosong",   isValidSensor("T01", "", "Celsius", 40, 60), 0);
    cekInt("valid: jenis Reamur",  isValidSensor("T01", "Panel", "Reamur", 40, 60), 0);
    cekInt("valid: nilai negatif", isValidSensor("T01", "Panel", "Celsius", -5, 60), 0);
    cekInt("valid: batas 0",       isValidSensor("T01", "Panel", "Celsius", 40, 0), 0);

    /* data contoh dari PDF */
    initSensor(&data[0], "T01", "Panel Distribusi Utama", "Celsius",    40.00f, 60.0f);
    initSensor(&data[1], "T02", "Panel Motor Conveyor",   "Fahrenheit", 122.00f, 60.0f);
    initSensor(&data[2], "T03", "Panel MCC Produksi",     "Kelvin",     343.15f, 60.0f);
    initSensor(&data[3], "T04", "Panel Utility",          "Fahrenheit", 140.00f, 70.0f);
    for (i = 0; i < 4; i++) prosesKomputasiSensor(&data[i]);

    printf("\n=== UJI MODUL MONITORING (Orang B) ===\n");
    cekAngka("rata-rata temp",       hitungRataRataTemp(data, 4), 55.0f);
    cekAngka("rata-rata n=0",        hitungRataRataTemp(data, 0), 0.0f);
    cekAngka("total kelebihan",      hitungTotalKelebihan(data, 4), 10.0f);
    cekInt("jumlah NORMAL",          hitungJumlahByStatus(data, 4, "NORMAL"), 1);
    cekInt("jumlah WARNING",         hitungJumlahByStatus(data, 4, "WARNING"), 2);
    cekInt("jumlah OVERHEAT",        hitungJumlahByStatus(data, 4, "OVERHEAT"), 1);
    cekInt("indeks tertinggi (T03)", cariIndexTempTertinggi(data, 4), 2);
    cekInt("indeks tertinggi n=0",   cariIndexTempTertinggi(data, 0), -1);

    printf("\n=== UJI FILE I/O ===\n");
    simpanDataKeFile(data, 4, "test_data.txt");
    muatDataDariFile(muat, &jumlahMuat, "test_data.txt");
    cekInt("jumlah data terbaca", jumlahMuat, 4);
    cekTeks("kode data ke-3", muat[2].kode, "T03");
    cekTeks("nama data ke-3", muat[2].namaPanel, "Panel MCC Produksi");
    cekTeks("jenis data ke-3", muat[2].jenisSensor, "Kelvin");
    cekAngka("tempAktual data ke-3", muat[2].tempAktual, 70.0f);
    cekTeks("status data ke-3", muat[2].status, "OVERHEAT");
    muatDataDariFile(muat, &jumlahMuat, "file_tidak_ada.txt");
    cekInt("file tidak ada -> n = 0", jumlahMuat, 0);

    printf("\n=== TAMPILAN (cek visual) ===\n");
    tampilkanTabelSensor(data, 4);
    tampilkanRekapitulasi(data, 4);

    printf("\nHASIL: %d lulus, %d gagal\n", lulus, gagal);
    return gagal == 0 ? 0 : 1;
}