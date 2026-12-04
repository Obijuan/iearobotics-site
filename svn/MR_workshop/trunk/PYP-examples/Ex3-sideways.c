/**************************************************************************/
/** Minicube-II example 3                                                 */
/**-----------------------------------------------------------------------*/
/** Locomotion of the Minicube-II minimal configuration                   */
/** Locomotion gait: Moving sideways                                      */
/**                                                                       */
/** Virtual modules 1 and 3 are in phase. The module in the middle       **/
/** (virtual module 2) is 90 degrees out of phase                        **/
/**                                                                      **/
/** NOTE: The Minicube-II robot is not ballanced. The center of mass     **/
/** does not fall in the middle betcause the weight is not uniformelly   **/
/** distributed. The rear part carries the batteries. For that reason    **/
/** the sideways movement is not performed completely parallel to the    **/
/** robot trunk axis and the robot turns a little bit. It can be         **/
/** corrected adding some extra weight in the front part                 **/
/** --------------------------------------------------------------------- */
/** (c) Dr. Juan Gonzalez-Gomez.                                          */
/** Feb/2011                                                              */
/**-----------------------------------------------------------------------*/
/** GPL license                                                           */
/**************************************************************************/
//-- Specify the PIC micro-controller used in the Skycube board
#include <pic16f876a.h>

//-- Oscillator library
#include "oscillator.h"

//-- Location of the test button
#define TEST_BUTTON RA0

//-- Constant for determining the test button state
#define PRESSED  0
#define RELEASED 1

/**************************************/
/** LOCOMOTION PARAMETERS             */
/**************************************/
//-- This parameters determine the locomotion. They can be changed by the
//-- user. It is not necessary to change the code, just this parameters
#define Av   35     //-- Vertical amplitude
#define Ah   Av     //-- Horizontal amplitude
#define PD   0      //-- Phase diff. between two vertical servos
#define PDvh 90     //-- Phase diff. between vertial and horiz. servos
#define P0   0      //-- Initial phase
#define I    5      //-- Phase Increment
#define DT   10     //-- Locomotion duration (in periods)

/**********************************************/
/** GLOBAL VARIABLES                          */
/**********************************************/

//-- VIRTUAL SERVOS!
//-- For locomotion porposes we will think of robots as composed of virtual
//-- modules. Virtual module 1 is the tail, 2 is in the middle and 3 is the head
//-- The mapping between the virtual servos and the PWM channel to witch they are
//-- attached is determined by the v variable

//-- A value of '0' means module not used
//-- Virtual servos:              1  2  3
unsigned char v[]={0,             2, 6, 8};

//-- The meaning of the previous assigment is the following:
//-- Only the virtual servo 1 is used, that is connectec to the pwm channel 4


/** VIRTUAL SERVOS PARAMETERS **/

//-- Phase increment for all the servos
//-- Seq number     0      1
__code int INC[] = {0,     I};

//-- Duration of each oscillation mode (in periods)
__code int NT[]  = {0,     DT};

//-- Parameters for VIRTUAL MODULE 1
__code int A1[]  = {Av,    Av};
__code int O1[]  = {0,     0};
__code int P1[]  = {P0,    P0};

//-- Parameters for VIRTUAL MODULE 2
__code int A2[]  =  {Ah,   Ah};
__code int O2[]  =  {0,    0};
__code int P12[]  = {PDvh, PDvh};

//-- Parameters for VIRTUAL MODULE 3
__code int A3[]  =  {Av,   Av};
__code int O3[]  =  {0,    0};
__code int P13[]  = {PD,   PD};

/*******************************/
/** VARIABLES IMPORTED         */
/** From the OCILLATOR module  */
/*******************************/
extern int oscillator_periods;
extern int oscillator_new_period;


//----------------------------
//- MAIN PROGRAM
//----------------------------

void main(void)
{
  //-- The variable m is used to store the current oscillation
  unsigned char m=0;

  //-- Get the number of oscillations configured by the user
  unsigned char TAM=sizeof(A1)/sizeof(int);

  //-- Oscillator module initialization
  oscillator_init();

  //-- Set the parameters of the virtual servos
  oscillator_set_params(0);

  //-- Button configuration
  //-- The RA0 bit is configured as a digital input
  ADCON1=0x06;
  TRISA0 = 1;


  //----------------------
  //-- Main loop
  //----------------------
  while (1) {

     //-- Calculate module positions from the Oscillators
     oscillator_pos();

     //-- Check if the test button has been pressed
    if (TEST_BUTTON==PRESSED) {

      //-- Change to the following oscillation mode
      m = (m+1) % TAM;

      //-- Set the new oscillators parameters
      oscillator_set_params(m);

      //-- Wait until the test button is released
      while(TEST_BUTTON==PRESSED);
    }

    //-- Check if time has elapsed. If so, change the oscillation mode
    if (oscillator_new_period==1 && oscillator_periods>=NT[m]) {

      //-- Reset the variables
      oscillator_new_period=0;
      oscillator_periods=0;

      //-- Change to the following oscillation mode
      m = (m+1) % TAM;

      //-- Set the new oscillators parameters
      oscillator_set_params(m);
    }
  }

}
