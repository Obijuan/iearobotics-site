#include <components/Cube.h>
#include <core/IndentWriter.h>
#include <core/Union.h>
#include <core/Difference.h>
#include <core/Component.h>

#include <iostream>

int main(int argc, char **argv)
{
  IndentWriter writer;

	Component myCube(Cube::create(10, 10, 10));
	Cube const& myCubeRef = myCube.getRef<Cube>();

	myCubeRef.getX();

	writer << myCube + myCube - myCube;
  std::cout << writer;

  return 0;
}
