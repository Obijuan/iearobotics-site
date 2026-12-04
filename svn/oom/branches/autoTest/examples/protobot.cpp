#include <components/Cube.h>
#include <components/Cylinder.h>
#include <components/Sphere.h>
#include <core/IndentWriter.h>
#include <core/Difference.h>
#include <core/Union.h>
#include <core/Intersection.h>
#include <components/PolygonalPrism.h>
#include <components/RoundedTablet.h>
#include <core/Point2D.h>
#include <core/Polygon.h>

#include <parts/BatteryHolder.h>
#include <parts/ArduinoUNO.h>

#include <iostream>

int main(int argc, char **argv)
{
  IndentWriter writer;

  // ARDUINO UNO
  float height = 5;

  Polygon<Point2D> base1, base2;

  base1.addPoint(Point2D(-0.5, -0.5));
  base1.addPoint(Point2D(-0.5, 37.346));
  base1.addPoint(Point2D(69.08, 37.346));
  base1.addPoint(Point2D(69.08, 4.58));
  base1.addPoint(Point2D(65.54, 2.04));
  base1.addPoint(Point2D(65.54, -0.5));

  base2.addPoint(Point2D(-0.5, 37.346));
  base2.addPoint(Point2D(-0.5, 53.84));
  base2.addPoint(Point2D(65.016, 53.84));
  base2.addPoint(Point2D(66.54, 51.316));
  base2.addPoint(Point2D(66.54, 39.886));
  base2.addPoint(Point2D(69.08, 37.346));

  Component prism1(PolygonalPrism(base1, height).translate(0,0,-height/2));
  Component prism2(PolygonalPrism(base2, height).translate(0,0,-height/2));
  Component hole_arduino = (Cylinder::create(1.7,1.7,height*12));

  Component arduino = prism1 + prism2
		+ hole_arduino.translatedCopy(13.97,2.54,0)
    + hole_arduino.translatedCopy(15.24,50.8,0)
    + hole_arduino.translatedCopy(66.04,7.62,0)
    + hole_arduino.translatedCopy(66.04,35.56,0)
	 + Cube::create(30,11.5,14.5,false).translate(-20.85,32.5,-2.5)
	 + Cube::create(27.5,9,14.5,false).translate(-18,3.4,-2.5)
	 + Cube::create(41,4,6*height,false).translate(23.7,49.3,0)
	 + Cube::create(33,4,6*height,false).translate(31.8,0.2,0)
	 + Cube::create(36,11,10,false).translate(28,11,0)
	 + Cube::create(5,8,12.5,false).translate(63,24,0)
	 + Cube::create(8,8,6*height,false).translate(52,23,0)
	 + Cube::create(15,7,9.5,false).translate(17,1.5,0);

  // SERVO
  Component hole_servo(Cylinder::create(1.8,1.8,30.0));
  Component servo = RoundedTablet(20.5,41.5,36.6,1,true,true,true,true,100,false)
		// + RoundedTablet(6,5,36.6,1,100,false)
		+ Cube::create(5,2,36.6,false).translate(7.75,-2,0)
		+ RoundedTablet(20,9,10,1,true,true,true,true,100,false).translate(0.25,-8,26.6)
		+ RoundedTablet(20,9,10,1,true,true,true,true,100,false).translate(0.25,40.5,26.6)
		+ hole_servo.translatedCopy(5.25,-4.25,15)
		+ hole_servo.translatedCopy(15.25,-4.25,15)
		+ hole_servo.translatedCopy(5.25,45.75,15)
		+ hole_servo.translatedCopy(15.25,45.75,15);

  // ABSTRACT PROTOBOARD
  Component protoboard(Cube::create(75,50,5,false));

  // BATTERY HOLDER
  Component batteryHolder(BatteryHolder(3,2,3));

  // FREE WHEEL
  Polygon<Point2D> base3;

  base3.addPoint(Point2D(0, 32));
  base3.addPoint(Point2D(0, 40));
  base3.addPoint(Point2D(12, 40));
  base3.addPoint(Point2D(7, 32));

  Component prism3(PolygonalPrism(base3, 22).rotate(90,0,-90));

  Component freeWheel = Cylinder::create(11,12,100,false).translate(0,0,2)
		- Cylinder::create(7.75,15,100,false).translate(0,0,4)
		- Cylinder::create(8.75,4,100,false).translate(0,0,5)
		- Cube::create(5,30,20).translate(0,0,14)
		- RoundedTablet(9,28,5.5,10,true,true,true,true,100,false).translate(-4.5,-15,9.5);

  freeWheel.translate(-52,0,-5);
  freeWheel = freeWheel
		+ prism3.rotatedCopy(0,0,180).translatedCopy(-63,0,-42)
		+ prism3.translatedCopy(-41,0,-42);

  // SUPPORT
  Component support_base(RoundedTablet(80,95,4,10,true,true,true,true,100,false));
  Component servo_support = Cube::create(25,75,5,false).translate(5,0,5)
		+ Cylinder::create(10,10,25,100,false).rotate(0,90,0).translate(5,0,0)
		+ Cylinder::create(10,10,25,100,false).rotate(0,90,0).translate(5,75,0)
		+ Cube::create(25,10,14,false).translate(0,75,-14)
		- Cube::create(30,20,19,false).translate(0,60,-14)
		+ Cube::create(25,10,20,false).translate(0,-10,-20)
		- Cube::create(30,20,25,false).translate(0,-5,-20)
		- RoundedTablet(10,6,20,1).translate(5,-3,10)
		- RoundedTablet(6,6,8,1).translate(23,-3,8)
		- RoundedTablet(10,6,20,1).translate(5,78,10)
		- RoundedTablet(6,6,8,1).translate(23,78,8);

  servo_support.translate(0,10,-10).rotate(0,90,0);
  servo_support = servo_support
		- servo.translatedCopy(5,27,-28).rotatedCopy(0,90,0)
		+ servo_support.rotatedCopy(0,0,180).translatedCopy(-80,95,0)
		- servo.rotatedCopy(0,-90,0).translatedCopy(-52,24.5,-25);

  Component support = servo_support
		+ support_base.translate(-80,0,-33)
		- arduino.translatedCopy(0.5,0.5,height/2).rotatedCopy(0,-180,0).translatedCopy(-5,0,-35)
		- Cube::create(51 + 4, 4 + 52 + 10, 3 + 14.5).translate(0,0,-1.5).rotate(-90,0,0).translate(-40, 100 - 24.5/2, -29.5)
		+ batteryHolder.rotatedCopy(-90,90,0).translatedCopy(-40, 100 - 22.6, -16.25)
		- Cube::create(51 + 4, 4 + 52 + 10, 3 + 14.5).translate(0,0,-1.5).rotate(-90,0,0).translate(-40, 10, -29.5)
		+ batteryHolder.rotatedCopy(-90,90,180).translatedCopy(-40, 17.5, -16.25)
                + freeWheel.translate(10,9,10);
                //- protoboard.translatedCopy(-77.5,55,-34);

  writer << support;
  std::cout << writer;
}
