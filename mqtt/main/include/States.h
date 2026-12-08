#ifndef __STATES_H__
#define __STATES_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum TYPE_STATE {
  BH_INIT_DEVICE_STATE,
  BH_CONFIG_DEVICE_STATE,
  BH_START_STATE,
  BH_MAX_STATE
} TYPE_STATE;

#ifdef __cplusplus
}
#endif

#endif