#include <Arduino.h>
#include "SISTEM.h"

Sistem sistem;

void setup()
{
    sistem.baslat();
}

void loop()
{
    sistem.guncelle();
}