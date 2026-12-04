/****************************************************************************/
/* body_cyl.cpp   (C) Dr. Juan Gonzalez-Gomez. January 2009                 */
/*--------------------------------------------------------------------------*/
/* GPL LICENSE                                                              */
/*--------------------------------------------------------------------------*/
/* An example of simulation of a falling cylinder using the                 */
/* Open Dynamics Engine                                                     */
/*--------------------------------------------------------------------------*/
/* This file contains the functions needed for building the box             */
/* ODE model and drawing it                                                 */
/****************************************************************************/
 
#include <math.h>
#include <ode/ode.h>
#include "drawstuff.h"
#include "parameters.h"
#include "body_cyl.h"


/*-------------------------------------------------------------------------*/
/* Build a ODE Cylinder body model.                                        */
/*                                                                         */
/* INPUT:                                                                  */
/*   -world: The ODE world in which the robot will be deployed             */
/*   -space: The collision space                                           */
/*                                                                         */
/* OUTPUT:                                                                 */
/*   -cyl: The cylinder built                                              */
/*-------------------------------------------------------------------------*/
/*  The body consist of one geometry that is a cylinder                    */
/*-------------------------------------------------------------------------*/
void Body_cyl_new(MyBody *cyl, dWorldID world, dSpaceID space)
{
  dMass m;
		
	//-------------------------------------
  //-- Create the body
  //-------------------------------------	
	cyl->body = dBodyCreate(world);	
  
  //-- Set its position and orientation
  Body_cyl_init(cyl);
  
  //-- Set its mass
	dMassSetCylinderTotal (&m, MASS, 3, CYL_RADIUS, CYL_LENGTH);
  dBodySetMass (cyl->body,&m);
  
  //-- Create its geometry and associate it to the body
  #ifdef ODE0_9
    cyl->geom=dCreateCylinder (space,CYL_RADIUS,CYL_LENGTH);	
  #else
    cyl->geom=dCreateCCylinder (space,CYL_RADIUS,CYL_LENGTH);	
  #endif

  dGeomSetBody (cyl->geom,cyl->body);
}


/*----------------------------------------------------------------------*/
/* Set the initial state for the body (position and orientation)        */
/*----------------------------------------------------------------------*/
void Body_cyl_init(MyBody *cyl)
{
  //-- Set its initial position 
  dBodySetPosition(cyl->body, CYL_XINI, CYL_YINI, CYL_LENGTH/2);
    
    
  //-- Set its initial rotation
  //dMatrix3 R;
	//dRFromAxisAndAngle(R,1,0,0,M_PI/5);
	//dBodySetRotation (cyl->body,R);
}

/**********************************/
/* Draw a Geometry on the screen  */
/**********************************/
static void drawGeom (dGeomID g)
{
  const dReal *pos;
  const dReal *R;
  dReal radius,length;
  dReal pos2[4];	

  //-- Read its position and orientation
  pos = dGeomGetPosition (g);
  R = dGeomGetRotation (g);
		
	//-- Before drawing the box, the object is scaled
  pos2[0]=pos[0]*VIEW_SCALE;
  pos2[1]=pos[1]*VIEW_SCALE;
  pos2[2]=pos[2]*VIEW_SCALE;
    
  //-- Draw the Cylinder

  #ifdef ODE0_9
    dGeomCylinderGetParams (g,&radius,&length); 
  #else
    dGeomCCylinderGetParams (g,&radius,&length); 
  #endif
		
  dsDrawCylinder (pos2,R,length*VIEW_SCALE,radius*VIEW_SCALE);
  
}


/************************************************************/
/* Draw the body on the screen.                             */
/************************************************************/
void Body_cyl_render(MyBody *box)
{
  
  //-- Set the body texture
  dsSetTexture (DS_WOOD);
  
  //-- Set the color: Red, green and blue components
  dsSetColor (0.0, 1.0, 0.0);
  
  //-- Draw the body
  drawGeom(box->geom);

}







