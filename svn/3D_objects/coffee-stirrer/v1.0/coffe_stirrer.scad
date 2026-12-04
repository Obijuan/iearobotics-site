use <round_stick.scad>


difference() {
  round_stick();

  round_stick(length=15,width=4, thick=20);

  translate([-15-3,0,0]) round_stick(length=15,width=4, thick=20);


  translate([15+3,0,0]) round_stick(length=15,width=4, thick=20);
}

