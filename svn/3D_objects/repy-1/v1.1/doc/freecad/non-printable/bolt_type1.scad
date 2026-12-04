drill=3;
length=6;
head_thickness=1.5;
head_diameter=6;


union() {
  translate([0,0,-length/2-head_thickness/2])
  cylinder(h=length, r=drill/2,center=true, $fn=20);

  difference() {
    cylinder(h=head_thickness, r2=head_diameter/2,  r1=drill/2, $fn=20, center=true);

     translate([0,0,5])
        cube([head_diameter+2, 1,10],center=true);
  }
}
