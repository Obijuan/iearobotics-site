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

#include <parts/BatteryHolder.h>

#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char **argv)
{
	 IndentWriter writer;

         //Output file which contains the OpenSCAD code.
	 ofstream os("protobot_min.scad");

//ARDUINO UNO
         // Use ArduinoUNO part without a bolt.
			Component arduino = ArduinoUNO(true,10) - Cube::create(10,5,10,false).translate(10,0,-10);
	 arduino.rotate(0,180,90).translate(53.5,90,0);

//MAIN BODY
         // Use the difference between body and body_hole.
	 Component body = RoundedTablet(54.5,98,22.5,10,true,true,true,true,100,false);
	 Component body_hole = RoundedTablet(44.5,88,30,6,true,true,true,true,100,false);
         body_hole.translate(5,5,3.3);

         // Arduino needs extend the main body for the two upper holes. This is achieved by using two cylinders.
			Component ardu_support = Cylinder::create(5,3.3,100,false).translate(2.5,74.5,0);

         // Protoboard will be above arduino, and it's linked to our design through that hole and one groove.
			Component proto_hole = Cylinder::create(1.5,5,20,false).translate(27.25,14.8,0);

         // In order to save material and time, some parts are removed from our base.
         Component removedPart1 = RoundedTablet(18,14,6,6,true,true,true,true,100,false).translate(5,5,0);
         Component removedPart2 = RoundedTablet(44.5,36,6,6,true,true,true,true,100,false).translate(5,30,0);
         Component removedPart3 = RoundedTablet(44.5,23,6,6,true,true,true,true,100,false).translate(5,70,0);
			Component removedPart4 = Cylinder::create(7,39.7,100,false).translate(27.25,98,2);
         Component removedParts = removedPart1 + removedPart1.translatedCopy(26.5,0,0) + removedPart2 + removedPart3 + removedPart4;

         Component body_front_hole = RoundedTablet(37.5,44.5,10,6,true,true,true,true,100,false).rotate(90,0,0).translate(8.5,6,6);

         // body is made up from a support, the removed parts, the protoboard's hole, the arduino's support and the groove for the protoboard.
         body = body - body_hole - body_front_hole - removedParts - proto_hole + ardu_support;

//SERVOS
         // Use FutabaS3003 part.
	 Component l_servo = FutabaS3003();
	 l_servo.rotate(0,-90,0);

         // Create a mirrored copy FutabaS3003 in x direction.
	 Component r_servo = l_servo.mirroredCopy(1,0,0);
	 r_servo.translate(1,0,0);

         // Translate both servos.
	 Component servos = l_servo + r_servo;
         servos.translate(26.75,17,3.3);

         // Nut holes.
			Component nut = Cylinder::create(3.35,2.4,6,false).rotate(0,90,0);
         Component nuts = nut.translatedCopy(3,12.75,18.50)
                          + nut.translatedCopy(3,12.75,8.50);

         nuts = nuts + nuts.translatedCopy(0,50,0);
         nuts = nuts + nuts.translatedCopy(46,0,0);

         servos = servos + nuts;


//FREE WHEEL
         // Create the part which contains a marble.
			Component freewheel_head = Cylinder::create(11,12,100,false).translate(0,0,2)
										  - Cylinder::create(7.90,15,100,false).translate(0,0,4)
										  - Cylinder::create(7.50,4,100,false).translate(0,0,5)
										  - Cube::create(5,30,20).translate(0,0,14)
                                - RoundedTablet(9,28,5.5,10,true,true,true,true,100,false).translate(-4.5,-15,9.5);

         freewheel_head.translate(0,0,31.7);

         // Add a hollow cylinder like support.
			Component freewheel_support = Cylinder::create(11,33.7,100,false) - Cylinder::create(7,39.7,100,false).translate(0,0,2);

	 Component free_wheel = freewheel_head + freewheel_support;
	 free_wheel.translate(27.25,98,0);

//SERVO WHEEL
         // Use ServoWheel part. (Optional)
         Component wheels = ServoWheel(25,4,6,10.5,2).rotate(0,90,0).translate(-15,30,13.25);

         // Create a mirrored copy wheel in x direction.
         wheels = wheels + wheels.mirroredCopy(1,0,0).translatedCopy(55,0,0);

//BATTERY SUPPORT
         // Use NineVoltBattery part.
	 Component battery = NineVoltBattery();
	 battery.rotate(0,90,0);
         battery.translate(28.25,78,16.3);

         // Use an extensive battery in order to create a gap to introduce it.
         Component battery_hole = battery.scaledCopy(1.5,1.02,1.01);

			Component outgoing = Cube::create(3,17,7,false).translate(-3,0,-7)
										+ Cylinder::create(3,17,100,false).rotate(-90,0,0)
										- Cube::create(3,17,7,false).translate(0,0,-7)
										- Cylinder::create(3,18,100,false).rotate(-90,0,0).translate(3,0,-1.5);
         outgoing.translate(5,72,29);

         // Build a wall to hold the battery.
	 Component wall = Cube::create(54.5,5,22.5,false);
         Component wall_hole = RoundedTablet(33.5,44.5,10,6,true,true,true,true,100,false).rotate(90,0,0).translate(10.5,6,3.3);
	 wall = wall - wall_hole;
	 wall.translate(0,65.5,0);

// FULL ROBOT
         // Attach the rest of parts.
         body = body + outgoing +  free_wheel - servos - battery_hole + wall - arduino;

         // To show the wheels uncomment the next line.
	 //writer << wheels;
   
         // Generate the OpenSCAD code.
         writer << body;
	 os << writer;
	 os.close();
}
