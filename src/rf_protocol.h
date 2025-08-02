#ifndef RF_PROTOCOL_H
#define RF_PROTOCOL_H

#include "hardware_config.h"
#include <stdint.h>

#define RF_SYNC_PULSE_US 9440
#define RF_LOW_PULSE_US 320
#define RF_HIGH_PULSE_US 900
#define RF_DATA_BITS 24
#define RF_REPEAT_COUNT 8

void rf_init (uint32_t device_id);
void rf_transmit_packet (uint8_t data);

extern uint32_t rf_device_id;

#endif
