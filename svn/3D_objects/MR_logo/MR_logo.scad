//-- MR group logo
//-- (c) 2010 Jon Goitia
//-- Some modifications by Juan Gonzalez (obijuan)
//-- to make it fully printable


// // HalfTorus

module HalfTorus(radius, thickness, $fn=50){
  difference(){
    rotate_extrude()
      translate ([radius,0,0])
      circle (r=thickness);

    translate ([-40,-40,-20])
    cube(size=[200,80,20]);
  }
}

// // R

module R (scale, xpos, ypos, zpos){

  translate([xpos, ypos, zpos]){

  union(){

    // Tall part
    cube(size=[5,5,30]*scale);

    // Small pieces connecting the round part to the tall part
    translate([0,5,10]*scale)
    cube(size=[5,2.1,5]*scale);
    

    translate ([0,5,25]*scale){
      cube(size=[5,2.2,5]*scale);
    }

    // Round part of the "R"
    translate ([2.5, 7,20]*scale){
      difference(){
        rotate(a=90, v=[0,1,0]*scale)
        difference(){
          cylinder (h=5*scale, r=10*scale, $fn=100, center=true);
          cylinder (h=20*scale, r=5*scale, $fn=100, center=true);
        }

        translate([-10,-20,-10]*scale){
          cube (size=[15,20,30]*scale);
        }
      }
    }

    // Leg
    difference(){

      translate([0,15,0]*scale)
       rotate(a=40, v=[1,0,0]*scale)
        translate([0,0,-5]*scale)
         cube(size=[5,5,20]*scale);

      translate([0,0,-20]*scale)
        cube (size=[20, 60, 20]*scale);
    }

   } //-- Union
  }
}



// // M

module M (scale1, xpos1, ypos1, zpos1){

  translate([xpos1, ypos1, zpos1]){


    union(){

      cube(size=[5,5,30]*scale1);

      translate ([0, 20, 0]*scale1)
      cube(size=[5,5,30]*scale1);

      // "V" part

      difference(){

        translate([0,12.5,16]*scale1)
        rotate(a=45, v=[1,0,0]*scale1)
        union(){
          cube(size=[5,5,20]*scale1);
          cube(size=[5,20,5]*scale1);
        }


        union(){
          translate([0,-5,0]*scale1)
          cube(size=[20, 10, 80]*scale1, center=true);

          translate([0,30,0]*scale1)
          cube(size=[20, 10, 80]*scale1, center=true);

           translate([-10, 0, 30]*scale1)
           cube(size=[20, 25, 10]*scale1);
        }
      }
    }
   }
}
//-- Scale factor
f=0.6;
scale([f,f,f])
rotate(a=-90, v=[0,1,0])
union(){
  rotate(a=90, v=[0,1,0])
  HalfTorus(30,4);
  R(1.2, 0, 2, -12);
  M(1.2,0,-25,-17);
}




