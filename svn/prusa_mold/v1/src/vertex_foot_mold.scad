

//-------------------------------------------------------------------
//-- User parameters. Change it to fit your needs
//------------------------------------------------------------------
//-- Number of vertex part in the mold,
//-- They are arranged by rows and columns
rows = 1;
columns = 1;

//-- Space between parts and the walls
space = 5;

//-- Box parameters:
//-- Wall thickness
wall_th = 2;

//--Bottom thickness
bottom_th = 3;

//-- Bottom thickness of the final silicone mold
// (it is the distance between the top of the part and
// the box height)
silicone_th = 4;

holes_diam = 8.2;

//show_mold=false;

//-- If true, the horizontal bars are shown
//-- Just for documentation pourposes
show_bars = false;

//---------------------------------------------------------------------------
//-- Internal parameters, for implementation pourposes  
//--------------------------------------------------------------------------


//-- These are the dimensions of the box containing 
//-- one vertex
lx = 55;
ly = 90;
lz = 13;

//-- Location of the horizontal drill
drill1_z = 7.5;
drill1_x = 17; 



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
//-- Module part_array
//-- it imports the part and creates
//-- and array of them
//-- Parameters:
//--   * rows:  Number of rows
//--   * columns: Number of columns
//-------------------------------------------------------------------
module part_array(rows, columns)
{
   for (j=[0:rows-1]) {
      for (i = [0 : columns-1] ) {
        translate([(lx+space)*i, (ly+space)*j,0])
           translate([0,17,0]) import("Prusa-I2-STL/frame-vertex-foot.stl");
      }
  }
}


*box(box_lx, box_ly, box_lz,wall_th,bottom_th);

color([0,1,0])
      translate([-box_lx/2 + space, -box_ly/2 + space,  bottom_th-0.01])
         part_array(rows,columns);





