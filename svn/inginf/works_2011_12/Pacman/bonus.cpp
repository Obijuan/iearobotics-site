#include "bonus.h"


Bonus::Bonus(int x, int y,int width, int height, vector<ObjectGL*>* world) :ObjectGL("Bonus", world)
{
    this->x=x;
    this->y=y;
    this->setHeight(height);
    this->setWidth(width);
}

void Bonus:: drawGL() const{

    glPushMatrix();
    //Draw Bonus
    int xi,yi,xf,yf;
    this->getBoundaries(xi,yi,xf,yf);
    glColor3f(0,1,0);
            glBegin( GL_QUADS );
            glVertex2i(xi,yi);
            glVertex2i(xi,yf);
            glVertex2i(xf,yf);
            glVertex2i(xf,yi);
            glEnd();


    glPopMatrix(); //End drawing map
}

void Bonus::simulate()
{

         //Check for collisions with Pacman

        for (unsigned int i=0;i<world->size();i++)
        {

                // Colision with Pacman
                if (((*world)[i])-> getName() == "PacMan")
                  {
                      if (collisionWith((*world)[i]) )
                      {
                          GetBonus(); // Hace desaparecer el bonus
                          /* Llamamos a la función SetModeAttack de la clase PacMan */
                          ((*world)[2])->SetModeAttack(true);
                          cout << "ModeAttack = true" <<endl;

                      }
                  }


        }
}

void Bonus:: GetBonus()
{
    setWidth(0);
    setHeight(0);
    setXY(0,0);

}
