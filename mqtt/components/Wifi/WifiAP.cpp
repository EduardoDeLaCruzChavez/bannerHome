#include "WifiAP.hpp"
#include "WifiEventHandlers.hpp"

#define ESP_WIFI_AP_SSID "ESP_NOTIFICATION"
#define ESP_WIFI_AP_PASSD "PasswordEsp32."
#define ESP_WIFI_AP_MAX_STA 2
#define ESP_WIFI_AP_CHANNEL 0
#define ESP_WIFI_AP_AUTH_MODE WIFI_AUTH_WPA2_PSK

static const char *TAG_AP = "Wifi AP";

WifiAP::WifiAP() : WifiBase() {}

void WifiAP::vInitType() {
  ESP_LOGI(TAG_AP, "ESP_WIFI_MODE_AP");

  wifi_init_config_t tInitConf = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&tInitConf));
  esp_netif_create_default_wifi_ap();

  wifi_config_t tConfigAP;
  memset(&tConfigAP, 0, sizeof(tConfigAP));

  tConfigAP.ap.ssid_len = strlen(ESP_WIFI_AP_SSID);
  tConfigAP.ap.channel = ESP_WIFI_AP_CHANNEL;
  tConfigAP.ap.authmode = ESP_WIFI_AP_AUTH_MODE;
  tConfigAP.ap.max_connection = ESP_WIFI_AP_MAX_STA;
  tConfigAP.ap.pmf_cfg.required = false;

  snprintf((char *)tConfigAP.ap.ssid, sizeof(ESP_WIFI_AP_SSID),
           ESP_WIFI_AP_SSID);
  snprintf((char *)tConfigAP.ap.password, sizeof(ESP_WIFI_AP_PASSD),
           ESP_WIFI_AP_PASSD);

  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
  ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &tConfigAP));
  ESP_ERROR_CHECK(esp_event_handler_instance_register(
      WIFI_EVENT, ESP_EVENT_ANY_ID, &vEventHandlerAP, this, &tInstanceWifi));
  ESP_LOGD(TAG_AP, "SSID: %s, Password: %s", ESP_WIFI_AP_SSID,
           ESP_WIFI_AP_PASSD);
}

void WifiAP::vWaitBits() {
  EventBits_t bits = xEventGroupWaitBits(tWIFIEvent, WIFI_AP_START, pdFALSE,
                                         pdFALSE, portMAX_DELAY);

  if (bits & WIFI_AP_START) {
    ESP_LOGD(TAG_AP, "Connected to ap");
    this->bIsEnableValue = true;
  } else {
    ESP_LOGD(TAG_AP, "Unexpected event");
  }
}
