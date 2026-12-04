#include "oom.h"

//-- Example of recursion. A discrette octahedron is created by
//-- means of recursion

/*****************************************************************/
/* Discrette Octahedron. It is composed of layers of Cubes with  */
/* dimensiones: lxlxh                                            */
/*****************************************************************/
Obj recursive_obj(int l, int h)
{
    Obj c = Cube(l,l,h);

    //-- The recursion ends when the length are smaller than 2mm
    if (l<2)
        return c;
    else
        //-- Join the current cube with the octahedron with lower dimensions
        return c + recursive_obj(l-1,h+1);
}


int main()
{
    //-- Create the object
    Obj s = recursive_obj(100,1);

    //-- Generate the openscad code
    s.gen_scad(0);

    return 0;
}






