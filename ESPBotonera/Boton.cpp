#include "Arduino.h"
#include "Boton.h"

Boton::Boton(){}

Boton::Boton(byte p, byte n){
  pin = p;
  numero = n;
  pinMode(pin, INPUT);
}
Boton::Boton(byte p, byte n, bool h){
  pin = p;
  numero = n;
  dosPosiciones = h;
  pinMode(pin, INPUT);
}

bool Boton::getEstado(){
  return estado;
}

byte Boton::getNumero(){
  return numero;
}

bool Boton::siCambio(){
  if(cambiado){
    cambiado = 0;
    return 1;
  }
    return 0;
}
    
void Boton::loop(){
  bool e = digitalRead(pin);
  if(e != estadoAnterior){
    estadoAnterior = e;
    if(dosPosiciones && e){
      estado = !estado;
      cambiado = 1;
    }else if(!dosPosiciones){
      estado = e;
      cambiado = 1;
    }
  }
}
