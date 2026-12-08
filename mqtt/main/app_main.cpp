
#include <inttypes.h>

#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

#include "Banner.hpp"
#include "InitDevice.h"
#include "States.h"

const char *TAG = "System";

extern "C" void app_main(void) {

  TYPE_STATE tCurrentState = BH_INIT_DEVICE_STATE;
  TYPE_BANNER tBanner;
  memset(&tBanner, 0, sizeof(TYPE_BANNER));

  tBanner.bRunning = false;

  ESP_LOGI(TAG, "IDF version: %s", esp_get_idf_version());
  ESP_LOGI(TAG, "Startup..");
  ESP_LOGI(TAG, "Free memory: %" PRIu32 " bytes", esp_get_free_heap_size());

  vSetLogLevel();

  while (1) {

    switch (tCurrentState) {

    case BH_INIT_DEVICE_STATE: {
      vInitMemFlash();
      vInitWifiComponent();

      tCurrentState = BH_CONFIG_DEVICE_STATE;
      break;
    }

    case BH_CONFIG_DEVICE_STATE: {

      tCurrentState = BH_START_STATE;
      break;
    }

    case BH_START_STATE: {
      vBannerHome(tBanner);
      break;
    }

    default: {
      esp_restart();
      break;
    }
    }

    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
  }
}
