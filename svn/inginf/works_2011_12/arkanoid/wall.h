#ifndef WALL_H
#define WALL_H

#include "objectgl.h"

class Wall : public ObjectGL
{
public:
	 Wall(int x, int y, int width, int height, vector<ObjectGL*>* world);
	 virtual ~Wall(){};

	 void drawGL() const;
};

#endif // WALL_H
