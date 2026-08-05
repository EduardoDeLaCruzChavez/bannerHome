#ifndef __WIFI_EVENT_HANDLERS_HPP__
#define __WIFI_EVENT_HANDLERS_HPP__
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"

void vEventHandlerStation(void *vpArgs, esp_event_base_t tEventBase,
                          int32_t i32ID, void *vpData);

void vEventHandlerAP(void *vpArgs, esp_event_base_t tEventBase, int32_t i32ID,
                     void *vpData);
#endif