#include "objdibujable.h"

/**
 * @brief Funcion que obtiene los limites fisicos de el objeto
 * @return xi, yi, xf, yf: devuelve las esquinas de el rectangulo de esos limites
 */
void ObjDibujable::getBoundaries(int &xi, int &yi, int &xf, int &yf) const {
         xi = x - x_size;
         yi = y - y_size;
         xf = x + x_size;
         yf = y + y_size;
}

/**
 * @brief Funcion que comprueba la colision de un objeto con otro sin tener en cuenta la direccion de la colision
 */
bool ObjDibujable::collisionWith(ObjDibujable *obj){

    int aux;
    return collisionWith(obj,aux);
}


/**
 * @brief Funcion que calcula la colision de un objeto con otro teniendo en cuenta la direccion de la colision
 */
bool ObjDibujable::collisionWith(ObjDibujable *obj, int &c){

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
