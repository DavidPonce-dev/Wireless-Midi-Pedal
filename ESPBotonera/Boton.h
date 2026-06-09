#ifndef Boton_h
#define Boton_h

#include "Arduino.h"

class Boton{
  public:
    Boton();
    Boton(byte p, byte n);
    Boton(byte p, byte n, bool h);
    bool getEstado();
    bool siCambio();
    byte getNumero();
    void loop();

  private:
    byte pin;
    byte numero;
    bool dosPosiciones;
    bool estado;
    bool estadoAnterior;
    bool cambiado;
};
#endif
