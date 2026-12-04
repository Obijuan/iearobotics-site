//-----------------------------------------------------------------------------------------
//-- Another Pen-drive holder, by Juan Gonzalez Gomez (Obijuan)
//-- It is a derived design of the USB memory stick holder by jpcw
//-- http://www.thingiverse.com/thing:9344
//-- (c) Jan 2012.
//-- GPL license
//-------------------------------------------------------------------------------------------
include <roundbox.scad>

module pen_drive_holder(slots=3)
{
  //-- USB slots dimensions
  usb_lx = 5.1;
  usb_ly = 13;
  
  //-- Distance between slots
  usb_dist = 10;

  //-- pen_drive_holder dimensions:
  ly = 22;  //-- width
  lz = 13; //-- total heigth
  lx = slots * (usb_dist + usb_lx);

  //-- Center the object
  translate([-lx/2,0,lz/2])

    difference() {

       //-- main body
       translate([lx/2,0,0])
         roundedBox([lx, ly, lz], 4, true);

      //-- Slots!
       for (s = [0:slots-1]) { 
         color ([1,0,0])
            translate([usb_dist/2 + usb_lx/2 + (usb_dist+usb_lx)*s,0, 3])
              cube([usb_lx, usb_ly, lz],center=true);
      }
   }

}


  //-- Generate a pen_drive holder with 4 slots
  pen_drive_holder(slots=4);