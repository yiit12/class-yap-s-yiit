#ifndef KUMANDA_H
#define KUMANDA_H

#include <Arduino.h>
#include "aci_sensoru.h"
#include "imu.h"

class Kumanda {

private:
    AciSensoru& aciSensor;
    IMU& imu;

public:
    Kumanda(AciSensoru& _aciSensor, IMU& _imu)
        : aciSensor(_aciSensor), imu(_imu) {}

    int readChannel(int channelInput, int minLimit, int maxLimit, int defaultValue)
    {
        int ch = pulseIn(channelInput, HIGH, 30000);
        if (ch < 100) return defaultValue;
        return map(ch, 1000, 2000, minLimit, maxLimit);
    }

    bool readSwitch(byte channelInput, bool defaultValue)
    {
        int intDefaultValue = defaultValue ? 100 : 0;
        int ch = readChannel(channelInput, 0, 100, intDefaultValue);
        return (ch > 50);
    }

    void kanal(int& ch1Value, int& ch3Value,
               bool& ch7Value, bool& ch10Value,
               int CH1, int CH3, int CH7, int CH10)
    {
        ch1Value = readChannel(CH1, 0, 255, 0);
        ch3Value = readChannel(CH3, 0, 255, 0);
        ch7Value = readSwitch(CH7, true);
        ch10Value = readSwitch(CH10, true);
    }

    void tahrik(bool ch7Value, bool ch10Value,
                int ch3Value,
                uint8_t tahrikPwm,
                uint8_t role1,
                int& ileri,
                uint8_t ebrake,
                int in1,
                int in2)
    {
        if (ch7Value == 0 && ch10Value == 0)
        {
            if (ileri == 0)
            {
                digitalWrite(role1, LOW);
                ileri = 1;
            }

            if (ch3Value > 200)
            {
                analogWrite(tahrikPwm, 115);
                digitalWrite(ebrake, HIGH);
            }
            else
            {
                analogWrite(tahrikPwm, 0);
                digitalWrite(ebrake, LOW);
            }
        }
        else
        {
            analogWrite(tahrikPwm, 0);
        }
    }

    void Dumenleme(int ch1Value,
                   uint8_t dumenyon1,
                   uint8_t dumenyon2,
                   uint8_t dumenPwm1,
                   uint8_t dumenPwm2,
                   int in1,
                   int in2)
    {
        aciSensor.aci_alma2();
        int derece = aciSensor.getDerece();

        if (ch1Value > 150 && derece < 30)
        {
            digitalWrite(dumenyon1, HIGH);
            digitalWrite(dumenyon2, LOW);
            analogWrite(dumenPwm1, 200);
            analogWrite(dumenPwm2, 200);
        }
        else
        {
            digitalWrite(dumenyon1, LOW);
            digitalWrite(dumenyon2, LOW);
            analogWrite(dumenPwm1, 0);
            analogWrite(dumenPwm2, 0);
        }
    }

    void yazdir(int ileri,
                int ch3Value,
                bool ch7Value,
                bool ch10Value,
                int ch1Value,
                int derece,
                int pc_aci,
                int imuaci)
    {
        Serial.print("ileri=");
        Serial.print(ileri);
        Serial.print(" hiz=");
        Serial.print(ch3Value);
        Serial.print(" yon=");
        Serial.println(ch1Value);
    }
};

#endif