#include "objectgl.h"

void ObjectGL::getBoundaries(int &xi, int &yi, int &xf, int &yf) const {
         xi = x - x_size;
         yi = y - y_size;
         xf = x + x_size;
         yf = y + y_size;
}

bool ObjectGL::collisionWith(ObjectGL *obj){
         int aux;
         return collisionWith(obj,aux);
}

bool ObjectGL::collisionWith(ObjectGL *obj, int &c){
         c=0;

         int xi,yi,xf,yf; getBoundaries(xi,yi,xf,yf);
         int xxi,yyi,xxf,yyf; obj->getBoundaries(xxi,yyi,xxf,yyf);

         //right collision
         if ( (xi < xxf) && (xf > xxf) && (yi < yyf) && (yf > yyi) ){
                  c=2; return true;
         }

         //left collisioin
         if ( (xf > xxi) && (xi < xxi) && (yi < yyf) && (yf > yyi) ){
                  c=-2; return true;
         }

         //top collision
         if ( (yi < yyf) && (yf > yyf) && (xi < xxf) && (xf > xxi) ){
                  c=1; return true;
         }

         //bottom collision
         if ( (yf > yyi) && (yi < yyi) && (xi < xxf) && (xf > xxi) ){
                  c=-1; return true;
         }

         return false;
}
