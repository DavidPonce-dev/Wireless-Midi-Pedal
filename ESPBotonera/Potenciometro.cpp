#include "Arduino.h"
#include "Potenciometro.h"

Potenciometro::Potenciometro(byte p, byte cc, byte t) {
  pin = p;
  ccNumber = cc;
  threshold = t;
}

void Potenciometro::begin() {
  pinMode(pin, INPUT);
  valorAnterior = analogRead(pin);
  valor = valorAnterior;
  cambiado = false;
}

byte Potenciometro::loop() {
  valor = analogRead(pin);
  if (abs(valor - valorAnterior) >= threshold) {
    valorAnterior = valor;
    cambiado = true;
  } else {
    cambiado = false;
  }
  return valor;
}

byte Potenciometro::getValor() {
  return valor;
}

bool Potenciometro::siCambio() {
  if (cambiado) {
    cambiado = false;
    return true;
  }
  return false;
}

byte Potenciometro::getCcNumber() {
  return ccNumber;
}
