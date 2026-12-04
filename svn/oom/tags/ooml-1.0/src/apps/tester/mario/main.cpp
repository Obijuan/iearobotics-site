#include "../../libraries/core/oom.h"

int main()
{
    // Cylinder of radius 10 and height 20
    Cylinder myCylinder(20, 10);

    OOML_Vector source(0, 0, 10, 0, 0, 1);
    OOML_Vector destinity(5, 5, 5, 1, 1, 1);

    //move from a vector in the upper face in z to a vector at the point (5,5,5) in 45 degrees and generate OpenScad code
    cout << myCylinder.move(source, destinity).gen_scad();

    return 0;
}
