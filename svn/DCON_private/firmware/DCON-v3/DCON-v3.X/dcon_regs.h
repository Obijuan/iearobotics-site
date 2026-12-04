//***********************************************************************
//*  REGISTROS DE LA DCON
//***********************************************************************
//-- Todos los registros internos de la DCON son de 16 bits
//-- Se guardan en la memoria eeprom (no todos), que es de 8 bits, por tanto
//-- cada registro tiene asignadas 2 direcciones de la eeprom
//--
//--  A cada registro DCON se le asigna una direccion para poder
//-- acceder a ellos desde el PC. La conversion entre la direccion de
//-- los registros DCON y la de la eeprom es la siguiente:
//-- 
//--  Dir_eeprom0 = DCON_ADDR*2
//--  Dir_eeprom1 = DCON_ADDR*2 + 1
//--
//--  El convenio de almacenamiento es:  En la direccion menor (Dir_eeprom0)
//--  se almacena el byte de MAYOR PESO
//--  En la direccion mayor (Dir_eeprom 1) el de menor peso
//-------------------------------------------------------------------------
//-- REGISTROS Y SUS DIRECCIONES
//--
//--  00  DIRC  Direccion de la DCON
//--  01  DINS  Entradas digitales:    X_X_X_DI1_DI0
//--  02  AIN0  Entrada analogica 0
//--  03  AIN1  Entrada Analógica1
//--  04  DOUS	Salidas Digitales:   XXXX__XXXX__XXXX__R1R0T1T0
//--  05  AOUT	Salida Analógica
//--  06  PWM0	PWM de salida transistor 0
//--  07  PWM1	PWM de salida transistor 1
//--  08  COND	Configuración digital 0: XXXX_XXXX__XXXX__XXDO1DO0
//--                   0: Configuracion normal, 1: PWM
//--  09  CONA	Configuración analógicas: M_AOUT_AIN1_AIN0
//--             Limitacion potencia M:  0:100%, 1:10%, 2:20%,...9:90%
//--             Conf. 0: 0-20mA, 1: 4-20mA, 2: 0-5V, 3: Termopar
//--  0A  CPID	Configuración PID
//--             0: No lazo
//--             1: PID (AIN0, AOUT)
//--             2: PID (AIN1, AOUT)
//--             3: PID (AIN0, PWM0)
//--             4: PID (AIN1, PWM0)
//--             5: PID (AIN0, PWM1)
//--             6: PID (AIN1, PWM1)
//--  0B  PPID	Variable Proporcional P
//--  0C  IPID	Variable Integral I
//--  0D  DPID	Variable Derivativa D
//--  0E  SPLC	Set Point lazo de Control
//--  0F  UAA0	Umbral alarma analog0
//--  10  UAA1	Umbral alarma analog1
//--  11  CIAL	Configiguracion alarmas AI1_AI0_DI1_DI0
//--              0: No control alarmas
//--              1: Umbral/Logica +
//--              2: Umbral/Logica -
//--  12  COAL	Configuracion actuacion alarmas  AAI1_AAI0_ADI1_ADI0
//--              0: Desactiva todos OUTs
//--              1: Activa T0, Desactiva el resto
//--              2: Activa T1, Desactiva el resto
//--              3: Activa R0, Desactiva el resto
//--              4: Activa R1, Desactiva el resto
//--  13 VIDA 	Periodo de muestreo
//--  14 ALMO	Alarma|Modo X_X_A_M
//--              0: No alarma,
//--              1: 2: 3: 4: Alarma I0, I1, A0, A1
//--              Modo: 0: STOP, 1: Modo RUN
//--------------------------------------------------------------------------

#ifndef DCON_REGS_H
#define	DCON_REGS_H

#ifdef	__cplusplus
extern "C" {
#endif

//-- Direcciones de los registros DCON
#define DIRC_ADDR 0x00
#define DINS_ADDR 0x01
#define AIN0_ADDR 0x02
#define AIN1_ADDR 0x03
#define DOUS_ADDR 0x04
#define AOUT_ADDR 0x05
#define PWM0_ADDR 0x06
#define PWM1_ADDR 0x07
#define COND_ADDR 0x08
#define CONA_ADDR 0x09
#define CPID_ADDR 0x0A
#define PPID_ADDR 0x0B
#define IPID_ADDR 0x0C
#define DPID_ADDR 0x0D
#define SPLC_ADDR 0x0E
#define UAA0_ADDR 0x0F
#define UAA1_ADDR 0x10
#define CIAL_ADDR 0x11
#define COAL_ADDR 0x12
#define VIDA_ADDR 0x13
#define ALMO_ADDR 0x14
#define VERF_ADDR 0x1A
#define MAX_DIR  VERF_ADDR + 1

//-- Valores por defecto de los registros. Se almacenan en la eeprom
//-- la primera vez que se arranca la Dcon
#define DIRC_INI 1
#define COND_INI 0
#define CONA_INI 0x0131
#define CPID_INI 2
#define PPID_INI 250
#define IPID_INI 10
#define DPID_INI 0
#define UAA0_INI 0x400
#define UAA1_INI 0x400
#define CIAL_INI 0x0
#define COAL_INI 0x0
#define VIDA_INI 0x40
#define ALMO_INI 0x01

//----------------------------------------------------------------
//--        Definiciones para trabajar con los registros
//------------------------------------------------------------------

//----------------- REGISTRO COND ------------------------
//-- Bits de COND
#define COND_DO0 0  //-- Conf. salida digital 0
#define COND_DO1 1  //-- Conf. salida digital 1

//-- Valores para los bits
#define COND_PWM  1  //-- Salida es PWM
#define COND_NORM 0  //-- Salida es digital normal

//----------------- REGISTRO CONA -------------------------
//-- Bits de CONA
#define CONA_AIN0 0   //-- Configuracion entrada analog. 0
#define CONA_AIN1 1   //-- Configuracion entrada analog. 1
#define CONA_AO   2   //-- Configuracion salida analog.

//-- Valores para los bits
#define CONF_0_20mA    0
#define CONF_4_20mA    1
#define CONF_0_5V      2
#define CONF_TERMOPAR  3

#define CONA_POWER  3  //-- Limitacion de potencia de salida
    #define NO_LIMIT 0  //-- No hay limitacion

//------------------- DOUS -----------------------------------
//-- Bits del registro DOUS
#define DOUS_T0 0
#define DOUS_T1 1
#define DOUS_R0 2
#define DOUS_R1 3

//-------------------- DINS ----------------------------------
//-- Campos del registro DINS
#define DINS_DI0 0
#define DINS_DI1 1

//-------------------- ALMO ----------------------------------
//-- Campos del registro ALMO
#define ALMO_MODO 0     //-- Campo: Modo de funcionamiento
  #define ALMO_RUN   1  //-- valores
  #define ALMO_STOP  0
#define ALMO_ALARM 1     //-- Campo: Alarma disparada
  #define NO_ALARM    0  //-- Valores
  #define ALARM_DI0   1
  #define ALARM_DI1   2
  #define ALARM_AIN0  3
  #define ALARM_AIN1  4

//---------------------- CIAL -------------------------------------
//-- Campos del registro CIAL
#define CIAL_DI0  0
#define CIAL_DI1  1
#define CIAL_AIN0 2
#define CIAL_AIN1 3
  #define CIAL_OFF 0  //-- Valores de los camos
  #define CIAL_POS 1  //-- Logica positiva, sobrepaso de umbral ascendete
  #define CIAL_NEG 2  //-- Logica negativa  sobrepaso de umbral descendente

//---------------------- COAL -----------------------------------------
//-- Campos del registro COAL
#define COAL_DI0  0
#define COAL_DI1  1
#define COAL_AIN0 2
#define COAL_AIN1 3

//-- Valores
#define COAL_ALL_OFF 0
#define COAL_DO0_ON  1
#define COAL_DO1_ON  2
#define COAL_R0_ON   3
#define COAL_R1_ON   4

//-- Prototipos de las funciones
inline unsigned int dreg_eeprom_read(unsigned char addr);
inline void dreg_eeprom_write(unsigned char addr, unsigned int val);


#ifdef	__cplusplus
}
#endif

#endif	/* DCON_REGS_H */

