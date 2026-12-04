#include "ball.h"
#include "spaceship.h"
#include "wall.h"
#include "objectgl.h"

#include <GL/glut.h>
#include <vector>
#include <iostream>

using namespace std;

void clearWorld(); //clear all allocated memory
void initializeWorld(); //creates the world
void OnDraw(void); //it will be called when the screen needs to be redrawn
void OnTimer(int value); //it will be called with a timer
void OnKeyboardDown(unsigned char key, int x, int y); //when a key is pressed
void OnMouseMove(int x,int y); //when the mouse moves
void OnMouseClick(int button,int state, int x,int y); //when a button is pressed

vector<ObjectGL*> world;

int main(int argcp, char *argv[]){
	 atexit(clearWorld);
	 glutInit(&argcp, argv);
	 glutInitWindowSize(800,600);
	 glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	 glutCreateWindow("GL");
	 glutDisplayFunc(OnDraw);
	 glutMotionFunc(OnMouseMove);
	 glutMouseFunc(OnMouseClick);
	 glutKeyboardFunc(OnKeyboardDown);

	 initializeWorld();

	 glutTimerFunc(5,OnTimer,0);
	 glutMainLoop();
	 return 0;
}

void initializeWorld(){

	 // las paredes
	 ObjectGL* wall_left = new Wall(10,300,20,600,&world);
	 world.push_back(wall_left);

	 ObjectGL* wall_right = new Wall(790,300,20,600,&world);
	 world.push_back(wall_right);

	 ObjectGL* wall_top = new Wall(400,590,800,20,&world);
	 world.push_back(wall_top);

	 ObjectGL* wall_bottom = new Wall(400,10,800,20,&world);
	 world.push_back(wall_bottom);

	 //una pared en medio

	 ObjectGL* wall = new Wall(300,200,30,200,&world);
	 world.push_back(wall);

	 // la nave
	 ObjectGL* ship = new SpaceShip(400,50,&world);
	 ship->setHeight(25);
	 ship->setWidth(100);
	 world.push_back(ship);

	 //la pelota
	 srand(time(0));
	 double initvx = double(rand())/RAND_MAX*1 + 1;
	 double initvy = double(rand())/RAND_MAX*1 + 1;

	 cout << initvx << endl;
	 cout << initvy << endl;
	 ObjectGL* ball = new Ball(400,80,initvx,initvy,&world);
	 world.push_back(ball);
}

void clearWorld(){
	 for (unsigned int i=0; i<world.size(); i++){
		  delete world[i];
	 }
}

void OnDraw(void)
{

	 //Borrado de la pantalla
	 glClear(GL_COLOR_BUFFER_BIT );

	 //Para definir el punto de vista
	 glMatrixMode(GL_MODELVIEW);
	 glLoadIdentity();

	 gluOrtho2D(0,800,0,600);

	 for(unsigned int i=0;i<world.size();i++)
	 {
		  world[i]->drawGL();
	 }

	glutSwapBuffers();
}
void OnTimer(int value)
{
	// cout << "simulating" << endl;
	glutTimerFunc(5,OnTimer,0); //set again the timer

	for(unsigned int i=0;i<world.size();i++)
	{
		 world[i]->simulate();
	}

	glutPostRedisplay();
}
void OnKeyboardDown(unsigned char key, int x, int y)
{
	 for (unsigned int i=0;i<world.size();i++){
		  world[i]->pressedKey(key);
	 }

	 glutPostRedisplay();
}
void OnMouseClick(int b,int state, int x,int y)
{
	bool down=(state==GLUT_DOWN);
	int button;
	if(b==GLUT_LEFT_BUTTON)
	{
		//whatever
	}
	if(b==GLUT_RIGHT_BUTTON)
	{
		//whatever
	}

	int specialKey = glutGetModifiers();
	bool ctrlKey= (specialKey & GLUT_ACTIVE_CTRL)?true:false ;
	bool sKey= specialKey&GLUT_ACTIVE_SHIFT ;

	//DO WHATEVER YOU WANT

	glutPostRedisplay();
}
void OnMouseMove(int x,int y)
{
	 //DO WHATEVER YOU WANT
	glutPostRedisplay();
}









