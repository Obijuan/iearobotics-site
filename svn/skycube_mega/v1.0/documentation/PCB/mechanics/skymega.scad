//-- OPENSCAD model of the skymega PCB
//-- It includes the skymega shape and the 
//-- drills for screwing the board to another part

linear_extrude(height=2, $fn=30)
       import(file="skymega.dxf");

