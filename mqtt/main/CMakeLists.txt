idf_component_register(
    SRCS "app_main.cpp" "InitDevice.c"
    PRIV_REQUIRES esp-tls esp_wifi esp_event nvs_flash
    INCLUDE_DIRS "include" "."
    REQUIRES mqttClient Wifi Banner
    EMBED_TXTFILES "mosquitto.org.crt"
)
