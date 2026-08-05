#ifndef __WIFI_STA_HPP__
#define __WIFI_STA_HPPP__
#include "Wifi/include/WifiBase.hpp"

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT BIT1

class WifiSta : public WifiBase {
private:
  int8_t s8RetryNum;

protected:
  void vWaitBits() override;
  void vInitType() override;

public:
  WifiSta();
  void vStop() override;
  void vTryReconnect();
  void vGetIP(char *paIP, uint8_t u8len);
};

#endif