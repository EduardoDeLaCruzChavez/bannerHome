#ifndef __WIFI_AP_HPP__
#define __WIFI_AP_HPP__
#include "WifiBase.hpp"
#define WIFI_AP_START BIT0

class WifiAP : public WifiBase {
protected:
  void vWaitBits() override;

public:
  WifiAP();
  ~WifiAP() = default;
  void vInitType() override;
  void vGetIP(char *paIP, uint8_t u8len);
};

#endif