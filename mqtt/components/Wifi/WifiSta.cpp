#include "WifiSta.hpp"
#include "WifiEventHandlers.hpp"

#define WIFI_STA_RETRYS 5

static const char *TAG_STA = "WifiSta";

WifiSta::WifiSta() : WifiBase() {}

void WifiSta::vInitType() {
  ESP_LOGI(TAG_STA, "ESP_WIFI_MODE_STA");

  wifi_init_config_t tInitConf = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&tInitConf));
  esp_netif_create_default_wifi_sta();

  wifi_config_t tConfigSta;
  memset(&tConfigSta, 0, sizeof(tConfigSta));

  tConfigSta.sta.scan_method = WIFI_ALL_CHANNEL_SCAN;
  tConfigSta.sta.failure_retry_cnt = WIFI_STA_RETRYS;

  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &tConfigSta));
  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      WIFI_EVENT, ESP_EVENT_ANY_ID, &vEventHandlerStation, this,
      &tInstanceWifi));

  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      IP_EVENT, IP_EVENT_STA_GOT_IP, &vEventHandlerStation, this,
      &tInstanceIP));
}

void WifiSta::vWaitBits() {
  EventBits_t bits =
      xEventGroupWaitBits(tWIFIEvent, WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
                          pdFALSE, pdFALSE, portMAX_DELAY);

  if (bits & WIFI_CONNECTED_BIT) {
    ESP_LOGD(TAG_STA, "Connected to ap");
    this->s8RetryNum = 0;
    this->bIsEnableValue = true;
  } else if (bits & WIFI_FAIL_BIT) {
    ESP_LOGD(TAG_STA, "Failed to connect to ap");
  } else {
    ESP_LOGD(TAG_STA, "Unexpected event");
  }
}

void WifiSta::vStop() { esp_wifi_disconnect(); }

void WifiSta::vTryReconnect() {
  if (this->s8RetryNum < WIFI_STA_RETRYS) {
    esp_wifi_connect();
    s8RetryNum++;
    ESP_LOGI(TAG_STA, "Retry to connect to the AP");
  } else {
    this->vSetEventBit(WIFI_FAIL_BIT);
  }
}

void WifiSta::vGetIP(char *paIP, uint8_t u8len) {
  esp_netif_t *tNetfit = NULL;
  tNetfit = esp_netif_get_default_netif();

  if (tNetfit == NULL) {
    return;
  }

  if (u8len < 16) {
    return;
  }

  esp_netif_ip_info_t ip_info;

  if (esp_netif_get_ip_info(tNetfit, &ip_info) != ESP_OK) {
    ESP_LOGE(TAG_STA, "Error al obtener la IP del gateway");
    return;
  }

  snprintf(paIP, 16, IPSTR, IP2STR(&ip_info.gw));
}