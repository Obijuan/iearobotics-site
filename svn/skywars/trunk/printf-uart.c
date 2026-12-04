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

//-- Usar la UART como un stream de salida
FILE uart_str = FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);

int main(void)
{
  //-- Configurar led (bit 5 del puerto B)
  DDRB= 0x20;

  //-- configurar uart
  uart_init();

  //-- La uart es el strem de salida por defecto
  stdout = &uart_str;

  //-- Imprimir mensaje
  printf ("Hola skywars!!!\n");

  //-- Encender el led
  PORTB=0x20;

  for(;;) ;

  return 0;
}

