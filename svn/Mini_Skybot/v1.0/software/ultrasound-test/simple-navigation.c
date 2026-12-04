/*******************************************************/
/* Sensor Ultrasonidos                      Junio-2009 */
/* Programa medidor de distancias                      */
/*-----------------------------------------------------*/

//-- Especificar el pic a emplear
#include <pic16f876a.h>


//-- Definiciones relacionadas con la SkyPic
#define LED   0x02     // Pin del led de la Skypic

#define SRF02 0xE0           // Dirección del sensor

//------------- RELACIONADAS CON LOS SERVOS -----------------
#define DELAY_0_3ms 0xEA	  // Tiempo 0'3ms, con prescaler a =64
#define DELAY_1_0ms 0xB0	  // Posicion central: 1ms, pres a = 64
#define DELAY_2_2ms 0x52    // Tiempo 2,2ms, con prescaler a =64

#define CENTRO	    DELAY_1_0ms

#define S2 1
#define S4 3

//-- Location of the test button
#define TEST_BUTTON RA0

//-- Constant for determining the test button state
#define PRESSED  0
#define RELEASED 1

// --Posicion de los servos
unsigned char pos_servos[8];  // Posicion servo
unsigned char indice       ;  // indice de servo
unsigned char servo_actual;	  // Servo actual

unsigned char salidas;	        // Máscara que indica qué salidas están activas
unsigned char estado;

/***************************************
   Configuracion del Timer 0
****************************************/

void timer0_configure() {
	// TOCS=Modo timer bit5=0
	// PS2:PS9 prescaler a 32
	// PSA=0 para asignar el prescaler al timer0
	OPTION_REG=0x05;

	// Borra flag de interrupcion TIMER0 TOIF
	INTCON=INTCON&0xFB;   // TOIF=0  borra flag interrupcion del timer
	INTCON=INTCON|0x20;   // TOIE=1  activa interrupciones del timer
	INTCON=INTCON|0x80;   // GIE=1   activa interrupciones globales
	TMR0=0;               // Inicializa el registro del timer
}

/******************************************
	Rutina de atención a la interrupción
*******************************************/

void intr(void) interrupt 0 {

	// Borra flag de interrupcion TIMER0 TOIF
	INTCON=INTCON&0xFB;   // TOIF=0  borra flag interrupcion del timer
	//TMR0=DELAY_2_2ms;
	//PORTB=PORTB^0xFF;


	if (estado==0) {
		PORTB=salidas & servo_actual;  // servo activo con mascara de las salidas
		//-- Lanzar temporizador para calcular anchura fija de 0.3ms
		TMR0=DELAY_0_3ms;
		estado=1;
	}
	else if (estado==1) {
		//-- Anchura para situar el servo
		TMR0=pos_servos[indice];
		estado=2;
	}
	else if (estado==2) {
		PORTB=0;
		TMR0=DELAY_2_2ms-pos_servos[indice];
		estado=0;

		//-- Pasar al siguiente servo
		servo_actual=servo_actual<<1;
		indice++;
		if (servo_actual==0x00) {
			servo_actual=1;
			indice=0;
		}

	}
	else {
		// si llega aquí es por error -> vuelvo a estado inicial
		estado=0;
	}

}

/**********************************************/
/* Libreria Serie                             */
/**********************************************/


// Configurar el puerto serie a N81 y 9600 Baudios  */
void sci_conf(void)
{
  SPBRG = 0x81;  //-- 9600 baudios (con cristal de 20MHz)
  TXSTA = 0x24;  //-- Configurar transmisor
  RCSTA = 0x90;  //-- Configurar receptor
}


// Recibir un caracter por el SCI
// DEVUELVE: Caracter recibido
unsigned char sci_read(void)
{
  //-- Eserar hasta que llegue el dato
  while (!RCIF);
  return RCREG;
}


// Transmitir un caracter por el SCI
// ENTRADAS: Caracter a enviar

void sci_write(unsigned char car)
{
  //-- Esperar a que Flag de lista para transmitir se active
  while (!TXIF);

  //-- Hacer la transmision
  TXREG=car;
}


/*
******************************
*     FUNCIONES AUXILIARES   *
******************************
*/


/************************************************/
/* Hacer una pausa en unidades de 10ms          */
/* OJO: No es buena practica porque depende de  */
/* factores externos como optimización del      */
/* compilador o la propia frecuencia del micro  */
/*                                              */
/* Lo bueno es que una vez calibrada tenemos una*/
/* medida que no consume un TIMER               */
/************************************************/
void delay(int pausa)
{
 unsigned int tmp;

  //-- Esperar hasta que trancurran pausa ticks de reloj
  while(pausa>0) {
    tmp=0xFFF;
  while (tmp>0) tmp--;
  pausa--;

  }
}


/*
****************************************
*    FUNCIONES DE BAJO NIVEL DEL I2C   *
****************************************
*/

// Envia Ack
// SDA = 0
void i2c_SendAck() {
  ACKDT = 0;  // Establece un ACK
  ACKEN = 1;  // Lo envia
}


// Envia Nack para finalizar la recepecion
// SDA = 1
void i2c_SendNack() {
  ACKDT = 1;  // Establece un NACK
  ACKEN = 1;  // Lo envia
}


// verifica ACK
// Mira si en el 9 pulso de reloj (SCL en estado a 1) la señal SDA está a 0
unsigned char i2c_CheckACK() {
  if ( ACKSTAT == 0 ) {
    return 0;   // correcto (lo he recibido )
  } else {
    return 1;	// incorrecto (no lo he recibido)
  }
}


// Envia la condicion de STOP
// Libera el BUS I2C, SDA y SCL a nivel alto
// SDA=1 cuando SCL=1.
void i2c_SendStop() {
  PEN = 1;    // send stop bit
}


// Envia la condicion de START
// Inicializa el Bus I2C, SCL y SDA a nivel bajo
// Estando SCL=1 pone SDA=0, luego pone SCL=0
void i2c_SendStart() {
  SEN = 1;      // send start bit
}

// Espera a que el I2C reciba algun evento
void i2c_WaitMSSP() {
  while (SSPIF == 0);  // Espera evento
  SSPIF=0;             // Limpia FLAG
}

// Repeated start from master
// Queremos transmitir más datos pero sin dejar el BUS, es decir
// sin mandar previamente un STOP. O por ejemplo si queremos mandar un STOP y seguidamente un
// START para que ningún otro dispositivo ocupe la línea usaremos esto.
void i2c_SendRStart() {
  RSEN=1;
}


// Leer Byte por el I2C
// Devuelve byte leido
unsigned char i2c_ReadByte() {
  RCEN=1;        // Activar el RCEN

  i2c_WaitMSSP();
  return SSPBUF;
}




// Envia un Dato por el Bus I2C
// Entrada el dato a enviar
void i2c_SendByte(unsigned char dato) {
  SSPBUF=dato;
}



// Fallo en el I2C
void i2c_fail() {
  i2c_SendStop();
  i2c_WaitMSSP();
  sci_write('f');   // @@@ Para depurar
}



/*
**************************************
*   FUNCIONES DE ALTO NIVEL del I2C  *
**************************************
*/

/* Configurar I2C
  Configuramos el I2C como Master
  y a una velocidad de 1Mhz
*/

void i2c_configure() {
  // configuramos SCL y SDA como pines de entrada
  TRISC=TRISC | 0x18;  // 1 entrada / 0 salida

  SSPSTAT=0x0;
  SSPSTAT=SSPSTAT | 0x80;  // SMP=1 Slew rate disable for 100Kh  @@@
                           // CKE=0 (modo maestro I2C) y UA=0 (7 bits)

  SSPCON=0x08;         // I2C master mode (uso la formula del reloj con SSPAD)
  SSPCON=SSPCON | 0x20;  // enable I2C  SSPEN=1

  SSPCON2=0x00;   // no se usa por ahora
  // velocidad = FOSC / ( 4 * (sspad + 1) )
  // Fosc=20Mhz

  SSPADD=49;  // 49->100Khz  @@@
  //SSPADD=24; // 24 -> 400khz   @@@

  // Limpia Flags de eventos
  SSPIF=0;  //Limpia flag de eventos SSP
}


// manda un byte al dispositivo i2c
unsigned char i2c_write_byte(unsigned char address, unsigned char reg, unsigned char dato)
{

  // 1º Envia Bit de Start
  i2c_SendStart();
  i2c_WaitMSSP();

  // 2º Envio la direccion del modulo
  i2c_SendByte(address);
  i2c_WaitMSSP();
  if (i2c_CheckACK()!=0) {
    i2c_fail();
    return 0;  // Ha habido un error, salgo de la rutina
  }

  // 3º mando el registro sobre el que voy a actuar
  i2c_SendByte(reg);
  i2c_WaitMSSP();
  if (i2c_CheckACK()!=0) {
    i2c_fail();
    return 0;   // Ha habido un error, salgo de la rutina
  }

  // 4º mando el dato
  i2c_SendByte(dato);
  i2c_WaitMSSP();
  if (i2c_CheckACK()!=0) {
    i2c_fail();
    return 0;    // Ha habido un error, salgo de la rutina
  }

  // 6º termino el envio
  i2c_SendStop();
  i2c_WaitMSSP();

  return 1;  // Byte mandado correctamente
}




// Lee 1 byte1  del dispositivo i2c
// El dato leido lo devuelve por el parametro dato
unsigned char i2c_read_byte(unsigned char address, unsigned char reg, unsigned char *dato)
{

  // 1º Envia Bit de Start
  i2c_SendStart();
  i2c_WaitMSSP();

  // 2º Envio la direccion del modulo
  i2c_SendByte(address);
  i2c_WaitMSSP();
  if (i2c_CheckACK()!=0) {
    i2c_fail();
    return 0;   // Ha habido un error, salgo de la rutina
  }

  // 3º mando el registro sobre el que voy a actuar
  i2c_SendByte(reg);
  i2c_WaitMSSP();
  if (i2c_CheckACK()!=0) {
    i2c_fail();
    return 0;   // Ha habido un error, salgo de la rutina
  }

  // 4º Repeated start
  i2c_SendRStart();
  i2c_WaitMSSP();

  // 4º mando direccion indicando lectura
  i2c_SendByte(address+1);
  i2c_WaitMSSP();
  if (i2c_CheckACK()!=0) {
    i2c_fail();
    return 0;   // Ha habido un error, salgo de la rutina
  }

  // 5º leo el byte
  *dato=i2c_ReadByte();

  // 6º Mando NACK
  i2c_SendNack();
  i2c_WaitMSSP();

  // Mando el Stop
  i2c_SendStop();
  i2c_WaitMSSP();

  return 1;   // Lectura correcta
}



/*
*******************************************
*  FUNCIONES DEL SENSOR DE ULTRASONIDOS   *
*******************************************
*/


// Ajusta el sensor
void srf02_adjust() {
  i2c_write_byte(SRF02, 0, 0x60);
}



// Leer la version del Firmware
// En este sensor devuelve 0x05
unsigned char srf02_read_version() {
  unsigned char dato;

  i2c_read_byte(SRF02,0x00,&dato);

  return dato;

}


// En el registro 1 se debe leer 0x18
unsigned char srf02_check() {
  unsigned char dato;

  i2c_read_byte(SRF02,0x01,&dato);
  return dato;
}


// Iniciamos una medida en centimetros
void srf02_start() {
  i2c_write_byte(SRF02, 0, 0x51);
}

// Obtenemos el byte bajo de la lectura
unsigned char srf02_read_low() {
  unsigned char dato;

  i2c_read_byte(SRF02,0x03,&dato);

  return dato;
}

// Obtenemos el byte alto de la lectura
unsigned char srf02_read_high() {
  unsigned char dato;

  i2c_read_byte(SRF02,0x02,&dato);

  return dato;
}


void behaviour1(unsigned char dato)
{
   if (dato>25) {
      //-- Adelante
      pos_servos[S2]=162;
      pos_servos[S4]=210;
    }
    else if (dato<20) {
      //-- Atras
      pos_servos[S2]=210;
      pos_servos[S4]=162;

    }
    else {
      //-- Stop
      pos_servos[S2]=186;
      pos_servos[S4]=186;
    }


}

void behaviour2(unsigned char dato)
{
  if (dato<25) {
    //-- Turn rigth
    pos_servos[S2]=162;
    pos_servos[S4]=162;
    delay(70);
  }
  else {
    //-- Go forward
    pos_servos[S2]=162;
    pos_servos[S4]=210;
  }
}

void behaviour0(unsigned char dato)
{
  //-- Stop the robot
  pos_servos[S2]=186;
  pos_servos[S4]=186;
}

//----------------------------
//- Comienzo del programa
//----------------------------

void main(void)
{
  unsigned char dato;
  unsigned char robot_state;

  //-- configura como salida el Puerto B
  TRISB=0x00;
  PORTB=0x02;  // enciende el LED

  //-- Configurar el puerto serie
  sci_conf();

  //-- Configurar el I2C
  i2c_configure();

  salidas=0xFF;
  indice=0;
  estado=0;
  servo_actual=1;	// Servo actual

  //-- Configurar el Timer0 para controlar los servos
  //-- y activar su interrupcion
  timer0_configure();

  //-- Hago una pausa antes de empezar
  delay(10);

  // auto ajuste del sensor
  srf02_adjust();

  //-- Button configuration
  //-- The RA0 bit is configured as a digital input
  ADCON1=0x06;
  TRISA0 = 1;

  robot_state=0;


  while (1) {

    // Leemos distancia
    srf02_start();
    delay(10);
    dato=srf02_read_low();

    // la enviamos por el puerto serie
    //sci_write(dato);

    //-- Cambiar el led de estado
    //PORTB^=0x02;

    //-- Check if the test button has been pressed
    if (TEST_BUTTON==PRESSED) {

      //-- Change to the following oscillation mode
      robot_state = (robot_state+1) % 3;

      //-- Stop the robot
      pos_servos[S2]=186;
      pos_servos[S4]=186;

      //-- Wait until the test button is released
      while(TEST_BUTTON==PRESSED);
    }

    switch(robot_state) {
        case 0:
          behaviour0(dato);
          break;
        case 1:
          behaviour1(dato);
          break;
        case 2:
          behaviour2(dato);
          break;
    }


    //-- Habria que meter un WDT
    //delay(50);  // mientras tantos usamos una pausa

    }

}



	//--inicializacion de variables
	//for (i=0; i<8; i++) {
	//	pos_servos[i]=CENTRO;  // Motores en el centro como inicio
	//}



