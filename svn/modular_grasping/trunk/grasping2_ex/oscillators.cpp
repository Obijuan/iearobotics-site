/***********************************************************************/
/* Oscillators.cpp                                                     */
/*---------------------------------------------------------------------*/
/* GPL LICENSE                                                         */
/*---------------------------------------------------------------------*/
/***********************************************************************/

#include "robot.h"
#include "parameters.h"
#include "oscillators.h"

//-- Generator's parameters
//-- These parameters are used for controlling the gaits
static dReal Av=0, Ah=0;             //-- Horizontal and vertical amplitudes
static dReal PDv=0, PDh=0, PDvh=0;   //-- Phase differences
static dReal F0=0;                   //-- Initial phase
static dReal Oh=0;                   //-- Horizontal Offset

//-- Discrete time
static int n=0;

/*---------------------------------------------------------------------------*/
/* Simulation of the sinusoidal oscillators. This function is called         */
/* every time all the servos have reached their reference positions. The     */
/* next servo positions are calculated by means of sampling sinusoidal       */
/* functions                                                                 */
/*  The n variable is the discrete time                                      */
/* The function for calculating the servo position depends on the type of    */
/*  module: horizontal (yawing) or vertical (pitching)                       */
/* The equations are:                                                        */
/*   -Vertical servos:                                                       */
/*         pos(i) = Av*sin(2*PI*n/N + PDv*(i/2) + F0);                       */
/*   -Horizontal servos:                                                     */
/*         pos(i) = Ah*sin(2*PI*n/N + PDh(i-1)/2 + PDvh + F0) + Oh           */
/*  Where N is the total number of samples. The default is 32                */
/*                                                                           */
/* RETURN:                                                                   */
/*   1: The actual cycle has been completed                                  */
/*   0: The actual cycle is NOT finished                                     */
/*---------------------------------------------------------------------------*/
int oscillators_simulation(MySnake *snake)
{
  dReal phase;
  
  //-- The new positions are calculated for all the servos
  //-- There are MOD modules
  for (int i=0; i<MOD; i++) {
    
    if (i%2==0) {
      //-- when i is even: Pitching servo
      //-- Calculate its position according the equation
      phase = PDv*(i/2) + F0;
      snake->servo_ref_pos[i]=Av*sin(2*M_PI*n/N + DEG2RAD(phase) );
    }
    else {
      //-- When i is odd: Yawing servo
      //-- Calculate its position according the equation
      phase = PDh*(i-1)/2 + PDvh + F0;
      snake->servo_ref_pos[i]=Ah*sin(2*M_PI*n/N + DEG2RAD(phase))+Oh;
    }    
  }
  
  //-- Increment the discrete time. Its value is between 0 and N-1
  n = (n + 1) % N;
	
  if (n==0) return 1;  //-- Cycle finished!
 
  return 0; //-- Cycle not yet finished
}

/***************************************************************************/
/*  Functions for realizing the gaits                                      */
/*  The generator's parameters are set according the gait to be realized   */
/*  There are one sinusoidal generator for each joint. The generators are  */
/*  divided into two groups: horizontal and vertical for controlling both  */
/*  the pitch and yaw joints                                               */
/*                                                                         */
/*   CONTROL SPACE                                                         */
/*   -Parameters for the vertical generators:                              */
/*      -Av: Amplitude. (0,90) degrees                                     */
/*      -PDv: Phase difference between two adjacent vertical generators    */
/*            (0,180) degrees                                              */
/*   -Parameters for the horizontal generators:                            */
/*      -Ah: Amplitude. (0,90) degrees                                     */
/*      -PDh: Phase difference between two adjacent horizontal generators  */
/*             (0,180) degrees                                             */
/*      -Oh: Offset (mean value)                                           */
/*   -Other parameters:                                                    */
/*      -F0: Initial phase                                                 */
/*      -PDvh: Phase difference between the vertical and horizontal        */
/*             generators                                                  */
/***************************************************************************/


/*---------------------------------------------------*/
/* The snake moves in a straight line.               */
/* Input parameters are from the SHAPE SPACE:        */
/*  -alfa: winding angle (0-120 degrees)             */
/*  -k: Number of vertical undulations               */
/*---------------------------------------------------*/
void oscillators_straight(dReal alfa,dReal k, dReal phase_ini, int direction)
{
  //-- No horizontal wave
  Ah=0; Oh=0; F0=phase_ini;
  
  //-- There are a vertical wave
  //-- Get the control parameters from the space parameters
  Av=2*alfa*sin(2*M_PI*k/MOD);
  PDv=direction*(4*M_PI*k/MOD)*180/M_PI;
}

/*----------------------------------------------------------------------------*/
/* Side-winding gait. The snake moves parallel to its body axis, to the left  */
/* or to the right.                                                           */
/* Input parameters are from the SHAPE SPACE:                                 */
/*  -alfah: Horizontal winding angle (0-120 degrees)                          */
/*  -kh: Number of horizontal undulations                                     */
/*----------------------------------------------------------------------------*/
void oscillators_side_winding(dReal alfah, dReal kh, 
                              dReal phase_ini, int direction)
{
  dReal kv=kh;
  F0=phase_ini;
  
  //-- There is a low amplitude vertical wave
  Av=2*3*sin(2*M_PI*kv/MOD);
  PDv=direction*(4*M_PI*kv/MOD)*180/M_PI;
  
  //-- There is a horizontal wave. Both the vertical and horizontal waves
  //-- have the same undulations
  Oh=0;
  Ah=2*alfah*sin(2*M_PI*kh/MOD);
  PDh=PDv;
  PDvh=0;
}

/*----------------------------------------------------------------------------*/
/* flapping. The robot performs a lateral shifting                            */
/*----------------------------------------------------------------------------*/
void oscillators_flapping(int phase_ini, int direction)
{
  dReal alfa=12;
	F0=phase_ini;
  
  //-- All the vertical joints are in phase
  //-- All the horizontal joints are in phase
  //-- The phase difference between vertical and horizontal is 90 degrees
  //-- The Amplitudes are very small. If they are bigger, the rolling gait
  //-- is performed
  Av=2*alfa/MOD;
  Ah=Av;
  PDv=0;
  PDh=0;
  PDvh=direction*90;
  Oh=0;
}

/*------------------------------------------------*/
/* The snake moves in a circular arc              */
/* Input parameters from the SHAPE SPACE          */
/*   -alfah: arc's angle (0-360)                  */
/*   -kv: Number of vertical undulations          */
/*------------------------------------------------*/
void oscillators_turning(dReal alfah, dReal alfav, dReal kv,
                         dReal phase_ini, int direction)
{
  F0=phase_ini;
 
  //-- There are no horizontal wave, but the yawing joints angle is set to
  //-- a fixed value
  Ah=0; F0=0;
  Oh=-2*alfah/MOD;
  
  //-- There are a vertical wave
  //-- Get the control parameters from the space parameters
  Av=2*alfav*sin(2*M_PI*kv/MOD);
  PDv=direction*(4*M_PI*kv/MOD)*180/M_PI;
}

/*---------------------------------------------------------------------------*/
/* Rolling gait. The snake rolls around its body axis. The shape of its body */
/* has a U-shape.                                                            */
/* Input parameters are from the SHAPE SPACE:                                */
/*  -alfa: arc angle (0-360 degrees)                                         */
/*---------------------------------------------------------------------------*/
void oscillators_rolling(dReal alfa, dReal phase_ini, int direction)
{
  //-- All the vertical joints are in phase
  //-- All the horizontal joints are in phase
  //-- The phase difference between vertical and horizontal is 90 degrees
  //-- The amplitudes should not be so small. If they are, the snake will
  //-- perform the flapping gait.
  F0=phase_ini;
  Av=2*alfa/MOD;
  Ah=Av;
  PDv=0;
  PDh=0;
  PDvh=direction*90;
  Oh=0;
}

/*----------------------------------------------------------------------------*/
/* Inclined Side-winding gait.                                                */
/* Input parameters are from the SHAPE SPACE:                                 */
/*  -alfa: winding angle (0-120 degrees)                                      */
/*  -k: Number of undulations                                                 */
/*----------------------------------------------------------------------------*/
void inclined_side_winding(dReal alfa, dReal k, int direction)
{
  dReal alfav = alfa*sin(45);
  dReal alfah = alfav;
  dReal kv=k;
  dReal kh=k;
  
  
  //-- Vertical wave
  Av=2*alfav*sin(2*M_PI*kv/MOD);
  PDv=direction*(4*M_PI*kv/MOD)*180/M_PI;
  
  //-- Horizontal wave
  Oh=0;
  Ah=2*alfah*sin(2*M_PI*kh/MOD);
  PDh=PDv;
  PDvh=0; 
}



/*-----------------------------------------------------------------------------*/
/* S-shaped Rotating gait. The snake performs a rotation parallel to the ground */
/* changing the orientation of its body.                                       */
/* It is quite similar to the side-winding gait but the robot rotates instead  */
/* of performing the lateral shifting.                                         */
/* Input parameters are from the SHAPE SPACE:                                  */
/*  -alfah: winding angle (0-120 degrees)                                      */
/*  -kh: Number of horizontal undulations                                      */
/*-----------------------------------------------------------------------------*/
void rotating_S(dReal alfah, dReal kh, int direction)
{
  dReal kv=2*kh;
  
  //-- The vertical wave have a very low amplitude and the number of undulation
  //-- is double than the horizontal wave
  Av=2*5*sin(2*M_PI*kv/MOD);
  PDv=direction*(4*M_PI*kv/MOD)*180/M_PI;
  
  //-- The horizontal wave has a bigger amplitude
  Oh=0;
  Ah=2*alfah*sin(2*M_PI*kh/MOD);
  PDh=direction*(4*M_PI*kh/MOD)*180/M_PI;
  PDvh=0;
}

/*-----------------------------------------------------------------------------*/
/* U-shaped Rotating gait. The snake performs a rotation parallel to the ground */
/* changing the orientation of its body. The snake body has a U-shaped         */
/* Input parameters are from the SHAPE SPACE:                                  */
/*  -alfa: horizontal arc angle (0-360 degrees)                                */
/*-----------------------------------------------------------------------------*/

void rotating_U(dReal alfa, int direction)
{
  dReal kv=2;
  
  //-- The vertical wave have a very low amplitude 
  Av=2*5*sin(2*M_PI*kv/MOD);
  PDv=direction*(4*M_PI*kv/MOD)*180/M_PI;
  
  //-- The horizontal joints are in phase
  Oh=0;
  Ah=2*alfa/MOD;
  PDh=0;
  PDvh=direction*90;
}
