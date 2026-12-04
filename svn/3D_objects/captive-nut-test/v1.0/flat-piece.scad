//-- Flat piece with an embedded nut
//-- Just for testing pourposes
//-- (c) 2010 Juan Gonzalez-Gomez (Obijuan)
//-- GPL License

//-- Parameters

//-- Piece
thickness = 3.5;
long = 15;
wide = 15;

//-- Nut
nut_h = 2.5;
nut_radius = 6.4/2;
nut_drill = 3.1;

//-- Create the piece
difference() {
  translate([0,0,-thickness/2])
    cube([long,wide,thickness],center=true);
  cylinder(center=true,h=20, r=nut_drill/2, $fn=50);
  translate([0,0,-nut_h])
    cylinder(h=10, r=nut_radius, $fn=6);
}



