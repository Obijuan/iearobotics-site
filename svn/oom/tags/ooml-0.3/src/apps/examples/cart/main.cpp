#include "oom.h"
#include "parts/ServoWheel.h"
#include "parts/SimpleWheel.h"

int main()
{
	Scenario cart;

	// Cart Body
	Obj cartBody = Cube(20,60,40);
	Obj rear_axe = Cube(18,6,8);

	cart.add_object("cart body", cartBody);
	cart.add_object("rear axe",rear_axe.translate(-9,32.5,0));

	//Servo Wheel
	ServoWheel wheel(25,2,4,10,1.4);
	SimpleWheel mini_wheel(7,1,4);

	Obj left_wheel = wheel.translate(0,0,-24);
	Obj right_wheel = wheel.translate(0,0,24);
	Obj rear_wheel = mini_wheel.translate( -25 + 7 , 35 , 0);

	cart.add_object("left wheel", left_wheel);
	cart.add_object("right wheel", right_wheel);
	cart.add_object("rear wheel", rear_wheel);

	cart.gen_scad();

	return 0;
}






