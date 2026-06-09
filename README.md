# Pedalera MIDI con ESP-NOW

Sistema de pedalera MIDI inalámbrica usando ESP-NOW entre dos ESP32. Baja latencia, sin necesidad de router WiFi.

## Arquitectura

```
ESP32 Botonera ──ESP-NOW(3bytes)──> ESP32 Receiver ──USB──> DAW / Ampli
(GPIO 2,4,5,                           (ESP32-S2/S3)
 18,19,23 +
 GPIO 36)
```

- **Botonera**: 6 botones + 1 pedal de expresión → envía por ESP-NOW
- **Receiver**: recibe → envía MIDI USB nativo (TinyUSB)
- **Sin Arduino**, sin router, sin WiFi network

## Hardware

| Dispositivo | Board | Notas |
|-------------|-------|-------|
| Botonera | ESP32 (cualquier modelo) | Lee botones y pedal |
| Receiver | ESP32-S2 o ESP32-S3 | Necesita USB nativo para MIDI |

### Pines Botonera

| Componente | Pin | Función |
|------------|-----|---------|
| Botón 1 | GPIO 2 | Note On/Off - Nota 1 |
| Botón 2 | GPIO 4 | Note On/Off - Nota 2 |
| Botón 3 | GPIO 5 | Note On/Off - Nota 3 |
| Botón 4 | GPIO 18 | Note On/Off - Nota 4 |
| Botón 5 | GPIO 19 | Note On/Off - Nota 5 |
| Botón 6 | GPIO 23 | Note On/Off - Nota 6 |
| Potenciómetro | GPIO 36 | CC7 (Volume) |

### Conexión del potenciómetro

```
3.3V ───┬─── Potenciómetro ───┬─── GND
        │                      │
        └──── GPIO 36 (ADC) ───┘
```

## Cómo funciona ESP-NOW

ESP-NOW es **connectionless** (como UDP). No hay handshake ni pairing:

1. La botonera registra la MAC del receiver **una vez** en `begin()`
2. Envía paquetes de 3 bytes directamente a esa MAC
3. El receiver filtra por MAC origen — ignora todo lo demás
4. Si el receiver se apaga y vuelve, **no hace falta reconectar**. Los paquetes llegan solos.

### Protocolo de datos (3 bytes)

```
┌──────┬────────┬───────┐
│ Type │ Numero │ Valor │
├──────┼────────┼───────┤
│ 0x01 │ 1-6    │ 0 ó 1 │  ← Botón
│ 0x02 │ 7      │ 0-127 │  ← Pedal (CC7)
└──────┴────────┴───────┘
```

## Configuración

### 1. Obtener las MAC

**MAC de la Botonera** (subir este sketch temporal):
```cpp
#include <WiFi.h>
void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.println(WiFi.macAddress());
}
void loop() {}
```

**MAC del Receiver** (mismo sketch).

### 2. Configurar MAC en el código

**En `ESPBotonera/ESPBotonera.ino`** — MAC del receiver:
```cpp
uint8_t receiverMac[] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
```

**En `ESPReciber/ESPReciber.ino`** — MAC de la botonera:
```cpp
uint8_t senderMac[] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};
```

### 3. Compilar y subir

Requisitos:
- **Arduino IDE** o **PlatformIO**
- **ESP32 Arduino Core 3.x** (necesario para `USBMIDI.h`)
- Board del receiver: **ESP32S2** o **ESP32S3 Dev Module**
- Board de la botonera: cualquier ESP32

### 4. Verificar

Abrir monitor serial en ambos dispositivos:
- **Botonera**: `ESP-NOW listo` + logs de botones/pedal
- **Receiver**: `ESP-NOW Reciber MIDI listo` + logs de MIDI

## MIDI Mapping

| Entrada | Tipo MIDI | Canal | Parámetros |
|---------|-----------|-------|------------|
| Botón 1-6 presionado | Note On | 1 | Note=1-6, Velocity=64 |
| Botón 1-6 soltado | Note Off | 1 | Note=1-6, Velocity=64 |
| Potenciómetro | Control Change | 1 | CC=7 (Volume), Value=0-127 |

## Estructura del proyecto

```
Pedalera/
├── ESPBotonera/
│   ├── ESPBotonera.ino      # Main: lee botones/pedal, envía ESP-NOW
│   ├── Boton.h / .cpp       # Clase botón con debounce
│   ├── Potenciometro.h / .cpp # Clase pedal con threshold
│   └── ESPNowManager.h / .cpp # Gestión de conexión ESP-NOW
└── ESPReciber/
    └── ESPReciber.ino       # Recibe ESP-NOW, envía MIDI USB
```

## Clases

### Boton
```cpp
Boton(pin, numero);              // Constructor
boton.loop();                    // Lee estado, detecta cambio
boton.siCambio();                // true si cambió (una vez)
boton.getNumero();               // Número de botón
boton.getEstado();               // true/false
```

### Potenciometro
```cpp
Potenciometro(pin, ccNumber, threshold);  // Constructor
pedal.begin();                             // Inicializa pin
pedal.loop();                              // Lee ADC con threshold
pedal.siCambio();                          // true si cambió >= threshold
pedal.getValor();                          // 0-127
pedal.getCcNumber();                       // Número de CC
```

### ESPNowManager
```cpp
ESPNowManager(receiverMac);  // Constructor
espNow.begin();              // Inicia ESP-NOW, registra peer
espNow.send(data, len);      // Envía paquete
```

## Notas

- El threshold del pedal (default: 4) evita saturar con ruido del ADC
- ESP-NOW no necesita WiFi network — funciona punto a punto
- Latencia típica: **<5ms** (vs ~50-100ms de WebSocket+JSON)
- El receiver acepta datos **solo** de la MAC configurada
