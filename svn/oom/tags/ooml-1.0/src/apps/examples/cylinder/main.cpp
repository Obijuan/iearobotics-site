#include "oom.h"

int main()
{
    // Cylinder of radius 10 and height 20
    Cylinder myCylinder(20, 10);

    //Set the number of faces of the cylinder to 100
    myCylinder.num_faces(100);
    //generate OpenScad code
    cout << myCylinder.gen_scad();

    // Cylinder of base radius 10 and top radius 0 (cone). Height 20;
    // TODO: third parameter need a point at the end because it is a double, if you
    // insert an int, the compiler don't know if it is a bool or a double
    Cylinder myCone(20, 10, 0.);
    //Set the number of faces of the cone to 10
    myCone.num_faces(50);

    //rotate, translate, and generate OpenScad code
    cout << myCone.rotate(90, 0, 0).translate(0, 0, 30).gen_scad();

    return 0;
}
