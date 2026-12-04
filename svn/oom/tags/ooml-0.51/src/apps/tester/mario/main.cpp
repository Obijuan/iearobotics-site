#include "../../libraries/core/oom.h"
#include "../../libraries/core/Vector.h"
#include "../libraries/parts/ServoWheel.h"
#include <cmath>

#define PI 3.141592654


Obj attach(Obj a, Obj b, Vector v_a, Vector v_b)
{
    Obj c;
    float v_aux[3], v_aux2[4], matrix1[4][4], matrix2[4][4];

    //Vamos a rotar el objeto fuente con angulos inversos de forma que recupere la orientación original (deshacemos la rotación en z, luego en y, y por último en x).
    //Una vez desecha la orientación del objeto fuente, rotamos según la orientación del objeto destino (en x, y y z).
    //Al realizar las rotaciones de ambas orientaciones cambiamos el punto de coordenadas, así que contruimos matrices de transformación de ambas rotaciones.

    v_aux[0] = -v_a.get_normal(0);
    v_aux[1] = -v_a.get_normal(1);
    v_aux[2] = -v_a.get_normal(2);

    float ax,az;			//Posicionamos la orientación mediante una rotación en el eje "x", y otra en "z".
    ax = atan(v_aux[1]/v_aux[2]);
    az = atan(v_aux[1]/v_aux[0]);	//El objetivo es transformar la orientación del vector unitario en "z" en la orientación final.

    if(ax<0)				//Obtenemos el valor absoluto del ángulo, y en función del cuadrante en el que estemos
	ax = -ax;			//(dentro del plano formado por ambos ejes) rotamos el ángulo en sí, o una variante de este.
    if(az<0)
	az = -az;

    if(v_aux[1]<0 && v_aux[2]<0)
	ax = PI-ax;

    if(v_aux[1]>0 && v_aux[2]<0)
	ax = PI-ax;

    if(v_aux[0]<0 && v_aux[1]>0)
	az = -PI+az;

    if(v_aux[0]<0 && v_aux[1]<0)
	az = -az;

    if(v_aux[0]>0 && v_aux[1]>0)
	az = PI-az;

    if(v_aux[0]==0 && v_aux[1]<0)
	az = 0;

    if(v_aux[0]==0 && v_aux[1]>0)
	az = PI;

    if(v_aux[1] == 0)			    //Si no existe componente "y" (estamos en el plano z-x), por lo que rotaremos hasta
    {					    //el cuadrante 0 del plano z-y, y posteriormente el ángulo ax.
	az = 0;
	ax = atan(v_aux[0]/v_aux[2]);

	if(ax<0)
	    ax = -ax;

	if(v_aux[2]<0)
	    ax = PI-ax;

	if(v_aux[0]>0)
	    az = PI/2;
	if(v_aux[0]<0)
	    az = -PI/2;
    }


    matrix1[0][0] = cos(az);
    matrix1[0][1] = (-1)*cos(ax)*sin(az);
    matrix1[0][2] = sin(ax)*sin(az);
    matrix1[0][3] = 0;

    matrix1[1][0] = sin(az);
    matrix1[1][1] = cos(ax)*cos(az);
    matrix1[1][2] = (-1)*sin(ax)*cos(az);
    matrix1[1][3] = 0;

    matrix1[2][0] = 0;
    matrix1[2][1] = sin(ax);
    matrix1[2][2] = cos(ax);
    matrix1[2][3] = 0;

    matrix1[3][0] = 0;
    matrix1[3][1] = 0;
    matrix1[3][2] = 0;
    matrix1[3][3] = 1;


    float ax2,az2;
    az2 = atan(v_b.get_normal(0)/v_b.get_normal(1));		//Al contrario que en la etapa anterior, intentamos transformar la orientación
    ax2 = atan(v_b.get_normal(1)/v_b.get_normal(2));		//del objeto fuente en el vector unitario en "z" para aplicar posteriormente
								// la transformación anterior.
    if(az2<0)
	az2 = -az2;
    if(ax2<0)
	ax2 = -ax2;


    if(v_b.get_normal(1)<0 && v_b.get_normal(2)>0)
	ax2 = -ax2;

    if(v_b.get_normal(1)<0 && v_b.get_normal(2)<0)
	ax2 = -PI+ax2;

    if(v_b.get_normal(1)>0 && v_b.get_normal(2)<0)
	ax2 = PI-ax2;

    if(v_b.get_normal(0)>0 && v_b.get_normal(1)<0)
	az2 = -az2;

    if(v_b.get_normal(0)<0 && v_b.get_normal(1)>0)
	az2 = -az2;

    if(v_b.get_normal(1) == 0 && v_b.get_normal(0) != 0)
    {
	az2 = PI/2;
	ax2 = atan(v_b.get_normal(0)/v_b.get_normal(2));

	if(ax2<0)
	    ax2=-ax2;

	if(v_b.get_normal(2)<0)
	    ax2 = PI - ax2;

	if(v_b.get_normal(0)<0)
	    ax2 = -ax2;
    }

    if(v_b.get_normal(1) == 0 && v_b.get_normal(0) == 0)
    {
	az2 = 0;
	if(v_b.get_normal(2)<0)
	    ax2 = PI;
    }


    matrix2[0][0] = cos(az2);
    matrix2[0][1] = -sin(az2);
    matrix2[0][2] = 0;
    matrix2[0][3] = 0;

    matrix2[1][0] = cos(ax2)*sin(az2);
    matrix2[1][1] = cos(ax2)*cos(az2);
    matrix2[1][2] = (-1)*sin(ax2);
    matrix2[1][3] = 0;

    matrix2[2][0] = sin(ax2)*sin(az2);
    matrix2[2][1] = sin(ax2)*cos(az2);
    matrix2[2][2] = cos(ax2);
    matrix2[2][3] = 0;

    matrix2[3][0] = 0;
    matrix2[3][1] = 0;
    matrix2[3][2] = 0;
    matrix2[3][3] = 1;

    for(int i=0; i<4; i++)
	v_aux2[i] = matrix2[i][0]*v_b.get_pose(0) + matrix2[i][1]*v_b.get_pose(1) + matrix2[i][2]*v_b.get_pose(2);
    for(int i=0; i<4; i++)
	v_aux[i] = matrix1[i][0]*v_aux2[0] + matrix1[i][1]*v_aux2[1] + matrix1[i][2]*v_aux2[2];  //Transformamos las coordenadas del objeto fuente, y obtenemos el nuevo punto que transladaríamos hasta el punto destino si la orientación requerida fuese la misma que el objeto destino.

    //Por último, rotamos según la orientación del objeto fuente, rotamos según la inversa al objeto destino, y trasladamos el objeto hasta el punto de unión.

    c =  a + b.rotate(0,0,(180/PI)*az2).rotate((180/PI)*ax2,0,0).rotate((180/PI)*ax,0,(180/PI)*az).translate(v_a.get_pose(0)-v_aux[0],v_a.get_pose(1)-v_aux[1],v_a.get_pose(2)-v_aux[2]);

    return c;
}




int main()
{
    Obj obj;
    Cube cube(20,10,20);
    ServoWheel servowheel(5,1,10,2,2);
    Obj cube2 = cube.translate(0,0,20);
    Vector v_cube(0,0,30,0,0,1);
    Vector v_servowheel2(0,0,5,0,0,1);
    obj = attach(servowheel, cube2, v_servowheel2, v_cube);
    cout << obj.gen_scad();

    return 0;
}
