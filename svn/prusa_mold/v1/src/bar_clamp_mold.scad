//--------------------------------------------------------------------------
//-- Bar camp mold generator
//-------------------------------------------------------------------------
//  Authors
//-- Cesar Augusto Fernandez Cano
//-- Juan Gonzalez Gomez (Obijuan)
//-- (c) Feb, 2012
//------------------------------------------------------------------------
// GPL license
//------------------------------------------------------------------------
use <Prusa-I2-src/bar-clamp.scad>

//-------------------------------------------------------------------
//-- User parameters. Change it to fit your needs
//------------------------------------------------------------------
//-- Number of bar clamps part in the mold,
//-- They are arranged by rows and columns
rows = 2;
columns = 2;

//-- Space between parts and the walls
space = 5;

//-- Box parameters:
//-- Wall thickness
wall_th = 2;

//--Bottom thickness
bottom_th = 3;

//-- Bottom thickness of the final silicone mold
// (it is the distance between the top of the bar clamps and
// the box height)
silicone_th = 4;

holes_diam = 8.2;

//-- Configure if the mold box has corners for holding doors
//-- These doors are used for closing the lateral holes
mold_with_doors = true;

//-- If true, the horizontal bars are shown
//-- Just for documentation pourposes
show_bars = false;

//-- Part resolution
//resolution=20;  //-- standar resolution
resolution=50;    //-- High resolution

//show_mold=false;

//-----------------------------------------------------------
//--  End of the USER parameters   
//-----------------------------------------------------------

//---------------------------------------------------------------------------
//-- Internal parameters, for implementation pourposes  
//--------------------------------------------------------------------------


//-- These are the dimensions of the box containing 
//-- one bar clamp
lx = 27;
ly = 15.5;
lz = 15;

//-- Location of the bar clamp horizontal hole
drill_z = 7.5;
drill_x = 17; 


//-- Calculate the mold box dimensions
box_lx = columns *  (lx + space) + space;
box_ly = rows * (ly + space) + space;
box_lz = bottom_th + lz + silicone_th;


//-- Auxiliary modules for making easier the
//-- implementation

//-------------------------------------------------
//-- Module Box
//-- It creates the mold box
//-- (bx,by,bz) are the internal dimensions
//-- w_th: Wall thickness
//-- b_th: bottom thickness
//-------------------------------------------------

module box(bx,by,bz,w_th,b_th)
{
  difference() {
    translate([0,0,bz/2])
      cube([bx+2*w_th, by+2*w_th, bz],center=true);
    translate([0,0,bz+b_th])
      cube([bx,by, 2*bz],center=true);
  }
}

//------------------------------------------------------------------
//-- Module bar_clamp_array
//-- it imports the bar clamp parts and creates
//-- and array of them
//-- Parameters:
//--   * rows:  Number of rows
//--   * columns: Number of columns
//-------------------------------------------------------------------
module bar_clamp_array(rows, columns)
{
   for (j=[0:rows-1]) {
      for (i = [0 : columns-1] ) {
        translate([(lx+space)*i, (ly+space)*j,0])
          barclamp(resolution);
      }
  }
}

module bar_array(columns)
{
   for (i=[0:columns-1]) {
     translate([drill_x+(lx+space)*i, (box_ly)/2-space,drill_z])
       rotate([90,0,0])
        cylinder(r=holes_diam/2, h=box_ly+10,center=true, $fn=resolution);
  }
}

module lateral_hole(hx,hy,hz)
{
  translate([0,0,hy/2-hz])
  union() {
    rotate([0,90,0])
      cylinder(r=hy/2, h=hx, center=true, $fn=resolution);

     translate([0,0,(hz-hy/2)/2])
     cube([hx,hy,hz-hy/2],center=true);
  }
}

module lateral_hole_array(rows)
{
   for (i=[0:rows-1]) {
        translate([-space-wall_th/2, (ly+space)*i+ly/2,box_lz+1])
          lateral_hole(wall_th+5,10,11);

        translate([box_lx-space+wall_th/2, (ly+space)*i+ly/2,box_lz+1])
          lateral_hole(wall_th+5,10,11);
  }
}

module corner()
{
  difference() {
    cube([2*wall_th,space+wall_th,box_lz]);

    translate([-wall_th,wall_th, bottom_th])
      cube([2*wall_th,space+wall_th,box_lz]);
  }
}


module all_corners()
{
  corner_x = box_lx/2+wall_th;
  corner_y = box_ly/2+wall_th;

  translate([corner_x, -corner_y, 0])
    corner();

  translate([corner_x, corner_y,0])
    mirror([0,1,0]) corner();

  translate([-corner_x, -corner_y,0])
    mirror([1,0,0]) corner();

  translate([-corner_x, corner_y,0])
    mirror([0,1,0]) mirror([1,0,0]) corner();
}

//--------------------------------------
//-- FINAL MOLD GENERATOR
//--------------------------------------
module positive_mold(corners=true)
{

  //-- Distances for centering the parts (they all initially located 
  //-- on the x>0, y>0 cuadrant)
  center_x = -box_lx/2 + space;  
  center_y = -box_ly/2 + space;

  union() {
    //-- Build the final empty mold box
    difference() {
      box(box_lx, box_ly, box_lz,wall_th,bottom_th);

    //-- Bars...
    translate([center_x, center_y,  bottom_th-0.02])
       bar_array(columns);

    //-- Lateral top holes
    translate([center_x, center_y,  0])
      lateral_hole_array(rows);
    }

  //-- Add the bar clamps array
  color([0,1,0])
      translate([center_x, center_y,  bottom_th-0.01])
      bar_clamp_array(rows,columns);
  }

  //-- Add the corners
  if (corners)
    all_corners();

}


//----------------------------------
//-- MAIN 
//----------------------------------

//-- Build the mold generator
positive_mold(mold_with_doors);


//-- For documenting pourposes. Show the bars that have to be inserted
//-- for generating the mold
if (show_bars)
  color([0,0,1])
    translate([-box_lx/2 + space, -box_ly/2 + space,  bottom_th-0.01])
       bar_array(columns);


//-- This is for debugging: generate the box inside the mold
*translate([0,0,box_lz/2])
  cube([box_lx+1,box_ly+1,box_lz],center=true);







