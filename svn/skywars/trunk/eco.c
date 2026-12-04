//-- UART Test!
#define F_CPU 16000000UL // Clock Speed
#define UART_BAUD 9600

#include <avr/io.h>
#include <stdint.h>
#include <stdio.h>



void uart_init()
{
  //-- Config the UART (9600 bauds)
  UBRR0L = (F_CPU / (16UL * UART_BAUD)) - 1;
  UCSR0B = _BV(TXEN0) | _BV(RXEN0); /* tx/rx enable */
}

int uart_putchar(char c, FILE *stream)
{

  loop_until_bit_is_set(UCSR0A, UDRE0);
  UDR0 = c;

  return 0;
}


int uart_getchar(FILE *stream)
{
  uint8_t c;

  loop_until_bit_is_set(UCSR0A, RXC0);
  if (UCSR0A & _BV(FE0))
    return _FDEV_EOF;

  if (UCSR0A & _BV(DOR0))
    return _FDEV_ERR;

   c = UDR0;

  return c;
}


//-- Usar la UART como un stream de salida
FILE uart_str = FDEV_SETUP_STREAM(uart_putchar, uart_getchar, _FDEV_SETUP_RW);

int main(void)
{
  char c;

  //-- Configurar led (bit 5 del puerto B)
  DDRB= 0x20;

  //-- configurar uart
  uart_init();

  //-- La uart es el strem de salida por defecto
  stdout = stdin = &uart_str;

  printf ("Echo:\n");

  for (;;) {

    c=getchar();
    putchar(c);

    //-- Toggle the led
    PORTB=PORTB^0x20;
  }

  return 0;
}

