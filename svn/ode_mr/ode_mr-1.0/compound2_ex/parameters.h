/****************************************************************************/
/* parameters.h   (C) Dr. Juan Gonzalez-Gomez. January 2009                 */
/*--------------------------------------------------------------------------*/
/* GPL LICENSE                                                              */
/*--------------------------------------------------------------------------*/
/* An example of creation of compound bodies using the Open Dynamics Engine */
/****************************************************************************/

/*-----------------------------------------------------------*/
/*--                       CONSTANTS                       --*/
/*-----------------------------------------------------------*/

/*-------------------*/
/*-      BODY        */
/*-------------------*/
#define MASS     0.05    //-- Body mass, in Kg.

#define L         0.036     //-- Length. In meters
#define W         0.052     //-- Width. In meters
#define H         W         //-- Height. In meters

#define ZINI      0.2       //-- Initial Z position

/*------------------*/
/* GEOMETRIES       */
/*------------------*/
#define THICKNESS 0.003      //-- Geometries thickness, in meters

//-- Length of pieces 1 and 2
#define L1        sqrt(L*L+H/2*H/2)

//-- Angle between the y axis and the pieces 1 and 1
#define PHI       atan(H/(2*L))


/*-----------------------*/
/* VISUALIZATION         */
/*-----------------------*/

//-- View scale
#define VIEW_SCALE 10

//-- Pause between two simulation step (in micro seconds)
//-- This constant should be changed according the computer speed. 
//-- If the simulation runs very fast, PAUSE should be increased.
#define PAUSE 10000 

/*-------------------*/
/* ODE CONSTANTS     */
/*-------------------*/
//-- friction coefficients
#define MU                   0.2
#define MU2                  MU

//-- Gravity constant (in meters/s^2)
#define GRAVITY_CTE         -9.81

//-- Other ODE parameters
#define CFM                  1e-5
#define ERP                  0.2
#define MAX_CORRECTING_VEL   0.1
#define SURFACE_LAYER        0.0001
#define STEP                 0.005
#define BOUNCE               0.1
#define BOUNCE_VEL           0.1
#define SOFT_CFM             0.01
#define MAX_CONTACTS         4




