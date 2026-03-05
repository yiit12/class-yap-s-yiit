#ifndef ACI_SENSORU_H
#define ACI_SENSORU_H

#include <Arduino.h>

class AciSensoru {
private:
    int derece;

public:
    AciSensoru() : derece(0) {}

    void aci_alma2()
    {
        // Örnek okuma (kendi sensör kodunu buraya koy)
        derece = analogRead(A0) / 10;
    }

    int getDerece()
    {
        return derece;
    }
};

#endif