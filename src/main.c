#include "hardware_config.h"
#include "rf_protocol.h"
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/power.h>
#include <avr/sleep.h>
#include <stdbool.h>

volatile bool button_pressed = false;

static void initialize_hardware (void);
static void configure_gpio_pins (void);
static void configure_button_interrupt (void);
static void disable_unused_peripherals (void);
static void enter_power_down_sleep (void);
static void handle_button_press (void);

static void
initialize_hardware (void)
{
  configure_gpio_pins ();
  configure_button_interrupt ();
  disable_unused_peripherals ();
  sei ();
}

static void
configure_gpio_pins (void)
{
  DDRB |= (1 << RF_DATA_PIN);
  DDRB &= ~(1 << BUTTON_PIN);
  PORTB |= (1 << BUTTON_PIN);
  PORTB &= ~(1 << RF_DATA_PIN);
}

static void
configure_button_interrupt (void)
{
  PCMSK |= (1 << BUTTON_PIN);
  GIMSK |= (1 << PCIE);
}

static void
disable_unused_peripherals (void)
{
  power_adc_disable ();
  power_timer1_disable ();
  power_usi_disable ();
}

ISR (PCINT0_vect)
{
  if (!(PINB & (1 << BUTTON_PIN)))
    {
      button_pressed = true;
    }
}

static void
enter_power_down_sleep (void)
{
  set_sleep_mode (SLEEP_MODE_PWR_DOWN);
  sleep_enable ();
  sleep_cpu ();
  sleep_disable ();
}

int
main (void)
{
  initialize_hardware ();
  rf_init (DEVICE_ID);

  while (1)
    {
      handle_button_press ();
      enter_power_down_sleep ();
    }

  return 0;
}

static void
handle_button_press (void)
{
  if (button_pressed)
    {
      button_pressed = false;
      rf_transmit_packet (BUTTON_COMMAND_DATA);
    }
}
