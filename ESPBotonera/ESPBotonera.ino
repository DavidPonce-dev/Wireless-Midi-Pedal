#include "ESPNowManager.h"
#include "Boton.h"
#include "Potenciometro.h"

uint8_t receiverMac[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

ESPNowManager espNow(receiverMac);

Boton botones[] = {
  Boton(2, 1),
  Boton(4, 2),
  Boton(5, 3),
  Boton(18, 4),
  Boton(19, 5),
  Boton(23, 6)
};

Potenciometro pedal(36, 7, 4);

enum DataType : uint8_t {
  TYPE_BUTTON = 0x01,
  TYPE_PEDAL = 0x02
};

struct MidiMessage {
  uint8_t type;
  uint8_t numero;
  uint8_t valor;
};

void setup() {
  Serial.begin(115200);

  analogReadResolution(7);
  pedal.begin();

  if (!espNow.begin()) {
    Serial.println("Error iniciando ESP-NOW");
  }
}

void loop() {
  MidiMessage msg;

  for (int i = 0; i < 6; i++) {
    botones[i].loop();
    if (botones[i].siCambio()) {
      msg.type = TYPE_BUTTON;
      msg.numero = botones[i].getNumero();
      msg.valor = botones[i].getEstado();

      espNow.send((uint8_t *)&msg, sizeof(msg));
      Serial.printf("Boton: %d Estado: %d\n", msg.numero, msg.valor);
    }
  }

  pedal.loop();
  if (pedal.siCambio()) {
    msg.type = TYPE_PEDAL;
    msg.numero = pedal.getCcNumber();
    msg.valor = pedal.getValor();

    espNow.send((uint8_t *)&msg, sizeof(msg));
    Serial.printf("Pedal: CC%d valor %d\n", msg.numero, msg.valor);
  }

  delay(10);
}
