#include "Banner.hpp"
#include "WifiSta.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "BannerHome";
static void vBannerHomeTask(void *pvParams);

void vBannerHome(TYPE_BANNER &tBanner) {
  xTaskCreate(vBannerHomeTask, "BannerHome", 1024 * 2, &tBanner, 18, NULL);
  return;
}

static void vBannerHomeTask(void *pvParams) {

  if (pvParams == NULL) {
    ESP_LOGD(TAG, "NULL param");
    return;
  }

  TYPE_BANNER *tBanner = (TYPE_BANNER *)pvParams;
  WifiSta tWifiSta = WifiSta();

  tBanner->bRunning = true;
  tWifiSta.vInitType();
  tWifiSta.bStart();

  while (tBanner->bRunning == true) {
    // print hour

    // print measure

    vTaskDelay(500 / portTICK_PERIOD_MS);
  }

  vTaskDelete(NULL);
}