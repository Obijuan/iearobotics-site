#include "oom.h"

int main()
{
    //-- Create a simple cross
    Obj cross = Cube(40,10,10) + Cube(10,40,10);
	 cout << cross.gen_scad();

	return 0;
}






