#include <parts/FutabaS3003.h>
#include <components/Cube.h>
#include <components/Cylinder.h>
#include <core/Difference.h>
#include <components/RoundedTablet.h>
#include <core/Union.h>

Component FutabaS3003::build()
{
        Component joint = Cylinder::create(10.5,2,100,false).translate(0,0,4) + Cylinder::create(4,4,100,false);
        Component hole_servo = Cylinder::create(1.8,1.8,15.0,20);
        Component hole_servo_fill = Cylinder::create(1.8,1.8,36.6,20,false);
	Component servo = RoundedTablet(20.5,41.5,36.6,1,true,true,true,true,100,false)
                          + joint.translate(10.5,10.5,36.6);
        if(!_fill)
            servo = servo + Cube::create(5,2,3,false).translate(7.75,41.5,0)
                + RoundedTablet(20,9,3,1,true,true,true,true,100,false).translate(0.25,-8,26.6)
                + RoundedTablet(20,9,3,1,true,true,true,true,100,false).translate(0.25,40.5,26.6)
                - hole_servo.translatedCopy(5.25,-4.25,24)
                - hole_servo.translatedCopy(15.25,-4.25,24)
                - hole_servo.translatedCopy(5.25,45.75,24)
                - hole_servo.translatedCopy(15.25,45.75,24);
        else
            servo = servo + Cube::create(5,2,36.5,false).translate(7.75,41.5,0)
                + RoundedTablet(20,9,10,1,true,true,true,true,100,false).translate(0.25,-8,26.6)
                + RoundedTablet(20,9,10,1,true,true,true,true,100,false).translate(0.25,40.5,26.6)
                + hole_servo_fill.translatedCopy(5.25,-4.25,0)
                + hole_servo_fill.translatedCopy(15.25,-4.25,0)
                + hole_servo_fill.translatedCopy(5.25,45.75,0)
                + hole_servo_fill.translatedCopy(15.25,45.75,0);

        servo.color(0.3,0.3,0.3);

	return servo;
}
