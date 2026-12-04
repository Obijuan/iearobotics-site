//-----------------------------------------------------------------------
//--  A 3D printable chassis for the dcon board
//--  Based on the previous version of the chassis
//--    David Yañez
//--    Juan Gonzalez
//--    Raul Martin
//--  May, 2013
//-----------------------------------------------------------------------
use <obiscad/bcube.scad>

X = 0;
Y = 1;
Z = 2;

//------------------- PART 1:  Main chassis -------------------------------


//-- DCON inner size
inner_size = [42, 72, 11];

//-- Set the Corner radius and resolution
cr=4;
cres=4;

//-- Lateral wall thickness
side_wall_th = 1.8;

//-- Top and bottom side wall thickness
top_wall_th = 8;

//-- Bottom thickness
bottom_th = 3.6;

//-- Minimum bottom height
min_bottom_h = 1.2;

//-- Side connectors length in y
con_ly = 18;


extra = 5;

box_size = [inner_size[X] + 2*side_wall_th,
            inner_size[Y] + 2*top_wall_th,
            inner_size[Z] + bottom_th];


inner_cutout = [inner_size[X], inner_size[Y], box_size[Z]];

//--------------- Dil rail drills
drill = 3.2;

//-- Distance between the center of the top drills
//-- First meassure the distance with calipers (from the ends)
//-- then substract the drill diameter
drill_lx = 27.50 - drill;

//-- The same for the y distance
drill_ly = 16.50 - drill;

//-- Translation drill offset
drill_offset = [0, 3, 0];

//---------------Captive M3 nuts ----------------
nut_h = 2.6;
nut_radius = 6.6/2;


//-- Top and bottom side drills
dx = -box_size[X]/4 + box_size[X]/2;
dy = box_size[Y]/2 - top_wall_th/2;
drill2 = 2;

//------  Inner cutouts ----------

co_circle_pos = [inner_size[X]/4, inner_size[Y]/4+4, min_bottom_h];
co_circle_diam = 12;


co_box1_size = [inner_size[X]/2-4, inner_size[Y]/3, box_size[Z]];
co_box1_pos = [-inner_size[X]/4, -co_box1_size[Y]/2 + inner_size[Y]/2 -3, min_bottom_h];


co_box2_size = [inner_size[X]-4, inner_size[Y]/4, box_size[Z]];
co_box2_pos = [0, co_box2_size[Y]/2 - inner_size[Y]/2 +3 , min_bottom_h];


module dcon_box() {

  
render(convexity = 10)
difference() {

  //-- Main body
  bcube(box_size, cr = cr, cres = cres);

  //-- Inner room
  translate([0,0, inner_cutout[Z]/2 - box_size[Z]/2 + bottom_th])
    cube(inner_cutout, center=true);
    
  //-- Side connectors space
  translate([0, 0, bottom_th])
   cube([box_size[X]+extra, con_ly, box_size[Z]], center=true);
   
  
  translate(drill_offset) { 
  
    //-- Dil rail drills 
    translate([drill_lx/2, 0, 0])
    cylinder(r = drill/2, h = box_size[Z]+extra, center = true);

    translate([-drill_lx/2, 0, 0])
    cylinder(r = drill/2, h = box_size[Z]+extra, center = true);
 
    translate([0, -drill_ly, 0])
    cylinder(r = drill/2, h = box_size[Z]+extra, center = true); 
    
    //-- Dill rail captive nuts
    translate([drill_lx/2,0, min_bottom_h])
      cylinder(r = nut_radius, h = box_size[Z], $fn=6, center = true);
      
    translate([-drill_lx/2,0, min_bottom_h])
      cylinder(r = nut_radius, h = box_size[Z], $fn=6, center = true); 
      
    translate([0, -drill_ly, min_bottom_h])
      cylinder(r = nut_radius, h = box_size[Z], $fn=6, center = true);   
  }  
  
  //-- Top and bottom side drills
  translate([dx, dy, box_size[Z]/2])
  cylinder(r = drill2/2, h = box_size[Z], center = true);
  
  translate([-dx, dy, box_size[Z]/2])
  cylinder(r = drill2/2, h = box_size[Z], center = true);
  
  translate([-dx, -dy, box_size[Z]/2])
  cylinder(r = drill2/2, h = box_size[Z], center = true);
  
  translate([dx, -dy, box_size[Z]/2])
  cylinder(r = drill2/2, h = box_size[Z], center = true);
  
  
  //-- Inner cutouts
  color("green")
  translate(co_circle_pos)
  cylinder(r=co_circle_diam/2, h = box_size[Z], center = true);

  color("green")
  translate(co_box1_pos)
  bcube(co_box1_size, cr = cr, cres = cres);

  color("green")
  translate(co_box2_pos)
  cube(co_box2_size, center = true);
  
}


//---- Side plastic squared connectors (side couplings)
cmale_side = 6;
cmale_len = 2.5;
c_th = side_wall_th;   //-- side coupling wall thickness
c_tolerance = 0.2;

cmale_size = [cmale_len, 3, box_size[Z]-c_th];

cmale_x = cmale_size[X]/2 + box_size[X]/2;
cmale_y = -cmale_size[Y]/2 + box_size[Y]/2 - top_wall_th;
cmale_z = cmale_size[Z]/2 - box_size[Z]/2;


cfemale_size = [cmale_size[X], 
                cmale_size[Y] + 2*c_th + c_tolerance, 
                box_size[Z]];

module coupling_female()
{
  render(convexity = 4)
  difference() {
    cube(cfemale_size, center = true);
    
    translate([0,0, -c_th/2 -extra/2 + c_tolerance])
    cube([cmale_size[X]+extra, cmale_size[Y]+c_tolerance, cmale_size[Z] + extra], center = true);
  }  
}



//-- Male couplings (on the left)
translate([-cmale_x, cmale_y, cmale_z])
cube(cmale_size, center=true);

translate([-cmale_x, -cmale_y, cmale_z])
cube(cmale_size, center=true);


//-- Female couplings (on the right)
translate([cmale_x, cmale_y, 0])
  coupling_female();
  
translate([cmale_x, -cmale_y, 0])
  coupling_female();

//-- Steps

step_size = [inner_size[X], 1.5, 2.3];

color("green")
translate([0, -step_size[Y]/2 + inner_size[Y]/2, step_size[Z]/2 - box_size[Z]/2 + bottom_th])
cube(step_size, center = true);


color("green")
translate([0, step_size[Y]/2 - inner_size[Y]/2, step_size[Z]/2 - box_size[Z]/2 + bottom_th])
cube(step_size, center = true);

}


//-------------------------- PART 2: Dil rail holder (optional) -----------------

dr_side_wall_th = side_wall_th;
dr_side_wall_h = 3;
dr_side_wall_th2 = 6;  //-- Thickness of the top and bottom parts
dr_bottom_th = bottom_th;

dr_step = 1;
dr_l = 3;
dr_h1 = 7;
dr_h2 = 2.8;
dr_h3 = dr_h1 + dr_h2 - dr_step - dr_l * sin(45);
dr_l1 = 41.5;
dr_l2 = 6;

dr_l3 = dr_step + dr_l1 + dr_l2 - dr_l * sin(45);


dr_inner_size = [box_size[X],
                 dr_step + dr_l1 + dr_l2,
                 dr_h1 + dr_h2];
                 
dr_body_size = [dr_inner_size[X], 
                dr_inner_size[Y] + 2*dr_side_wall_th2,
                bottom_th + dr_inner_size[Z]];                 

dr_co1_size = [dr_body_size[X], dr_l1 - 2.0, dr_body_size[Z] ];
dr_co1_pos = [-extra, 
              dr_co1_size[Y]/2 -dr_body_size[Y]/2 + dr_side_wall_th2 + dr_step + 2.0, 
              dr_bottom_th + dr_side_wall_h];  
              
dr_co2_size = [dr_body_size[X], dr_l3, extra];    
dr_co2_pos = [-extra, 
              dr_co2_size[Y]/2 - dr_body_size[Y]/2 + dr_side_wall_th2, 
              dr_co2_size[Z]/2 + dr_body_size[Z]/2 - 1.3];

module dcon_rail_dil_holder()
{
                
//render(convexity = 10)
rotate([0, -90, 0])
difference() {

  //-- Part main body
  cube(dr_body_size, center=true);

  //-- Substract the inner part
  translate([dr_side_wall_th,
             0,
             dr_inner_size[Z]/2 - dr_body_size[Z]/2 + dr_bottom_th])
  rotate([0, 90, 0])                 
  rotate([0, 0, 90])
  translate([-dr_inner_size[Y]/2, -dr_inner_size[Z]/2, 0])
  linear_extrude(height = dr_body_size[X], center = true)
  polygon( [ [dr_step, 0],                //-- P0
             [dr_step,dr_h1],             //-- P1
             [0, dr_h1],                  //-- P2
             [0, dr_h1 + dr_h2 + extra],  //-- P3
             [dr_l3, dr_h1 + dr_h2 + extra], //-- P4
             [dr_l3, dr_h1 + dr_h2],         //-- P5
             [dr_step + dr_l1 + dr_l2, dr_step + dr_h3],   //-- P6
             [dr_step + dr_l1 + dr_l2, dr_step],           //-- P7
             [dr_step + dr_l1, dr_step],                   //-- P8
             [dr_step + dr_l1, 0],                         //-- P9
           ],
           [ [0,1,2,3,4,5,6,7,8,9] ]);
           
           
   //-- Substract the left side
   color("green")
   translate(dr_co1_pos)
   cube(dr_co1_size, center = true);
   
   //-- Substract the left-top-part
   color("green")
   translate(dr_co2_pos)
   cube(dr_co2_size, center=true);
   
   translate(drill_offset) { 
  
    //-- Dil rail drills 
    translate([drill_lx/2, 0, 0])
    cylinder(r = drill/2, h = dr_body_size[Z]+extra, center = true);

    translate([-drill_lx/2, 0, 0])
    cylinder(r = drill/2, h = dr_body_size[Z]+extra, center = true);
 
    translate([0, -drill_ly, 0])
    cylinder(r = drill/2, h = dr_body_size[Z]+extra, center = true); 
    
  }  
}
}


//------------------------- Part 3:  Top Lid -------------------------------

lid_inner_h = 7.0;
lid_bottom_th = 2; //bottom_th;
lid_size = [box_size[X], box_size[Y], lid_inner_h + lid_bottom_th];
lid_wall_th = side_wall_th;

conn_ly = 7.5;

lid_co1_size = [lid_size[X]+extra, top_wall_th + conn_ly + extra, lid_size[Z] ];
lid_co1_pos = [0, -lid_co1_size[Y]/2 - lid_size[Y]/2+lid_co1_size[Y] - extra,3];

lid_inner_size = [lid_size[X]-2*lid_wall_th, 
                  lid_size[Y] - 2*(top_wall_th + conn_ly) - 2*lid_wall_th-1, 
                  lid_inner_h + extra];

//-- Connectors cutout
lid_co2_size = [lid_inner_size[X], 9, lid_size[Z]+extra];
lid_co2_pos = [0, -lid_co2_size[Y]/2 - lid_inner_size[Y]/2 - lid_wall_th, 0];

//-- Reles cutout
lid_co3_size = [22, lid_wall_th + extra, lid_size[Z]];
lid_co3_pos = [lid_size[X]/2 - lid_co3_size[X]/2 - lid_wall_th - 5,
               lid_co3_size[Y]/2 - lid_inner_size[Y]/2 - lid_wall_th - 0.2,
               -lid_bottom_th-0.2];
               
//-- USB connector cutout
lid_co4_size = [12.5, 11.5, lid_size[Z] + extra];
lid_co4_pos = [-lid_co4_size[X]/2 + lid_inner_size[X]/2 - 15.3,
               -lid_co4_size[Y]/2 + lid_inner_size[Y]/2 + lid_wall_th - 14.3,
               0];

//-- Lateral connector walls
lid_con_wall_size = [lid_wall_th, con_ly-0.4, 4.6];
lid_con_wall_pos = [-lid_size[X]/2+lid_con_wall_size[X]/2,
                    0,
                    lid_con_wall_size[Z]/2 + lid_size[Z]/2];
                    

module dcon_lid()
{
                  
//-- Lid main body
rotate([0, 180, 0])  //-- For making it pintable
difference() {

  //-- Main Body
  bcube(lid_size, cr = cr, cres = cres);

  *color("green")
  translate(lid_co1_pos)
  cube(lid_co1_size, center=true);

  *color("green")
  translate([lid_co1_pos[X], -lid_co1_pos[Y], lid_co1_pos[Z]])
  cube(lid_co1_size, center=true);
  
  //-- Inner room
  color("green")
  translate([0,0, -lid_inner_size[Z]/2 + lid_size[Z]/2 - lid_bottom_th])
    cube(lid_inner_size, center=true);
    
  translate(lid_co2_pos)
    cube(lid_co2_size, center = true);

  translate([lid_co2_pos[X], -lid_co2_pos[Y], lid_co2_pos[Z]])
    cube(lid_co2_size, center = true);
    
  //-- Rele cutout
  translate(lid_co3_pos)
  cube(lid_co3_size, center = true);
  
  translate(lid_co4_pos)
  cube(lid_co4_size, center = true);
  
  //-- Top and bottom side drills
  translate([dx, dy, 0])
  cylinder(r = drill2/2, h = lid_size[Z]+extra, center = true);
  
  translate([-dx, dy, 0])
  cylinder(r = drill2/2, h = lid_size[Z]+extra, center = true);
  
  translate([-dx, -dy, 0])
  cylinder(r = drill2/2, h = lid_size[Z]+extra, center = true);
  
  translate([dx, -dy, 0])
  cylinder(r = drill2/2, h = lid_size[Z]+extra, center = true);

}

//-- lateral connector walls
translate(lid_con_wall_pos)
  cube(lid_con_wall_size, center=true);               

translate([-lid_con_wall_pos[X], lid_con_wall_pos[Y], lid_con_wall_pos[Z]])
  cube(lid_con_wall_size, center=true);   
}


//---------------------------------------------------------------
//--                             MAIN 
//--------------------------------------------------------------

//-- Uncomment the part you want to view

//-- Main part
dcon_box();

//-- Rail dil holder
//dcon_rail_dil_holder();

//-- Lid
//dcon_lid();


