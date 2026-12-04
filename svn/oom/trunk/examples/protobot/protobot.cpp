/**********************************************************************
 *
 * This code is part of the OOML project
 * Authors: Alberto Valero-Gomez, Nieves Cubo, Mario Almagro
 *
 * OOML is licenced under the Common Creative License,
 * Attribution-ShareAlike 3.0
 *
 * You are free:
 *   - to Share - to copy, distribute and transmit the work
 *   - to Remix - to adapt the work
 *
 * Under the following conditions:
 *   - Attribution. You must attribute the work in the manner specified
 *     by the author or licensor (but not in any way that suggests that
 *     they endorse you or your use of the work).
 *   - Share Alike. If you alter, transform, or build upon this work,
 *     you may distribute the resulting work only under the same or
 *     similar license to this one.
 *
 * Any of the above conditions can be waived if you get permission
 * from the copyright holder.  Nothing in this license impairs or
 * restricts the author's moral rights.
 *
 * It is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE.
 **********************************************************************/



#include <components/Cube.h>
#include <components/Cylinder.h>
#include <core/IndentWriter.h>
#include <core/Difference.h>
#include <core/Union.h>
#include <core/Intersection.h>
#include <components/RoundedTablet.h>
#include <components/Toroid.h>
#include <parts/FutabaS3003.h>
#include <parts/BatteryHolder.h>
#include <parts/ArduinoUNO.h>
#include <parts/NineVoltBattery.h>
#include <parts/ServoWheel.h>
#include <parts/BallWheelHolder.h>
#include "front_us.h"
//#include "front_ir_2xus.h"
#include "front_usir.h"

#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char **argv)
{

///////////////////////////////////////////////////////////////
//****************    PROTOBOT BODY   ***********************/
///////////////////////////////////////////////////////////////

//ARDUINO UNO

	 // Use ArduinoUNO part.
     Component arduino = ArduinoUNO(true,10);
     Component arduino_board = ArduinoUNO::getBoard(2,10,true,true);
	 arduino.rotate(0,180,90).translate(53.5,77,0);
     arduino_board.rotate(0,180,90).translate(53.5,7,0);


//MAIN BODY

	 // Use the difference between body and body_hole.
	 Component body = RoundedTablet(54.5,98,22.5,10,true,true,true,true,100,false);
	 Component body_hole = RoundedTablet(44.5,88,30,6,true,true,true,true,100,false);
	 body_hole.translate(5,5,3);

         // Arduino needs to extend the main body for the two upper holes. This is achieved by using two cylinders.
	 Component ardu_support1 = Cylinder(5,3,50,false).translate(2.5,61.5,0)
				+ Cylinder(3.5,6,50,false).translate(2.5,61.5,0);
	 Component ardu_support2 = Cylinder(5,3,50,false).translate(51,62.5,0)
				+Cylinder(3.5,6,50,false).translate(51,62.5,0);

	 Component ardu_support = ardu_support1 + ardu_support2;



	 // In order to save material and time, some parts are removed from our base.
	 Component removedPart1 = RoundedTablet(15,6,6,3,true,true,true,true,6,false).translate(22.2,5,0);
	 Component removedPart2 = RoundedTablet(44.5,51,6,6,true,true,true,true,100,false).translate(5,15,0);
	 Component removedPart3 = RoundedTablet(44.5,20,6,6,true,true,true,true,100,false).translate(5,70,0);
	 Component removedParts = removedPart1 + removedPart2 + removedPart3 ;

	 Component body_front_hole = RoundedTablet(37.5,44.5,10,6,true,true,true,true,100,false).rotate(90,0,0).translate(8.5,6,6);

	 // Protoboard will be above arduino, and it's linked to our design through that hole and one groove.
	 Component proto_hole = Cylinder(1.5,5,10,false).translate(27.25,98,-1);

	 //SERVOS
	 // Use FutabaS3003 part.
	 Component l_servo = FutabaS3003(true,false);
	 l_servo.rotate(0,-90,0);

	 // Create a mirrored copy FutabaS3003 in x direction.
	 Component r_servo = l_servo.mirroredCopy(1,0,0);
	 r_servo.translate(1,0,0);

	 // Translate both servos.
	 Component servos = l_servo + r_servo;
	 servos.translate(26.75,17,3);


//FREE WHEEL

	 // Create the part which contains a marble.
	 Component free_wheel = BallWheelHolder::create(38.5);
	 Component ball = BallWheelHolder(38.5).getBall();
	 free_wheel.translate(27.25,98,0);
	 ball.translate(27.25,98,0);
	 Component wheel_hole = Cylinder(7,40,65,false).translate(27.25,98,6);
	 Component wheel_nut = Cylinder(3.6,3.1,6,false).translate(27.25,98,3);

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
	 Component wall = Cube(54.5,5,22.5,false);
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
				 - wheel_hole
				 - wheel_nut
				 - arduino
				 - servos
				 - battery_hole.translate(-1,0,0)
				 ;


	 ///////////////////////////////////////////////////////////////
	 //****************    PROTOBOT WHEELS ***********************/
	 ///////////////////////////////////////////////////////////////

	 Component wheel = ServoWheel(28,4.2,6,10.7,2);
	 Component oring = Toroid(28,1.3).translate(0,0,3);

	 Component servo_wheel_hole = Cylinder(22,6.2,100,false)
				- Cylinder(12,6.3,100,false);
	 servo_wheel_hole.translate(0,0,-0.1);

	 Component radius1 = Cube(15,8,3,true);
	 radius1.translate(18.5,0,1.5);
	 Component radius2 = Cube(15,3,6,true);
	 radius2.translate(18.5,0,3);

	 Component one_radius = radius1 + radius2;

	 Component radius = Union::create();


	 for (int i=0;i<3;i++){
		  radius = radius + one_radius.rotatedCopy(0,0,120*i);
	 }


	  wheel = wheel - oring - servo_wheel_hole + radius;


	  ///////////////////////////////////////////////////////////////
	  //****************    PROTOBOARD ***********************/
	  ///////////////////////////////////////////////////////////////

	  Component protoboard = Cube(50,75,10)
				 .translate(27,71,-42);

	 ///////////////////////////////////////////////////////////////
	 //****************    PROTOBOT SPACERS ***********************/
	 ///////////////////////////////////////////////////////////////

     Component small_spacer = Cylinder(5,17,30,false)
					 - Cylinder(2,27,30,false).translate(0,0,-1);

     Component medium_spacer = Cylinder(5,20,30,false)
				 - Cylinder(2,27,30,false).translate(0,0,-1);

	 Component big_spacer = Cylinder(7,3,100,false)
                + Cylinder(5,25,30,false)
                + Cylinder(5,10,12,100,false).translate(0,0,24.9)
					 - Cylinder(1.5,50,30,false).translate(0,0,-1);

     /*
	 Component spacers = Union::create();


	 for (int i=0;i<3;i++){
		  spacers = spacers + small_spacer.translatedCopy(0,13*i,0);


     }

	 spacers.translate(25,-10,0);
	 spacers = spacers + big_spacer;
        */

	 //*************************************************************//
	 //***************** US IR Sensor Plugin ************************/
	 //*************************************************************//

     Component front_sensor_plugin = FrontUSIR();
     front_sensor_plugin.rotate(180,0,180);
     front_sensor_plugin.translate(26.75,-3,0);

     Component front_ir = FrontUSIR().getIRSensor();
     Component usFront = FrontUSIR().getLeftUSSensor() + FrontUSIR().getRightUSSensor();
     Component usBack = getBackUS();
     usBack.translate(27.25,109,-13);
     Component sensors = front_ir + usFront;
	 sensors.rotate(180,0,180);
	 sensors.translate(26.75,-3,0);
     //sensors = sensors + usBack;

     Component back_sensor_plugin = back_us();



	 //GENERATE OPENSCAD CODE

	 //Output file which contains the OpenSCAD code.
	 ofstream os;

	 IndentWriter protobot_writer;
	 IndentWriter wheel_writer;
	 IndentWriter spacer_writer;
	 IndentWriter usirplugin_writer;
	 IndentWriter view_body_writer;
	 IndentWriter arduino_writer;
	 IndentWriter sensors_writer;
	 IndentWriter ball_writer;
	 IndentWriter servos_writer;
	 IndentWriter battery_writer;
	 IndentWriter protoboard_writer;
	 IndentWriter oring_writer;
	 
	 //ProtoBot View All
	 os.open("protobot_body.scad");
	 if(os.is_open()){
        view_body_writer << body
                         << wheel.rotate(0,90,0).translate(64,27,13)
                         << wheel.mirroredCopy(0,0,1).rotate(0,90,0).translate(-10,27,13)
                         << big_spacer.rotate(0,180,0).translate(27.25,98,0)
                         << medium_spacer.rotate(0,180,0).translate(52,62,0)
                         << small_spacer.rotatedCopy(0,180,0).translate(46,10,-3)
                         << small_spacer.rotatedCopy(0,180,0).translate(18,10,-3)
                         << front_sensor_plugin
                         //<< back_sensor_plugin.translate(27.25,109,-13)
                            ;

		  os << view_body_writer;
		  os.close();
	 }else{
		  cerr << "Error opening protobot_view.scad file";
	 }

	 
	 os.open("oring.scad");
	 if(os.is_open()){
		 oring_writer << oring.rotate(0,90,0).translate(64,27,13)
							<< oring.mirroredCopy(0,0,1).rotate(0,90,0).translate(-10,27,13);
		 os << oring_writer;
		 os.close();
	 }else{
		 cerr << "Error opening oring.scad file";
	 }


	 os.open("sensors.scad");
	 if(os.is_open()){
		 sensors_writer << sensors;
		 os << sensors_writer;
		 os.close();
	 }else{
		 cerr << "Error opening protobot_view.scad file";
	 }

	 os.open("arduino.scad");
	 if(os.is_open()){
		 arduino_writer << arduino.translatedCopy(0,0,-20);
		 os << arduino_writer;
		 os.close();
	 }else{
		 cerr << "Error opening arduino.scad file";
	 }

	 os.open("ball.scad");
	 if(os.is_open()){
		 ball_writer << ball;
		 os << ball_writer;
		 os.close();
	 }else{
		 cerr << "Error opening ball.scad file";
	 }

	 os.open("servos.scad");
	 if(os.is_open()){
		 servos_writer << servos;
		 os << servos_writer;
		 os.close();
	 }else{
		 cerr << "Error opening servos.scad file";
	 }

	 os.open("battery.scad");
	 if(os.is_open()){
		 battery_writer << battery << battery.rotatedCopy(90,0,0).translate(-3,95,-88);
		 os << battery_writer;
		 os.close();
	 }else{
		 cerr << "Error opening battery.scad file";
	 }

	os.open("protoboard.scad");
	 if(os.is_open()){
		 protoboard_writer << protoboard;
		 os << protoboard_writer;
		 os.close();
	 }else{
		 cerr << "Error opening protoboard.scad file";
	 }
	 


	 //Protobot Body
	 os.open("protobot.scad");
	 if (os.is_open()){
		  protobot_writer << body;
		  os << protobot_writer;
		  os.close();
	 }else{
		  cerr << "Error opening protobot.scad file";
	 }

	 //ProtoBot Wheel
	 os.open("wheel.scad");
	 if(os.is_open()){
		  wheel_writer << wheel;
		  os << wheel_writer;
		  os.close();
	 }else{
		  cerr << "Error opening wheel.scad file";
	 }

{
	 //ProtoBot US_IR Plugin
     os.open("front_sensor_plugin.scad");
	 if(os.is_open()){
          usirplugin_writer << front_sensor_plugin;
		  os << usirplugin_writer;
		  os.close();
	 }else{
          cerr << "Error opening front_sensor_plugin.scad file";
	 }
}




     /* //ProtoBot Spacers
	 os.open("spacers.scad");
	 if(os){
		  spacer_writer << spacers;
		  os << spacer_writer;
		  os.close();
	 }else{
		  cerr << "Error opening spacers.scad file";
     }*/

     {
         IndentWriter writer;
         writer << FrontUSIR();
         ofstream os("front_sensor_plugin.scad");
         os << writer;
         os.close();
     }

     {
         IndentWriter writer;
         writer << back_us();
         ofstream os("back_sensor_plugin.scad");
         os << writer;
         os.close();
     }

}

