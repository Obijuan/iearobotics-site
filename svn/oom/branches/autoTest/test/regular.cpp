#include <components/RegularPiramid.h>
#include <components/RegularPrism.h>
#include <core/IndentWriter.h>

#include <iostream>

int main(int argc, char **argv)
{
  IndentWriter writer;
  Component prism(RegularPrism(5, 1.0, 1.0));

  writer << prism;

	Component piramid(RegularPiramid(7, 1.0, 1.0));

	writer << piramid;
  std::cout << writer;

	return 0;
}
