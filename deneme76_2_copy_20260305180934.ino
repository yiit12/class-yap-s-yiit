#ifndef SISTEM_H
#define SISTEM_H

#include <Arduino.h>
#include "aci_sensoru.h"
#include "kumanda.h"
#include "otonom.h"
#include "serial.h"
#include "imu.h"
#include "fren.h"

class Sistem {

private:

    // -------- PIN TANIMLARI --------
    constexpr static uint8_t ENC_A = 6;
    constexpr static uint8_t ENC_B = 7;

    constexpr static uint8_t in1 = 39;
    constexpr static uint8_t in2 = 40;

    constexpr static uint8_t CH3 = 3;
    constexpr static uint8_t CH7 = 25;
    constexpr static uint8_t CH1 = 5;
    constexpr static uint8_t CH10 = 2;

    constexpr static uint8_t tahrikPwm = 9;
    constexpr static uint8_t role1 = 12;
    constexpr static uint8_t dumenyon1 = 24;
    constexpr static uint8_t dumenyon2 = 4;
    constexpr static uint8_t dumenPwm1 = 10;
    constexpr static uint8_t dumenPwm2 = 11;
    constexpr static uint8_t ebrake = 21;

    volatile int32_t position = 0;

    // -------- MODÜLLER --------
    AciSensoru aciSensor;
    IMU imu;
    SerialHaberlesme serialNode;
    Fren fren;
    Kumanda kumanda;
    Otonom otonomMod;

    // -------- DURUM DEĞİŞKENLERİ --------
    int ch1Value = 0;
    int ch3Value = 0;
    bool ch7Value = false;
    bool ch10Value = false;
    int ileri = 0;

public:

    Sistem()
        : fren(in1, in2),
          kumanda(aciSensor, imu),
          otonomMod(aciSensor)
    {
    }

    void baslat()
    {
        Serial.begin(9600);
        Serial.setTimeout(1);

        imu.imuBaslat();

        // Giriş Pinleri
        pinMode(CH3, INPUT);
        pinMode(CH7, INPUT);
        pinMode(CH1, INPUT);
        pinMode(CH10, INPUT);

        // Çıkış Pinleri
        pinMode(tahrikPwm, OUTPUT);
        pinMode(role1, OUTPUT);
        pinMode(dumenyon1, OUTPUT);
        pinMode(dumenyon2, OUTPUT);
        pinMode(dumenPwm1, OUTPUT);
        pinMode(dumenPwm2, OUTPUT);
        pinMode(ebrake, OUTPUT);

        digitalWrite(ebrake, LOW);
    }

    void guncelle()
    {
        // Sensör Güncelle
        imu.imuOku();
        serialNode.dataAl();

        // Kumanda Kanalları Oku
        kumanda.kanal(
            ch1Value,
            ch3Value,
            ch7Value,
            ch10Value,
            CH1, CH3, CH7, CH10
        );

        // ===== MANUEL MOD =====
        if (ch7Value == 0 && ch10Value == 0)
        {
            kumanda.tahrik(
                ch7Value,
                ch10Value,
                ch3Value,
                tahrikPwm,
                role1,
                ileri,
                ebrake,
                in1,
                in2
            );

            kumanda.Dumenleme(
                ch1Value,
                dumenyon1,
                dumenyon2,
                dumenPwm1,
                dumenPwm2,
                in1,
                in2
            );
        }
        else
        {
            // ===== OTONOM MOD =====
            otonomMod.otonom(
                tahrikPwm,
                dumenPwm1,
                dumenPwm2,
                dumenyon1,
                dumenyon2,
                serialNode.getPcAci()
            );
        }

        // Debug
        kumanda.yazdir(
            ileri,
            ch3Value,
            ch7Value,
            ch10Value,
            ch1Value,
            aciSensor.getDerece(),
            serialNode.getPcAci(),
            imu.getAci()
        );
    }
};

#endif