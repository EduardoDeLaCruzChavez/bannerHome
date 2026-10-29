#include "WifiBase.hpp"

WifiBase::WifiBase() {
  this->tInstanceIP = nullptr;
  this->tInstanceWifi = nullptr;
  this->bIsEnableValue = false;
  this->tWIFIEvent = xEventGroupCreate();
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
}

void WifiBase::vStop() {
  esp_wifi_stop();
  return;
}

WifiBase::~WifiBase() {
  this->vStop();
  esp_wifi_deinit();
  this->vUnregisterHandlers();
  vEventGroupDelete(tWIFIEvent);
}

bool WifiBase::bStart() {
  esp_wifi_start();
  this->vWaitBits();

  return this->bIsEnable();
}

void WifiBase::vSetEventBit(const EventBits_t tBit) {
  xEventGroupSetBits(tWIFIEvent, tBit);
}

bool WifiBase::bIsEnable() { return bIsEnableValue; }

inline void WifiBase::vUnregisterHandlers() {
  if (tInstanceWifi != nullptr) {
    esp_event_handler_instance_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                          tInstanceWifi);
    tInstanceWifi = nullptr;
  } else if (tInstanceIP != nullptr) {
    esp_event_handler_instance_unregister(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                          tInstanceIP);
    tInstanceIP = nullptr;
  }
}