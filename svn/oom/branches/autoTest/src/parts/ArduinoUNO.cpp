#include <parts/ArduinoUNO.h>
#include <components/Cube.h>
#include <components/Cylinder.h>
#include <components/PolygonalPrism.h>
#include <core/Polygon2D.h>
#include <core/Difference.h>
#include <core/Union.h>

Component ArduinoUNO::getBoard(double height, double holes_height, bool fill_holes){

	 Component board;

	 Polygon<Point2D> base1, base2;

         base1.addPoint(Point2D(0, 0));
         base1.addPoint(Point2D(0, 37.846));
         base1.addPoint(Point2D(68.58, 37.846));
         base1.addPoint(Point2D(68.58, 5.08));
         base1.addPoint(Point2D(66.04, 2.54));
         base1.addPoint(Point2D(66.04, 0));

         base2.addPoint(Point2D(0, 37.346));
         base2.addPoint(Point2D(0, 53.34));
         base2.addPoint(Point2D(64.516, 53.34));
         base2.addPoint(Point2D(66.04, 51.816));
         base2.addPoint(Point2D(66.04, 40.386));
         base2.addPoint(Point2D(68.58, 37.846));

	 Component prism1 = PolygonalPrism(base1, height);
	 Component prism2 = PolygonalPrism(base2, height);
	 Component hole_arduino = Cylinder::create(1.58,1.58,holes_height,20,true);
	 Component holes = hole_arduino.translatedCopy(13.97,2.54,0)
				+ hole_arduino.translatedCopy(15.24,50.8,0)
				+ hole_arduino.translatedCopy(66.04,7.62,0)
				+ hole_arduino.translatedCopy(66.04,35.56,0);

	 if(fill_holes)
		 board = prism1 + prism2 + holes;
	 else
		 board = prism1 + prism2 - holes;

	 return board;
}

Component ArduinoUNO::build()
{
	 Component board = getBoard(2,_holes_height,_fill_holes);

			Component micro = Cube::create(35.5,10,7,false).translate(28.5,11.5,2);
			Component pins = Cube::create(42.5,2.5,8,false).translate(22.5,49.5,2)
										  + Cube::create(33.5,2.5,8,false).translate(31.7,1.5,2)
										  + Cube::create(5,7.5,8,false).translate(62.5,24.5,2);
			Component usb = Cube::create(15.875,11.43,11,false).translate(-6.35,32.385,2);
			Component power = Cylinder::create(4,14,int(50),false).rotate(0,-90,0).translate(-1.905 + 14,3.175 + 4 + 0.5,8.5)
										  + Cube::create(14,9,6.5,false).translate(-1.905,3.175,2)
										  + Cube::create(3.5,9,10.5,false).translate(-1.905,3.175,2);
			Component capacitors = Cube::create(6.5,6.5,5,false).translate(17.5,1.6,2)
										  + Cube::create(6.5,6.5,5,false).translate(25,1.6,2);
			Component button = Cube::create(6,6,3,false).translate(52.5,24.5,2);

         Component arduino = board.color(0,0,0.6) + pins.color(0.2,0.2,0.2) + micro.color(0.2,0.2,0.2) + usb.color(0.7,0.7,0.7) + power.color(0.7,0.7,0.7) + capacitors.color(0.5,0.5,0.5) + button.color(0.5,0.5,0.5);

	 return arduino;
}
