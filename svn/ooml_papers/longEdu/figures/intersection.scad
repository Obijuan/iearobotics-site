

cylinder(r=5,h=20, $fn=50);

color([1,0,0])
rotate([45,0,0])
cube([10,15,5]);

translate([20,0,0]){
 union(){
    cylinder(r=5,h=20, $fn=50);
    rotate([45,0,0])
    cube([10,15,5]);
  }
}

translate([-20,0,0]){
 difference(){
    cylinder(r=5,h=20, $fn=50);
    color([1,0,0])
    rotate([45,0,0])
    cube([10,15,5]);
  }
}


translate([0,0,-20]){
 intersection(){
    cylinder(r=5,h=20, $fn=50);
    color([1,0,0])
    rotate([45,0,0])
    cube([10,15,5]);
  }
}