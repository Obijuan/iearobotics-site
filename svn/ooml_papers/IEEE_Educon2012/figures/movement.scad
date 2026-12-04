color([1,0,0]){


rotate([90,0,0])
  cylinder(r=0.5,h=10, $fn=30);

translate([0,-10,0])
rotate([90,0,0])
    cylinder(r1=1, r2=0, h=3, $fn=30);
}


cube([10,5,7], center=true);

translate([0,0,15])
rotate([45,0,0]){
color([0,1,0]){


rotate([90,0,0])
  cylinder(r=0.5,h=10, $fn=30);

translate([0,-10,0])
rotate([90,0,0])
    cylinder(r1=1, r2=0, h=3, $fn=30);
}


cube([10,5,7], center=true);

}