#include <esp_now.h>
#include <WiFi.h>
#include "USB.h"
#include "USBMIDI.h"

uint8_t senderMac[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};

enum DataType : uint8_t {
  TYPE_BUTTON = 0x01,
  TYPE_PEDAL = 0x02
};

struct MidiMessage {
  uint8_t type;
  uint8_t numero;
  uint8_t valor;
};

void OnDataRecv(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
  if (memcmp(info->src_addr, senderMac, 6) != 0) return;
  if (len != sizeof(MidiMessage)) return;

  MidiMessage *msg = (MidiMessage *)incomingData;

  switch (msg->type) {
    case TYPE_BUTTON:
      if (msg->valor > 0) {
        USBMIDI.noteOn(msg->numero, 64, 1);
      } else {
        USBMIDI.noteOff(msg->numero, 64, 1);
      }
      Serial.printf("Boton: %d Estado: %d\n", msg->numero, msg->valor);
      break;

    case TYPE_PEDAL:
      USBMIDI.controlChange(msg->numero, msg->valor, 1);
      Serial.printf("Pedal: CC%d Valor: %d\n", msg->numero, msg->valor);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error inicializando ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);

  USBMIDI.begin();

  Serial.println("ESP-NOW Reciber MIDI listo");
}

void loop() {
  USBMIDI.task();
}
