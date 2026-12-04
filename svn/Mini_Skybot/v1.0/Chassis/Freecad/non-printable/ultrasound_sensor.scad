sensor_diameter=15;
sensor_height=12;

union() {
  cylinder(r=sensor_diameter/2, h=sensor_height, center=true);
  translate([0,0,-sensor_height/2])
  cube([25,20,1.5],center=true);
}