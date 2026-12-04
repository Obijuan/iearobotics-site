//-- Example of timer0 interrupts (Compare A) for toggling the led
//-- every 16.3ms aprox. The led blinks very fast, but it can be seen

#include <avr/io.h>
#include <avr/interrupt.h>

ISR(TIMER0_COMPA_vect)
{
    //-- The interrupt flag is automatically cleared
    PORTB=PORTB^0x20;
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

  //-- Top value = 255 * 64us = 16320us = 16.3ms (aprox)
  OCR0A = 255;

  //-- Enable Compare A (timer0) interupt
  TIMSK0= _BV(OCIE0A);

  //-- Enable interrupts
  sei();

  for (;;);

  return 0;
}

