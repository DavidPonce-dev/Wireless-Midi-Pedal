#ifndef ESPNowManager_h
#define ESPNowManager_h

#include "Arduino.h"
#include <esp_now.h>

class ESPNowManager {
  public:
    ESPNowManager(const uint8_t *peerMac);
    bool begin();
    esp_err_t send(const uint8_t *data, size_t len);

  private:
    bool addPeer();

    uint8_t peerMac[6];
};

#endif
