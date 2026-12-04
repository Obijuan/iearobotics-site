#include "stdio.h"
#include "mass.h"
#include "spring.h"

#include "gnuplot_gui.h"

using namespace std;
using namespace Gnuplot;



void drawSpring(double length, GnuplotGui& gui){
	 Path<Point2d> spring;
	 for (int i=0;i<10;i++){
		  double y;
		  double x=length*i/10.;

		  if (i%2==0) y = 0.20;
		  else y=-0.20;

		  spring.push(Point2d(x,y));
	 }

	 gui.draw_path(spring,"spring","spring");
}

void drawMass(double x, GnuplotGui& gui){
	 gui.draw_point(Point2d(x,0.10),"mass","mass");
}

void draw(double spring_length, double mass_x, GnuplotGui& gui){
	 gui.clear();
	 drawSpring(spring_length,gui);
	 drawMass(mass_x,gui);
	 gui.redraw();
}

int main(void){

	 //FOR DRAWING
	 GnuplotGui gui;
	 gui.set_xrange(-3,3);
	 gui.set_yrange(-3,3);

	 //SIMULATION
	 double At=0.1;

	 //SPRING
	 double k=1; //spring k constant
	 double l=1.5; //spring natural length

	 //MASS
	 double m=1; //mass
	 double x0=2.5; //init position
	 double x; //current position
	 double v; //current speed

	// cout << "Introduce init Pose: ";
	// cin >> x0;

	 //Initalization
	 x=x0;
	 v=0;

	 while(true){
		  double f = -k*(x-l);
		  double a = f/m;

		  double aux=v;
		  v=v+a*At;
		  x=x+v*At+1/2*a*At*At;

		  //check if it is in any of the extremes
		  //avoids to go farther thant the extreme
		  if (x > x0) x=x0;
		  if (x < l-(x0-l) ) x = l-(x0-l);

		  //check if it changes direction
		  //avoids not to arrive to the extreme
		  if (v*aux < 0){
				if (aux > 0) x = x0;
				if (aux < 0) x = l-(x0-l);
		  }
		  //end checking

		  //let's sleep a little bit
		  usleep(At*1000*1000);

		  //output the value
		 // cout << x << endl;
		  draw(x,x,gui);
	 }


	 return 0;
}









