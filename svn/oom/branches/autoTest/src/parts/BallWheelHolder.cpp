/**********************************************************************
 *
 * This code is part of the OOML project
 * Authors: Juan Gonzalez-Gomez, Alberto Valero-Gomez, Rafael Trevio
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

#include <parts/BallWheelHolder.h>
#include <components/Cylinder.h>
#include <components/Sphere.h>
#include <components/Cube.h>
#include <core/Difference.h>
#include <core/Intersection.h>

Component BallWheelHolder::build()
{
	 // Main Shape
	 Component main_shape=Cylinder::create(_baseHeight/2,_baseThickness+_effectiveRadius*1.4,75,false);

	 //Cut Out
	 Component sphere = Sphere::create(_effectiveRadius,80);
	 sphere.translate(0,0,_effectiveRadius+_holeSize);

	 Component cube=Cube::create(_baseHeight+4,_gapWidth, 2*_effectiveRadius,false);
	 cube.translate(-_baseHeight/2-2, -_gapWidth/2, _baseThickness);


	 Component cylinder = Cylinder::create(_effectiveRadius*0.6,_baseHeight+4 , 6 , false);
	 cylinder.rotate(0,90,0).translate(-_baseHeight/2-2,0,_baseThickness+_effectiveRadius*1.2);

	 Component cylinder2 = Cylinder::create(_effectiveRadius*0.85,_effectiveRadius/2,75,false);

	 cylinder2.translate(0,0,_baseThickness);

	 Component cutout = sphere + cube + cylinder + cylinder2;


	 // Support
	 double support_height = _totalHeight - (_baseThickness+_effectiveRadius*1.4);
	 if (support_height < 0){
		  Component spherewheelsupport = main_shape - cutout;
		  return spherewheelsupport;
	 }

//else
	 Component support = Cylinder::create(_baseHeight/2,support_height+1,75,false)
				- Cylinder::create(_baseHeight/2-_wallThickness,support_height+2,75,false).translate(0,0,_baseThickness);
	 Component spherewheelsupport = support + (main_shape - cutout).translate(0,0,support_height);
	 return spherewheelsupport;
}

/*
Component BallWheelHolder::getBall(){
	 Component ball = Sphere::create(_radius ,100);

	 double support_height = _totalHeight - (_baseThickness+_effectiveRadius*1.4);
	 if(support_height<0)
		  ball.translate(0,0,_effectiveRadius+_holeSize);
	 else
		  ball.translate(0,0,_effectiveRadius+_holeSize).translate(0,0,support_height);

	 return ball;
}
*/
