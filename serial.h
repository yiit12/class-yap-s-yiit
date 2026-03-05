#ifndef IMU_H
#define IMU_H

#include <Arduino.h>

class IMU {
private:
    int aci;

public:
    IMU() : aci(0) {}

    void imuBaslat()
    {
        // IMU init kodu
    }

    void imuOku()
    {
        aci = analogRead(A1) / 10;  // örnek
    }

    int getAci()
    {
        return aci;
    }
};

#endif