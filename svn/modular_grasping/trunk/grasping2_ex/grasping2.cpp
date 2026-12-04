/***********************************************************************/
/* snake.cpp.  Dr. Juan Gonzalez-Gom ez. December 2008                 */
/*                 Gionata Salvietti	 March 2009                      */
/*---------------------------------------------------------------------*/
/* GPL LICENSE                                                         */
/*---------------------------------------------------------------------*/
/* An example of simulation of a modular snake robot using the         */
/* Open Dynamics Engine (ODE)                                          */
/*---------------------------------------------------------------------*/
/***********************************************************************/
 
#include <unistd.h>
#include <math.h>
#include <ode/ode.h>
#include "drawstuff.h"
#include "parameters.h"
#include "robot.h"
#include "body_cyl.h"
#include "oscillators.h"


// Movement type
#define SIN   0
#define FIXED 1
#define END   2

struct Seq {
  int type; //-- Movement type: Sin or Fixed
  int duration; //-- Movement duration
};

/**************************/
/*-- GLOBAL VARIABLES     */
/**************************/

//-- Movement table
static Seq Movement[]={
{FIXED, 10},
{SIN, 9},  //-- Straight
{SIN, 7},  //-- flapping
{FIXED, 50}, //-- head grasping
{FIXED, 40}, //-- finish
{FIXED, 40}, //-- Arc
{SIN, 2},    //-- Rolling
{FIXED, 100}, //-- Central grasping
{FIXED, 40},  //-- finish
{SIN, 3},     //-- Straight
{FIXED, 40},  //-- preparation
{FIXED, 50},  //-- Tail grasping
{END, 0},
};

//-- Movement number
int mov=0;

//-- World identificator
static dWorldID world;

//-- Collision space identification
static dSpaceID space;

//-- JointGroup identification
static dJointGroupID contactgroup;

//-- The modular snake robot to be simulated
static MySnake snake;

//-- The cylinder
static MyBody cyl;

//-- Sample number. It is the discrete time used for sampling the
//-- sin function
static int n=0;

//-- Absolute time
static int t=0;
static int cycle=0;

/***************************************************************************/
/* CALLBACK FUNCTIONS                                                      */
/***************************************************************************/

/*---------------------------------------------------------------------------*/
/* Callback function invoked by the dSpaceCollide function when two objects  */
/* are about to collide                                                      */
/* The contact points should be found and a special contact joints should be */
/* added. After that simulation step, the contact joints should be removed   */
/*---------------------------------------------------------------------------*/
static void nearCallback (void *data, dGeomID o1, dGeomID o2)   
{
  int i;
   
  //-- Get the body's ID
  dBodyID b1 = dGeomGetBody(o1);
  dBodyID b2 = dGeomGetBody(o2);
  
  //-- If they are connected by a joint, no colision detection is done. Finish
  if (b1 && b2 && dAreConnectedExcluding (b1,b2,dJointTypeContact)) {
    return;
  }
 
  //-- Configure the properties for the contact points
  dContact contact[MAX_CONTACTS]; 
  for (i=0; i<MAX_CONTACTS; i++) {
    contact[i].surface.mode = dContactBounce | dContactSoftCFM;
    contact[i].surface.mu = MU;
    contact[i].surface.mu2 = MU2;
    contact[i].surface.bounce = BOUNCE;
    contact[i].surface.bounce_vel = BOUNCE_VEL;
    contact[i].surface.soft_cfm = SOFT_CFM;
    
  }
  
  //-- Get the contact points
  int numc = dCollide (o1,o2,MAX_CONTACTS,&contact[0].geom, sizeof(dContact));

  
  //-- If there are at least one contact point...
  if (numc!=0) {
    
    //-- For every contact point a joint should be created
    for (i=0; i<numc; i++) {

      //-- Create the joint and add it to the contact group
      dJointID c = dJointCreateContact (world,contactgroup,&contact[i]);
      
      //-- Set the articulation between the two bodies
      dJointAttach (c,b1,b2);
    }
  }   
}

//----------------------------------------------------------------------
//-- Simulation start callback function. This function is called when
//-- the simulation is started.
//-- The camera viewpoint is set
//----------------------------------------------------------------------
static void start()
{
  //-- Camera position. 
  static float xyz[3] = {-9.1f,-10.9f, 13.13f};

  //-- Camera orientation. The three values are Pan, Tilt and Roll.
  //-- A (0,0,0) value means the camera is point to the positive direction of
  //-- of the x axis and it is parallel to the ground.
  static float hpr[3] = {-0.5f,-50.5f,0.0f};

  //-- Set camera position and orientation
  dsSetViewpoint (xyz,hpr);

}

/*---------------------------------------------------------*/
/* Callback function that is called when a key is pressed  */
/*---------------------------------------------------------*/
static void command (int cmd)
{  
  if (cmd=='q') {
    //-- Finish the simulation and exit
    dsStop();
  }
}


/***************************************************************************/
/* FUNCTIONS FOR PERFORMING THE SIMULATION                                 */
/***************************************************************************/

void fixed_head_grasping(dReal angle)
{
  for (int i=0; i<MOD; i+=2)
    snake.servo_ref_pos[i]=0.0;


  for (int i=MOD-9; i<MOD; i+=2) {
      snake.servo_ref_pos[i]=-angle;
  }    
  
}

void fixed_tail_grasping(dReal angle)
{
  for (int i=0; i<MOD; i+=2)
    snake.servo_ref_pos[i]=0.0;


  for (int i=1; i<MOD/2; i+=2) {
      snake.servo_ref_pos[i]=-angle;
  } 
}

void fixed_arc(dReal angle)
{
  for (int i=0; i<MOD; i+=2) {
      snake.servo_ref_pos[i]=0.0;
      snake.servo_ref_pos[i+1]=-2*angle/MOD;
  } 
}

void fixed_central_grasping(dReal angle)
{
  for (int i=0; i<MOD; i+=2)
    snake.servo_ref_pos[i]=0.0;
 
  snake.servo_ref_pos[1]=0.0;
  snake.servo_ref_pos[3]=90;
  for (int i=5; i<MOD-7; i+=2) {
      snake.servo_ref_pos[i]=-angle;
  } 
  snake.servo_ref_pos[MOD-5]=90;
  snake.servo_ref_pos[MOD-3]=0;
  snake.servo_ref_pos[MOD-1]=0;
}

void movements_sequence()
{
  printf ("Movement: %d\n",mov);
  t=0;
  cycle=0;
  if (mov==0) {
    for (int i=0; i<MOD; i++) {
      snake.servo_ref_pos[i]=0.0;
    }
  } 
  else if (mov==1) {
    oscillators_straight(20,2,90,-1);
  }
  else if (mov==2) {
    oscillators_flapping(0,1);
  }
  else if (mov==3) {
    fixed_head_grasping(60);
  }
  else if (mov==4) {
    for (int i=0; i<MOD; i++) {
      snake.servo_ref_pos[i]=0.0;
    }
  }
  else if (mov==5) {
    fixed_arc(250);
  }
  else if (mov==6) {
    oscillators_rolling (250,0,-1);
  }
  else if (mov==7) {
  	fixed_central_grasping(59);
  }
  else if (mov==8) {
    for (int i=0; i<MOD; i++) {
      snake.servo_ref_pos[i]=0.0;
    }
  }
  else if (mov==9) {
    oscillators_straight(20,2,90,-1);
  }
  else if (mov==10) {
    for (int i=0; i<MOD; i++) {
      snake.servo_ref_pos[i]=0.0;
    }
  }
  else if (mov==11) {
    fixed_tail_grasping(59);
  }

}

/*void movements_sequence()
{
  printf ("Movement: %d\n",mov);
  t=0;
  cycle=0;
  if (mov==0) {
    for (int i=0; i<MOD; i++) {
      snake.servo_ref_pos[i]=0.0;
    }
  } 
  else if (mov==1) {
    oscillators_straight(10,2,90,-1);
  }
  else if (mov==2) {
    oscillators_side_winding (15,1,90,-1);
  }
  else if (mov==3) {
    oscillators_flapping(0,1);
  }
  else if (mov==4) {
    oscillators_straight(10,2,90,-1);
  }
  else if (mov==5) {
    oscillators_turning(250,20,3,90,-1);
  }
  else if (mov==6) {
    fixed_arc(250);
  }
  else if (mov==7) {
    fixed_grasp_2finger(460);
  }

}*/


/*-------------------------------------------------------------------------*/
/* Servos simulation                                                       */
/* This function performs a simulation step in the servos.                 */
/* A proportional controller is used, with a KP gain.                      */
/* The current servo angle is read and compared to the reference position  */
/* This difference is the error. Then the servo angular velocity is set.   */
/* It is proportional to the error, but it has a maximum value (WMAX).     */
/*                                                                         */
/* If all the servos have reached their reference positions, the           */
/* sequence_generation() function is called for calculating the next       */
/* reference angles                                                        */
/*                                                                         */
/* For obtaining a smoother simulation the servos are not allowed to reach */
/* their reference position. When the servo angle is near the reference    */
/* position (and therefore the servo velocity is not 0) the new position is */
/* calculated. This way, the servos never stop and the movement is         */
/* smoother.                                                               */
/*-------------------------------------------------------------------------*/
void servos_sim()
{
  int stable=0;
	int finished;
  
  //-- For every servo in the snake robot...
  for (int i=0; i<MOD; i++) {
     
    //-- Get the current servo angle
    dReal pos = dJointGetHingeAngle(snake.joint[i]);
  
    
    //-- Calculate the error as the difference between the current and
    //-- the reference positions. It is the distance the servos should
    //-- move to reach the reference position
    dReal error = pos - DEG2RAD(snake.servo_ref_pos[i]);
    
    //-- Proportional controller. The servo angular velocity is calculated
    //-- by multiplying the error and the KP constant. If the distance is
    //-- big, the servo moves fast. If the distance is small, the servo
    //-- moves slow. When it reach the reference position, the velocity is 0
    dReal velocity = -error*KP;

    //-- Velocity limitation. It cannot move faster than the maximum servo
    //-- angular velocity (given by the WMAX constant)
    if (velocity > WMAX) velocity = WMAX;
    if (velocity < -WMAX) velocity = -WMAX;
    
    //-- Set the velocity resolution. Anything below 0.2 will be
    //-- considered as 0
		//if (fabs(velocity)<0.3) velocity=0.0;

	  //printf ("Vel: %f\n",fabs(velocity));

    //-- Set the servo angular velocity
    dJointSetHingeParam(snake.joint[i], dParamVel, velocity);
    
    //-- Check if the ith servo is near the reference position. The servo
    //-- is "near" the reference position when its distance to it is smaller
    //-- than the ERROR constant
    if (fabs(error)<ERROR) stable++;
  }  
 
  //-- When all the servos have reached the reference position...
  //-- the next movement should be calculated
	if (stable==MOD) {

    //-- Fixed movement
		if (Movement[mov].type==FIXED) {
      //printf ("t: %d\n",t);
      if (t>=Movement[mov].duration) {
        mov++;
 				movements_sequence();
      }
    //-- Sinusoidal oscillation gait
    } else if (Movement[mov].type==SIN) {

		  finished=oscillators_simulation(&snake);
		  if (finished) {
        cycle+=1;
	      printf ("Cycle: %d\n",cycle);
        if (cycle==Movement[mov].duration) {
          mov++;
          movements_sequence();
        }
      }
    } 
  }

}

/*--------------------------------------------------------------------------*/
/*- Simulation loop. This function is called at every simulation step.      */
/*  IT IS THE MAIN SIMULATION FUNCTION.                                     */
/*  For every step, the following task should be done:                      */
/*    -Check the collisions between the objects                             */
/*    -Perform the simulation step: all the body positions, velocities and  */
/*     acceleration are calculated for this instant.                        */
/*    -Servo simulation: All the servo should be simulated                  */
/*    -Remove the contact points                                            */
/*    -Draw the Snake on the screen                                         */
/*--------------------------------------------------------------------------*/
static void simLoop (int pause)
{
  if (!pause) {
    //-- Collision detection. If two or more objects are about to collide, the
    //-- "nearcallback" function is called.
    dSpaceCollide (space,0,&nearCallback);

    //-- Perform a simulation step. All the objects are updated
    dWorldStep(world,STEP);

    //-- Perform a simulation step on the servos. All of them are updated
    servos_sim();

    //-- Remove the contacting points
    dJointGroupEmpty (contactgroup);

    //-- Wait. It is a small pause for reducing the CPU usage.
    //-- If the snake moves very fast, the PAUSE constant should be bigger.
    //-- If the snake moves very slow, the PAUSE constant should be smaller.
    usleep(PAUSE);
  }

  //-- Draw the snake on the screen
  Robot_render(&snake);
		
  //-- Draw the cilinder
	Body_cyl_render(&cyl);

  t++;

}

/*******************/
/*     MAIN        */
/*******************/
int main (int argc, char **argv)
{
  /*-------------------------------------------------------------*/
  /* Set the drawstuff parameters and callback functions.        */
  /*-------------------------------------------------------------*/
  
  dsFunctions fn;
  
  //-- Set the Starting simulation Callback function
  fn.start = &start;
  
  //-- Set the Simulation step callback function
  fn.step = &simLoop;

  //-- Set the key pressed callback function
  fn.command = &command;

  //-- Others
  fn.version = DS_VERSION;
  fn.stop = 0;
  fn.path_to_textures = (char *)"./textures";

  /*------------------------------------------------------------------*/
  /* Create the simulation world. It is a container for all the       */
  /* virtual objects that want to be simulated                        */
  /* This virtual world knows nothing about how to draw the objects   */
  /*------------------------------------------------------------------*/
 
  //-- Create the virtual world
  world = dWorldCreate();
  
  //-- Set the gravity. (Earth gravity: -9.81)
  dWorldSetGravity (world,0,0,GRAVITY_CTE);

  //-- Set the CFM parameter.
  dWorldSetCFM (world,CFM);

  //-- Set the auto disabled flag. All the idle objects are disabled, so that
  //-- no resources are needed for its simulation.
  dWorldSetAutoDisableFlag (world,1);

  //-- Set the other ODE parameters (see the ODE documentation for details)
  dWorldSetContactMaxCorrectingVel (world,MAX_CORRECTING_VEL);
  dWorldSetContactSurfaceLayer (world,SURFACE_LAYER);

  //-- Create the collision space. It contains all the geometries that should
  //-- be check for collisions.
  space = dHashSpaceCreate (0);

  //-- Create the contact group for storing the contact point of every collision
  contactgroup = dJointGroupCreate (0);
  
  //-- Create a plane that acts as the ground. It is given by the equation:
  //-- a*x + b*y + c*z = d, where (a,b,c) is the unitary vector perpendicular
  //-- to the plane. In this simulation, the ground is located at (0,0,1). 
  //-- That is, the z=0 plane.
  dCreatePlane (space,0,0,1,0);

  //-- Build the snake robot
  Robot_new(&snake,world,space);
		
	//-- Build the cylinder
  Body_cyl_new(&cyl,world,space);
  
  movements_sequence();
 

  /********************************/
  /** START THE SIMULATION        */
  /********************************/
  //-- This is the main loop. All the callback functions will be called.
  //-- The screen dimensions are passed as parameters
  dsSimulationLoop (argc,argv,400,300,&fn);

  /**************************/
  /* END OF THE SIMULATION  */
  /**************************/

  //-- Destroy the contact group
  dJointGroupDestroy (contactgroup);
  
  //-- Destroy de collision space
  dSpaceDestroy (space);
  
  //-- Destroy the world!!! 
  dWorldDestroy (world);

  return 0;
}
