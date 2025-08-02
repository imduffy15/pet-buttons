#ifndef HARDWARE_CONFIG_H
#define HARDWARE_CONFIG_H
#include <avr/io.h>

#ifndef RF_DATA_PIN
#define RF_DATA_PIN PB1
#endif

#ifndef BUTTON_PIN
#define BUTTON_PIN PB2
#endif

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define DEVICE_ID_MASK 0xFFFFF
#define RF_DATA_MAX_BITS 4
#define RF_DATA_MASK 0x0F
#define BUTTON_COMMAND_DATA 0x1
#define INTER_PACKET_DELAY_MS 2

#ifndef DEVICE_ID
#define DEVICE_ID 0xA2B3C
#endif

#endif
