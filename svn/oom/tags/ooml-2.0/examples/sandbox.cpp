#include <core.h>
#include <parts.h>
#include <components.h>

#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char **argv)
{

	 Component ardu = NineVoltBattery();
	 IndentWriter writer;
	 ofstream os("sandbox.scad");
	 writer << ardu;
	 //std::cout << writer;
	 os << writer;
	 os.close();
	 return 0;
}
