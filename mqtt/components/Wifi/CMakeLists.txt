idf_component_register(SRCS "WifiEventHandlers.cpp" "WifiAP.cpp" "WifiSta.cpp" "WifiBase.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES esp_wifi esp_netif esp_event nvs_flash lwip freertos log)
