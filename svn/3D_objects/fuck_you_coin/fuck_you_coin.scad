//----------------------------------------------------------
//-- fuck you coin
//-- La moneda "Que te den"
//-- (c) Juan Gonzalez Gomez (Obijuan)
//-- 21/Enero/2012
//-----------------------------------------------------------
//--  Are you fed up of someone? Do you want to
//-- express your anger or indignation? Do not worry!
//-- Here you are the solution: the "fuck-you" coin!
//-------------------------------------------------------------------


//-- A hand saying "fuck you"
module hand(height=3)
{

  translate([-15,-26,0])
  union() {
    linear_extrude(height=height)
         import(file="fuck_you.dxf", layer="nail");

    difference() 
    {

    linear_extrude(height=height)
         import(file="fuck_you.dxf", layer="outer");

    translate([0,0,-1])
    linear_extrude(height=height+2)
       import(file="fuck_you.dxf", layer="inner");
    }
  }

}


//-- Build the coind
coin_z = 2;
hand_z = 3;
coin_diam = 61;

union()
{

  //-- Coin
  difference() {
    cylinder(r=coin_diam/2, h=coin_z+hand_z);
    translate([0,0, coin_z])
      cylinder(r=coin_diam/2 - 2, h=hand_z+1);
  }

  //-- Hand
  translate([0,0,coin_z])
    hand(height=3);
}
