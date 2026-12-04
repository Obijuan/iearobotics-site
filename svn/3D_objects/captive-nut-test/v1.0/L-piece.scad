//-- Flat piece with an embedded nut
//-- Just for testing pourposes
//-- (c) 2010 Juan Gonzalez-Gomez (Obijuan)
//-- GPL License

//-- Parameters

//-- Piece
thickness = 3.5;
long = 20;
wide = 15;

//-- Nut
nut_h = 2.5;
nut_radius = 6.4/2;
nut_drill = 3.1;

module embeded_nut() {
  //-- Create the piece
  difference() {
    translate([0,0,-thickness/2])
      cube([long,wide,thickness],center=true);
    cylinder(center=true,h=20, r=nut_drill/2, $fn=50);
    translate([0,0,-nut_h])
       rotate([0,0,90])
      cylinder(h=10, r=nut_radius, $fn=6);
  }
}

translate([long/6,long/6,0])
rotate([90,0,0])
union() {
  embeded_nut();

  translate([-long/2-thickness+0.01,0,long/2-thickness])
   rotate([0,-90,0])
   embeded_nut();
}