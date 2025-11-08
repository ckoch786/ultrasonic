#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <avr/pgmspace.h>
#include <avr/interrupt.h>
#include <stdio.h>

#include "uart.h"
#include "adc.h"
#include "i2c.h"
#include "OLED_SSD1306.h"
#include "hcsr04.h"

int main(void) {
  char buffer[16];

  uart_init(9600);
  i2c_init();

  // Initialize OLED
  ssd1306_init();
  ssd1306_clear();

  // Initialize HC-SR04
  hcsr04_init();

  // Display title
  ssd1306_puts("ULTRASONIC SENSOR", 0, 0, 1);

  while (1) {
    uint32_t distance_cm = hcsr04_read();

    if (distance_cm <= 25) {
      ssd1306_clear();
      ssd1306_puts("ON", 20, 6, 4);
    } else {
      ssd1306_puts("OFF", 20, 6, 4);
    }

    ssd1306_puts("Distance:", 0, 2, 1);
    sprintf(buffer, "%lu cm", distance_cm);
    ssd1306_puts(buffer, 0, 3, 1);

    _delay_ms(500);
  }

  return 0;
}