//-- Ejemplo de control de 8 servos a traves del puerto B
//-- NO se usan interrupciones, se hace por espera activa
//-- Todos los servos se llevan a las mismas posiciones (es una prueba)
//-- cambian entre dos posiciones alternativamente


#include <avr/io.h>
#include <avr/interrupt.h>

#define DELAY_0_3ms 19
#define DELAY_0_2ms 12
#define DELAY_1ms   62
#define DELAY_2ms   125
#define DELAY_2_5ms 156

ISR(TIMER0_COMPA_vect)
{
    //-- The interrupt flag is automatically cleared
    PORTB=PORTB^0x20;
}

void pwm_one_cycle(unsigned char pos)
{
    unsigned char i;

    for (i=0; i<8; i++) {

        //-- State 1: Delay of 0.3ms
        PORTB=(1<<i);
        OCR0A=DELAY_0_3ms;
        loop_until_bit_is_set(TIFR0, OCF0A);
        TIFR0|= _BV(OCF0A);

        //-- State 2: Position
        OCR0A=pos;
        loop_until_bit_is_set(TIFR0, OCF0A);
        TIFR0|= _BV(OCF0A);

        //-- State 3: 0
        PORTB=0;
        OCR0A=DELAY_2ms - pos;
        loop_until_bit_is_set(TIFR0, OCF0A);
        TIFR0|= _BV(OCF0A);

        //-- State 4: Delay of 0.2m
        OCR0A=DELAY_0_2ms;
        loop_until_bit_is_set(TIFR0, OCF0A);
        TIFR0|= _BV(OCF0A);
    }

}

//-- Conversion de grados a ticks del temporizador
//-- rango de entrada: [-90,90] grados
//-- range de salida: [125,0] ticks
char deg2time(char deg)
{
    return 25*(90-deg)/36;
}

int main(void)
{

  //-- Configurar led (bit 5 del puerto B)
  DDRB= 0x20;

  //Clear Timer on Compare or CTC mode (WGM02:0 = 2)
  TCCR0A = _BV(WGM01);

  //-- Configurar timer0
  //-- Prescaler 256.  CS02:0=4. Reloj = 16Mhz (T=62.5ns)
  //-- Ticks con prescaler: 16us
  TCCR0B = _BV(CS02);

  //-- Dehay of 0.3ms --> OCR0A = 19 (18.750)
  //-- Delay of 0.2ms --> OCR0A = 12 (12.5)
  //-- delay of 1ms --> OCR0A = 62 (62.5)
  //-- delay of 2ms --> OCR0A = 125
  //-- Position range: 0 - 125 timer units --> [-90, 90] degrees

  //-- Enable Compare A (timer0) interupt
  //TIMSK0= _BV(OCIE0A);

  //-- Enable interrupts
  //sei();

  unsigned char i;
  char pos1;
  char pos2;

  pos1 = deg2time(0);
  pos2 = deg2time(45);

  for (;;) {
      for (i=0; i<50; i++)
        pwm_one_cycle(pos1);

      for (i=0; i<50; i++)
        pwm_one_cycle(pos2);

  }

  return 0;
}

