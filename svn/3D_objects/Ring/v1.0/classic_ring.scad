big_diameter=20;
small_diameter=3;

difference() {
  rotate_extrude(convexity = 10, $fn=100)
    translate([big_diameter/2,0,0])
    circle(r=small_diameter/2, $fn=50);

  cylinder(r=big_diameter/2, h=20,center=true, $fn=100);

}