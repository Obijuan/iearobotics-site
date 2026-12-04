#include "oom.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

using namespace std;

//-- A simple pine tree... or a kind of.. :-)
Obj gen_pine(double trunk_height, double trunk_radius)
{
    Obj trunk = Cylinder(trunk_height, trunk_radius * 2).color(0.5, 0.2, 0);
    Obj top = Cylinder(trunk_height, trunk_radius * 10, 0.).color(0, 1, 0);
    Obj pine = trunk.translate(0, 0, trunk_height / 2) + top.translate(0, 0, trunk_height);

    return pine;
}

int main()
{
    srand(time(0));
    //-- Create a forest
    Scenario scenario;

    for (int i = 0; i < 20; i++) {

        double radius = float(rand()) / RAND_MAX + 0.5;
        //cerr << "radius="<<radius << endl;
        double height = 20.0 * rand() / RAND_MAX + 10;
        //cerr << "height="<<radius << endl;
        Obj pine = gen_pine(height, radius);

        double x = 100. * rand() / RAND_MAX;
        double y = 100. * rand() / RAND_MAX;

        pine = pine.translate(x, y, 0);

        stringstream ss; //create a stringstream
        ss << "tree " << i; //add number to the stream

        scenario[ss.str()] = pine;
    }

    Cube ground(100, 100, 1);
    scenario["ground"] = ground.translate(50, 50, -0.5).color(0.5, 0.5, 0.1);

    //generate openscad object
    cout << scenario.gen_scad();

    return 0;
}

