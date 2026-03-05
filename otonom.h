#ifndef OTONOM_H
#define OTONOM_H

#include <Arduino.h>
#include "aci_sensoru.h"

class Otonom {

private:
    AciSensoru& aciSensor;

public:
    Otonom(AciSensoru& _aciSensor)
        : aciSensor(_aciSensor) {}

    void otonom(uint8_t tahrikPwm,
                uint8_t dumenPwm1,
                uint8_t dumenPwm2,
                uint8_t dumenyon1,
                uint8_t dumenyon2,
                int pc_aci)
    {
        analogWrite(tahrikPwm, 120);

        if (pc_aci > 0)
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
};

#endif