//-- Function delay_ms in miliseconds. It is implemented using the timer0
//-- No interrupts are used
//-- The main program just blinks the led

#include <avr/io.h>

void delay_ms(int ms)
{
  while(ms>0) {
    loop_until_bit_is_set(TIFR0, OCF0A);
    TIFR0|= _BV(OCF0A);

    ms--;
  }
}


int main(void)
{

  //-- Configurar led (bit 5 del puerto B)
  DDRB= 0x20;

  //Clear Timer on Compare or CTC mode (WGM02:0 = 2)
  TCCR0A = _BV(WGM01);

  //-- Configurar timer0
  //-- Prescaler 1024. Reloj = 16Mhz (T=62.5ns)
  //-- Ticks con prescaler: 64us
  TCCR0B = _BV(CS02)|_BV(CS00);

  //-- Top value = 16 * 64us = 1024us = 1'024ms = 1ms (aprox)
  OCR0A = 16;

  for (;;) {

    delay_ms(500);

    //-- Toggle the led
    PORTB=PORTB^0x20;
  }

  return 0;
}

