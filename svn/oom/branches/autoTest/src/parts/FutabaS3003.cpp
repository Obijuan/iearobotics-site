#include <parts/FutabaS3003.h>
#include <components/Cube.h>
#include <components/Cylinder.h>
#include <core/Difference.h>
#include <components/RoundedTablet.h>
#include <core/Union.h>

Component FutabaS3003::build()
{
	Component hole_servo = Cylinder::create(1.8,1.8,30.0,20);
	Component servo = RoundedTablet(20.5,41.5,36.6,1,true,true,true,true,100,false)
		//+ Cube(5,2,36.6,false).translate(7.75,-2,0)
		+ RoundedTablet(20,9,10,1,true,true,true,true,100,false).translate(0.25,-8,26.6)
		+ RoundedTablet(20,9,10,1,true,true,true,true,100,false).translate(0.25,40.5,26.6)
		+ hole_servo.translatedCopy(5.25,-4.25,15)
		+ hole_servo.translatedCopy(15.25,-4.25,15)
		+ hole_servo.translatedCopy(5.25,45.75,15)
		+ hole_servo.translatedCopy(15.25,45.75,15);

	servo.color(0.3,0.3,0.3);

	return servo;
}
