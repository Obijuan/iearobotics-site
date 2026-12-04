#include <components/Cube.h>
#include <core/IndentWriter.h>
#include <core/Union.h>
#include <parts.h>
#include <components.h>

#include <iostream>
#include <fstream>

using namespace std;

int main(int argc, char **argv)
{
  IndentWriter writer;

  Component ball = BallWheelHolder();

  writer<<ball;


  ofstream os("sandbox.scad");
  os << writer;
  os.close();

  return 0;
}
