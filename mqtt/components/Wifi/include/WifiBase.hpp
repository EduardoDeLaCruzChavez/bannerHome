#ifndef __WIFI_BASE_HPP__
#define __WIFI_BASE_HPP__
#include "esp_event.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include <string.h>

#include "lwip/err.h"
#include "lwip/sys.h"

class WifiBase {
protected:
  EventGroupHandle_t tWIFIEvent;
  esp_event_handler_instance_t tInstanceIP;
  esp_event_handler_instance_t tInstanceWifi;
  bool bIsEnableValue;

  virtual void vWaitBits() = 0;
  virtual void vInitType() = 0;
  inline void vUnregisterHandlers();

public:
  WifiBase();
  ~WifiBase();
  bool bStart();
  virtual void vStop() = 0;
  void vSetEventBit(const EventBits_t tBit);
  bool bIsEnable();
};

#endif