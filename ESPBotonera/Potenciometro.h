#ifndef Potenciometro_h
#define Potenciometro_h

#include "Arduino.h"

class Potenciometro {
  public:
    Potenciometro(byte pin, byte ccNumber, byte threshold = 4);
    void begin();
    byte loop();
    byte getValor();
    bool siCambio();
    byte getCcNumber();

  private:
    byte pin;
    byte ccNumber;
    byte threshold;
    byte valor;
    byte valorAnterior;
    bool cambiado;
};

#endif
