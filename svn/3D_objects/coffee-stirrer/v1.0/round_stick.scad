module round_stick(thick=2, length=80, width=10)
{
  union() {

  cube([length-width,width,thick],center=true);

  translate([length/2-width/2,0,0])
    cylinder(h=thick, r=width/2, center=true, $fn=50);

  translate([-length/2+width/2,0,0])
    cylinder(h=thick, r=width/2, center=true, $fn=50);

  }
}

//-- Test
round_stick();


