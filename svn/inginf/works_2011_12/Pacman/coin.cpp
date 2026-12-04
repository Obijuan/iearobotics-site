#include "coin.h"
#include "math.h"
#include <malloc.h>


Coin::Coin(int x, int y,int width, int height, bool cogida, vector<ObjectGL*>* world) :ObjectGL("Coin", world)
{
    this->x=x;
    this->y=y;
    this->setHeight(height);
    this->setWidth(width);
    this->cogida=cogida;

}

void Coin:: drawGL() const
{

    if (cogida==false)
    {
     glPushMatrix();
    //Draw Coin
    int xi,yi,xf,yf;
    this->getBoundaries(xi,yi,xf,yf);
    glColor3f(1,1,1);




//Circulo
        float radius=5;
        float angle;
        glBegin(GL_POLYGON);
         for(unsigned int i = 0; i < 360; i+=5) {
                  angle = M_PI*i/180;
                  int xp = x + radius*cos(angle);
                  int yp = y + radius*sin(angle);
                  glVertex2i(xp, yp);
         }
         glEnd();

    glPopMatrix(); //End drawing map
    }

} //end of drawGL

void Coin::simulate()
{

         //Check for collisions with Pacman

        for (unsigned int i=0;i<world->size();i++)
        {

                // Colision with Pacman
                if (((*world)[i])-> getName() == "PacMan")
                  {
                      if (collisionWith((*world)[i]) )
                      {
                          GetCoin(); // Borra la moneda

                          ((*world)[0])->AddPoints(); // Añade puntos al SCORE

                          ((*world)[0])->AddCoin(); // Añade una moneda a la variabe NumMonedas de COIN


                          // Si consigues las 51 monedas Pasa de nivel

                          if (((*world)[0])->GetNumMonedas() == 51)
                          {
                              cout << "Conseguidas " <<  ((*world)[0])->GetNumMonedas() << "monedas" <<endl;

                          }

                      }
                  }
         }// end for
} // end simulate

void Coin:: GetCoin()
{
    cogida=true;
    setWidth(0);
    setHeight(0);
    setXY(0,0);
}

void Coin::SetCogida(bool cogida)
{
    this->cogida=cogida;
}
