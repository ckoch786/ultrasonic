#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <avr/pgmspace.h>
#include <avr/interrupt.h>

#include "uart.h"
#include "adc.h"
#include "i2c.h"
#include "OLED_SSD1306.h"

// Port B
#define hcsr04_port PORTB
#define hcsr04_trig_pin 1
#define hcsr04_echo_pin 2

void hcsr04_init(void);
uint32_t hcsr04_read(void);


int main(void) 
{
  uart_init(9600);
  i2c_init();
  // Initialize OLED
  ssd1306_init();
  ssd1306_clear();

  // Display title
  ssd1306_puts("ULTRASONIC SENSOR", 0, 0, 1);


  while(1)
  { 

     uint32_t r = hcsr04_read();
     ssd1306_puts("RESULT", 0, 1, 1);
     ssd1306_putchar(r, 1);
     ssd1306_clear();
     
     //_delay_ms(1000);
  }

  return 0;
}

void hcsr04_init(void)
{
  // echo is input
  DDRB |= (1 << hcsr04_trig_pin); 
  hcsr04_port |= ((1 << hcsr04_trig_pin) | hcsr04_echo_pin);

}

uint32_t hcsr04_read(void)
{
   hcsr04_port &= ~(1 << hcsr04_trig_pin);
    _delay_ms(2);
    hcsr04_port |= (1 << hcsr04_trig_pin);
    _delay_ms(10);
    hcsr04_port &= ~(1 << hcsr04_trig_pin);

    uint32_t timer;
    while(PORTB & (1 << hcsr04_echo_pin))
    {
      ++timer;
      ssd1306_puts("TIMER: ", 3, 1, 3);
      ssd1306_putchar(timer, 5);
    }
    ssd1306_puts("HERE", 5, 5, 5);
    ssd1306_putchar(timer, 10);


    _delay_ms(100);
    return timer;
}
