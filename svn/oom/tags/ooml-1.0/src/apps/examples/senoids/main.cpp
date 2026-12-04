#include <math.h>
#include "oom.h"

int main()
{

    //Create a senoid using cubes
    Obj sin_cubes;

    for (int i = 0; i < 180; i++) {
        double ang = i * M_PI / 180;
        double height = 20 * sin(ang);
        sin_cubes += Cube(0.2, 1, height).translate(float(i) / 5, 0, height / 2);
    }

    //Create a senoid using cylinders
    Obj sin_cyl;

    for (int i = 0; i < 180; i++) {
        double ang = i * M_PI / 180;
        double height = 20 * sin(ang);
        Cylinder cylinder(height, 0.2);
        cylinder.num_faces(10);
        sin_cyl += cylinder.translate(float(i) / 5, 0, height / 2);
    }

    //-- Translate the two objects
    sin_cubes = sin_cubes.translate(-15, -10, 0);
    sin_cyl = sin_cyl.translate(-15, 10, 0);

    //-- Generate the openscad code for the objects
    cout << sin_cubes.gen_scad(0);
    cout << sin_cyl.gen_scad(0);

    return 0;
}

