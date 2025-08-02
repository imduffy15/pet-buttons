#include "rf_protocol.h"
#include "hardware_config.h"
#include <avr/io.h>
#include <util/delay.h>

uint32_t rf_device_id = 0;

static inline void set_rf_pin_high (void);
static inline void set_rf_pin_low (void);
static void rf_send_bit (uint8_t bit);
static void send_high_bit (void);
static void send_low_bit (void);
static void rf_send_sync_pulse (void);
static void rf_send_packet_raw (uint32_t packet_data);
static uint32_t create_packet (uint8_t data);
static void add_inter_packet_delay (void);

void
rf_init (uint32_t device_id)
{
  rf_device_id = device_id & DEVICE_ID_MASK;
}

static inline void
set_rf_pin_high (void)
{
  PORTB |= (1 << RF_DATA_PIN);
}

static inline void
set_rf_pin_low (void)
{
  PORTB &= ~(1 << RF_DATA_PIN);
}

static void
rf_send_bit (uint8_t bit)
{
  if (bit)
    {
      send_high_bit ();
    }
  else
    {
      send_low_bit ();
    }
}

static void
send_high_bit (void)
{
  set_rf_pin_high ();
  _delay_us (RF_HIGH_PULSE_US);
  set_rf_pin_low ();
  _delay_us (RF_LOW_PULSE_US);
}

static void
send_low_bit (void)
{
  set_rf_pin_high ();
  _delay_us (RF_LOW_PULSE_US);
  set_rf_pin_low ();
  _delay_us (RF_HIGH_PULSE_US);
}

static void
rf_send_sync_pulse (void)
{
  set_rf_pin_high ();
  _delay_us (RF_LOW_PULSE_US);
  set_rf_pin_low ();
  _delay_us (RF_SYNC_PULSE_US);
}

static void
rf_send_packet_raw (uint32_t packet_data)
{
  for (int8_t bit_index = RF_DATA_BITS - 1; bit_index >= 0; bit_index--)
    {
      uint8_t bit_value = (packet_data >> bit_index) & 1;
      rf_send_bit (bit_value);
    }
}

void
rf_transmit_packet (uint8_t data)
{
  uint32_t packet = create_packet (data);

  for (uint8_t repeat_index = 0; repeat_index < RF_REPEAT_COUNT;
       repeat_index++)
    {
      rf_send_sync_pulse ();
      rf_send_packet_raw (packet);

      if (repeat_index < RF_REPEAT_COUNT - 1)
        {
          add_inter_packet_delay ();
        }
    }

  set_rf_pin_low ();
}

static uint32_t
create_packet (uint8_t data)
{
  data &= RF_DATA_MASK;
  return ((rf_device_id & DEVICE_ID_MASK) << RF_DATA_MAX_BITS) | data;
}

static void
add_inter_packet_delay (void)
{
  set_rf_pin_low ();
  _delay_ms (INTER_PACKET_DELAY_MS);
}
