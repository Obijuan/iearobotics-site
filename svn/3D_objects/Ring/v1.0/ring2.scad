diameter=20;
thick=2.5;
height=4;

 rotate_extrude(convexity = 10, $fn=100)
 translate([diameter/2,0,0])
 square(size=[thick,height]);
  
  