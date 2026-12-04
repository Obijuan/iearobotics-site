#include <avr/io.h>

#define F_OSC 16000000          /* oscillator-frequency in Hz */

int main(void)
{
  //-- Configurar led (bit 5 del puerto B)
  DDRB= 0x20;

  //-- Encender led
  PORTB = 0x20;

  while(1);

  return 0;
}

