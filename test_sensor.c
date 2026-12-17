#include <stdio.h>
#include "sensor.h"

int main() {
    Sensor s1, s2, s3;

    /* Uji data contoh seperti pada PDF dengan jenisSensor berupa string (termasuk variasi huruf) */
    initSensor(&s1, "T01", "Panel Distribusi Utama", "celcius", 40.0f, 60.0f);
    initSensor(&s2, "T02", "Panel Motor Conveyor", "FAHRENHEIT", 122.0f, 60.0f);
    initSensor(&s3, "T03", "Panel MCC Produksi", "Kelvin", 343.15f, 60.0f);

    prosesKomputasiSensor(&s1);
    prosesKomputasiSensor(&s2);
    prosesKomputasiSensor(&s3);

    printf("%s (%s) | Temp: %.2f C | %.2f%% | Status: %s | Lebih: %.2f\n",
            s1.kode, s1.jenisSensor, s1.tempAktual, s1.persentase, s1.status, s1.kelebihan);
    printf("%s (%s) | Temp: %.2f C | %.2f%% | Status: %s | Lebih: %.2f\n",
            s2.kode, s2.jenisSensor, s2.tempAktual, s2.persentase, s2.status, s2.kelebihan);
    printf("%s (%s) | Temp: %.2f C | %.2f%% | Status: %s | Lebih: %.2f\n",
            s3.kode, s3.jenisSensor, s3.tempAktual, s3.persentase, s3.status, s3.kelebihan);

    /* Uji validasi jenis salah & nilai negatif */
    printf("Tes jenis 'Reamur' (harus 0): %d\n",
            isValidSensor("T99", "Tes", "Reamur", 50.0f, 60.0f));
    printf("Tes nilai -5 (harus 0): %d\n",
            isValidSensor("T99", "Tes", "Celsius", -5.0f, 60.0f));

        /* Tes kode kosong & nama kosong (harus 0) */
    printf("Tes kode kosong (harus 0): %d\n",
            isValidSensor("", "Panel A", "Celsius", 40.0f, 60.0f));
    printf("Tes nama kosong (harus 0): %d\n",
            isValidSensor("T99", "", "Celsius", 40.0f, 60.0f));

    /* Tes nilai = 0 & batas <= 0 (harus 0, karena syaratnya > 0) */
    printf("Tes nilai 0 (harus 0): %d\n",
            isValidSensor("T99", "Tes", "Celsius", 0.0f, 60.0f));
    printf("Tes batas 0 (harus 0): %d\n",
            isValidSensor("T99", "Tes", "Celsius", 40.0f, 0.0f));

    /* Tes data valid (harus 1) */
    printf("Tes data valid (harus 1): %d\n",
            isValidSensor("T04", "Panel Utility", "Fahrenheit", 140.0f, 70.0f));
    return 0;
}