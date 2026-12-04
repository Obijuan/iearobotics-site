#include <core/Component2D.h>
#include <core/IndentWriter.h>
#include <core/Point2D.h>
#include <core/Polygon2D.h>

#include <iostream>

int main(int argc, char **argv)
{
  IndentWriter writer;
	Component2D polygon(Polygon2D::create());
  
  /* Create a square */
  {
    Polygon2D & polygon2D = dynamic_cast<Polygon2D &>(*polygon.get().get());
    polygon2D.addPoint(Point2D(-100.0, 100.0));
    polygon2D.addPoint(Point2D(100.0, 100.0));
    polygon2D.addPoint(Point2D(100.0, -100.0));
    polygon2D.addPoint(Point2D(-100.0, -100.0));

    Polygon2D::IndexVector path;
    path.push_back(0);
    path.push_back(1);
    path.push_back(2);
    path.push_back(3);
    polygon2D.addPath(path);
  }

  writer << polygon;
  std::cout << writer;

	return 0;
}
