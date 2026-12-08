#ifndef __BANNER_APP_HPP__
#define __BANNER_APP_HPP__

#ifdef __cplusplus
extern "C" {
#endif
typedef struct TYPE_BANNER {
  bool bRunning;
} TYPE_BANNER;

void vBannerHome(TYPE_BANNER &tBanner);

#ifdef __cplusplus
}
#endif

#endif
