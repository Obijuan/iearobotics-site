#include <components/Cube.h>
#include <components/Cylinder.h>
#include <core/IndentWriter.h>
#include <core/Difference.h>
#include <core/Union.h>
#include <core/Intersection.h>
#include <components/RoundedTablet.h>
#include <parts/FutabaS3003.h>
#include <parts/ArduinoUNO.h>
#include <parts/NineVoltBattery.h>
#include <parts/ServoWheel.h>
#include <parts/BallWheelHolder.h>

#include <parts/BatteryHolder.h>

#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char **argv)
{
	 IndentWriter writer;

	 //Output file which contains the OpenSCAD code.
	 ofstream os("masterbot.scad");

//ARDUINO UNO

	 // Use ArduinoUNO part.
	 Component arduino = ArduinoUNO(true,10);
	 arduino.rotate(0,180,90).translate(53.5,77,0);

//MAIN BODY

	 // Use the difference between body and body_hole.
	 Component body = RoundedTablet(54.5,98,22.5,10,true,true,true,true,100,false);
	 Component body_hole = RoundedTablet(44.5,88,30,6,true,true,true,true,100,false);
	 body_hole.translate(5,5,3);

         // Arduino needs to extend the main body for the two upper holes. This is achieved by using two cylinders.
	 Component ardu_support1 = Cylinder::create(5,3,50,false).translate(2.5,61.5,0)
				+ Cylinder::create(3.5,6,50,false).translate(2.5,61.5,0);
	 Component ardu_support2 = Cylinder::create(5,3,50,false).translate(51,62.5,0)
				+Cylinder::create(3.5,6,50,false).translate(51,62.5,0);

	 Component ardu_support = ardu_support1 + ardu_support2;



	 // In order to save material and time, some parts are removed from our base.
	 Component removedPart1 = RoundedTablet(15,6,6,3,true,true,true,true,6,false).translate(22.2,5,0);
	 Component removedPart2 = RoundedTablet(44.5,51,6,6,true,true,true,true,100,false).translate(5,15,0);
	 Component removedPart3 = RoundedTablet(44.5,20,6,6,true,true,true,true,100,false).translate(5,70,0);
	 Component removedParts = removedPart1 + removedPart2 + removedPart3 ;

	 Component body_front_hole = RoundedTablet(37.5,44.5,10,6,true,true,true,true,100,false).rotate(90,0,0).translate(8.5,6,6);

         // Protoboard will be above arduino, and it's linked to our design through that hole and one groove.
         Component proto_hole = Cylinder::create(1.5,5,10,false).translate(27.25,98,-1);

//SERVOS

	 // Use FutabaS3003 part.
	 Component l_servo = FutabaS3003();
	 l_servo.rotate(0,-90,0);

	 // Create a mirrored copy FutabaS3003 in x direction.
	 Component r_servo = l_servo.mirroredCopy(1,0,0);
	 r_servo.translate(1,0,0);

	 // Translate both servos.
	 Component servos = l_servo + r_servo;
	 servos.translate(26.75,17,3);

         // Nut holes. To remove nut holes comment next lines.
         Component nut = Cylinder::create(3.2,2.4,6,false).rotate(0,90,0);
         Component nuts = nut.translatedCopy(3,12.75,18.50) + nut.translatedCopy(3,12.75,8.50);

         nuts = nuts + nuts.translatedCopy(0,50,0);
         nuts = nuts + nuts.translatedCopy(46,0,0);

         servos=servos+nuts;


//FREE WHEEL

	 // Create the part which contains a marble.
         Component free_wheel = BallWheelHolder::create(38.5);
	 free_wheel.translate(27.25,98,0);
	 Component wheel_hole = Cylinder::create(7,40,65,false).translate(27.25,98,6);
         Component wheel_nut = Cylinder::create(3.6,3.1,6,false).translate(27.25,98,3);

//SERVO WHEEL

	 // Use ServoWheel part. (Optional)
         Component wheel = SimpleWheel(28,3,2);
         wheel.rotate(0,90,0);
         wheel.translate(71,52.75,13.25);

	 // Create a mirrored copy wheel in x direction.
         Component wheels = wheel + wheel.mirroredCopy(1,0,0).translatedCopy(55,0,0);

//GROUND

         Component ground = Cube::create(200,200,2,true);
         ground.translate(20,50,42.35);

//BATTERY SUPPORT

	 double sz = 45.30;
	 double connector_r = 5;
	 double connector_lenght = 3.20;
	 double connect_width = 22;

         // Use NineVoltBattery part.
	 Component battery = NineVoltBattery();
	 Component connector_hole = RoundedTablet(connect_width+1 , 2*connector_r+1 , 20 , 2*connector_r+1);
	 connector_hole.translate( 0 , 0 , sz/2 + connector_lenght/2);

	 Component battery_hole = battery+connector_hole;

	 battery.rotate(0,90,0);
	 battery.translate(28.25,79.5,16);
	 battery_hole.rotate(0,90,0);
	 battery_hole.translate(28.25,79,16);

	 // Build a wall to hold the battery.
	 Component wall = Cube::create(54.5,5,22.5,false);
	 Component wall_hole = RoundedTablet(33.5,44.5,10,6,true,true,true,true,100,false).rotate(90,0,0).translate(10.5,6,3);
	 wall = wall - wall_hole;
	 wall.translate(0,65.5,0);

// FULL ROBOT

         // body is made up by a support, the removed parts, the protoboard's hole, the arduino's support and the groove for the protoboard.
	 body = body
				- body_hole
				- body_front_hole
				- removedParts
				+ ardu_support
				+ free_wheel
				+ wall
				- proto_hole
				- servos
				- battery_hole.translate(-1,0,0)
				- wheel_hole
				- wheel_nut
                                - arduino;


         //EXTRA NOT TO PRINT
         // To show other elements uncomment next lines.
         writer <<  battery.translate(-2,0,0);
         //writer << ground;
         writer << wheels;
         writer << arduino;

	 // Generate the OpenSCAD code.
	 writer << body;


	 os << writer;
	 os.close();
}
