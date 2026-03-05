#ifndef FREN_H
#define FREN_H

#include <Arduino.h>

class Fren {
private:
    uint8_t in1;
    uint8_t in2;

public:
    Fren(uint8_t _in1, uint8_t _in2)
        : in1(_in1), in2(_in2) {}

    void frenle()
    {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
    }

    void frenBirak()
    {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
    }
};

#endif