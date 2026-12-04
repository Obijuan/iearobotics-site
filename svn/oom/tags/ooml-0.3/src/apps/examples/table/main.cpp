#include "oom.h"

//-- Parametric table
Obj table(double h, double l, double w)
{
    const double thick=5;

    Obj leg = Cube(5,5,h);
    Obj top = Cube(l,w,thick);

    Obj table = top.translate(0,0,h/2)
                 + leg.translate(-l/2+5,-w/2+5,0) + leg.translate(-l/2+5, w/2-5,0)
                 + leg.translate(l/2-5, -w/2+5,0) + leg.translate(l/2-5, w/2-5,0);

    //-- Put the table on the xy plane
    Obj my_table = table.translate(0,0,h/2);

    return my_table;
}

int main()
{
    //-- Create a simple scenario with two tables and the ground

    Scenario scenario;

    Obj ground = Cube(250,200,2).translate(40,0,0);

    scenario.add_object("table1", table(30,50,70));
    scenario.add_object("table2", table(30,50,30).translate(100,0,0));
    scenario.add_object("ground",ground);
    scenario.gen_scad();

	return 0;
}






