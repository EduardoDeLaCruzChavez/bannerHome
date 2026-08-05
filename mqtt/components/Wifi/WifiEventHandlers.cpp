#include "Wifi/include/WifiEventHandlers.hpp"
#include "Wifi/include/WifiAP.hpp"
#include "Wifi/include/WifiSta.hpp"
#include "esp_mac.h"

static const char *TAG_STA = "Handler station";
static const char *TAG_AP = "Handler AP";

void vEventHandlerStation(void *vpArgs, esp_event_base_t tEventBase,
                          int32_t i32ID, void *vpData) {
  if (vpArgs == nullptr)
    return;
  WifiSta *ptStation = static_cast<WifiSta *>(vpArgs);

  if (tEventBase == WIFI_EVENT) {
    switch (i32ID) {
    case WIFI_EVENT_STA_START:
      esp_wifi_connect();
      break;

    case WIFI_EVENT_STA_DISCONNECTED: {
      auto *event = static_cast<wifi_event_sta_disconnected_t *>(vpData);
      if (event != nullptr) {
        ESP_LOGI(TAG_STA, "Connect to the AP fail. Reason: %d", event->reason);
      } else {
        ESP_LOGI(TAG_STA, "Connect to the AP fail");
      }
      ptStation->vTryReconnect();
      break;
    }

    default:
      break;
    }
  }

  else if (tEventBase == IP_EVENT) {
    switch (i32ID) {
    case IP_EVENT_STA_GOT_IP: {
      ptStation->vSetEventBit(WIFI_CONNECTED_BIT);
      break;
    }
    default:
      break;
    }
  }
}

void vEventHandlerAP(void *vpArgs, esp_event_base_t tEventBase, int32_t i32ID,
                     void *vpData) {

  if (vpArgs == nullptr)
    return;

  WifiAP *ptAP = static_cast<WifiAP *>(vpArgs);

  if (tEventBase == WIFI_EVENT) {
    switch (i32ID) {
    case WIFI_EVENT_AP_START: {
      ptAP->vSetEventBit(WIFI_AP_START);
      break;
    }
    case WIFI_EVENT_AP_STACONNECTED: {
      auto *event = static_cast<wifi_event_ap_staconnected_t *>(vpData);
      if (event != nullptr) {
        ESP_LOGD(TAG_AP, "Station " MACSTR " joined, AID=%d",
                 MAC2STR(event->mac), event->aid);
      }
      break;
    }

    case WIFI_EVENT_AP_STADISCONNECTED: {
      auto *event = static_cast<wifi_event_ap_stadisconnected_t *>(vpData);
      if (event != nullptr) {
        ESP_LOGD(TAG_AP, "Station " MACSTR " left, AID=%d, reason:%d",
                 MAC2STR(event->mac), event->aid, event->reason);
      }
      break;
    }

    default:
      break;
    }
  }
}
