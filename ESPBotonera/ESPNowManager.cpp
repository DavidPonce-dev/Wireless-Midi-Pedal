#include "Arduino.h"
#include "ESPNowManager.h"

ESPNowManager::ESPNowManager(const uint8_t *peerMac) {
  memcpy(this->peerMac, peerMac, 6);
}

bool ESPNowManager::begin() {
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error inicializando ESP-NOW");
    return false;
  }

  esp_now_register_send_cb([](const uint8_t *mac_addr, esp_now_send_status_t status) {
    if (status != ESP_NOW_SEND_SUCCESS) {
      Serial.println("Send FAIL");
    }
  });

  if (!addPeer()) {
    Serial.println("Error agregando peer");
    return false;
  }

  Serial.println("ESP-NOW listo");
  return true;
}

esp_err_t ESPNowManager::send(const uint8_t *data, size_t len) {
  return esp_now_send(peerMac, data, len);
}

bool ESPNowManager::addPeer() {
  esp_now_peer_info_t peerInfo;
  memset(&peerInfo, 0, sizeof(peerInfo));
  memcpy(peerInfo.peer_addr, peerMac, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  esp_err_t result = esp_now_add_peer(&peerInfo);
  return (result == ESP_OK) || (result == ESP_ERR_ESPNOW_EXIST);
}
