#ifndef __WIFI_STA_HPP__
#define __WIFI_STA_HPP__
#include "WifiBase.hpp"

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT BIT1

class WifiSta : public WifiBase {
private:
  int8_t s8RetryNum;

protected:
  void vWaitBits() override;

public:
  WifiSta();
  void vInitType() override;
  void vStop() override;
  void vTryReconnect();
  void vGetIP(char *paIP, uint8_t u8len);
};

#endif