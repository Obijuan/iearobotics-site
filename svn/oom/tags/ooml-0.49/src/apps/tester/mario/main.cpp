#include "../../libraries/core/oom.h"
#include "../../libraries/core/Vector.h"
#include "../libraries/parts/ServoWheel.h"
#include <cmath>

#define PI 3.14159265


Obj attach(Obj a, Obj b, Vector v_a, Vector v_b)
{
    Obj c;
    float v_aux[3], v_aux2[4], matrix1[4][4], matrix2[4][4], v_ang[3];

    //Vamos a rotar el objeto fuente con angulos inversos de forma que recupere la orientación original ("desrotamos" en z, luego en y, y por último en x).
    //Una vez desecha la orientación del objeto fuente, rotamos según la orientación del objeto destino (en x, y y z).
    //Al realizar las rotaciones de ambas orientaciones cambiamos el punto de coordenadas, así que contruimos matrices de transformación de ambas rotaciones.

    matrix1[0][0] = cos((PI/180)*v_a.get_normal(1))*cos((PI/180)*v_a.get_normal(2));
    matrix1[0][1] = (-1)*cos((PI/180)*v_a.get_normal(0))*sin((PI/180)*v_a.get_normal(2)) + sin((PI/180)*v_a.get_normal(0))*sin((PI/180)*v_a.get_normal(1))*cos((PI/180)*v_a.get_normal(2));
    matrix1[0][2] = sin((PI/180)*v_a.get_normal(0))*sin((PI/180)*v_a.get_normal(2)) + cos((PI/180)*v_a.get_normal(0))*sin((PI/180)*v_a.get_normal(1))*cos((PI/180)*v_a.get_normal(2));
    matrix1[0][3] = 0;

    matrix1[1][0] = sin((PI/180)*v_a.get_normal(2))*cos((PI/180)*v_a.get_normal(1));
    matrix1[1][1] = cos((PI/180)*v_a.get_normal(0))*cos((PI/180)*v_a.get_normal(2)) + sin((PI/180)*v_a.get_normal(0))*sin((PI/180)*v_a.get_normal(1))*sin((PI/180)*v_a.get_normal(2));
    matrix1[1][2] = (-1)*sin((PI/180)*v_a.get_normal(0))*cos((PI/180)*v_a.get_normal(2)) + cos((PI/180)*v_a.get_normal(0))*sin((PI/180)*v_a.get_normal(1))*sin((PI/180)*v_a.get_normal(2));
    matrix1[1][3] = 0;

    matrix1[2][0] = (-1)*sin((PI/180)*v_a.get_normal(1));
    matrix1[2][1] = cos((PI/180)*v_a.get_normal(1))*sin((PI/180)*v_a.get_normal(0));
    matrix1[2][2] = cos((PI/180)*v_a.get_normal(1))*cos((PI/180)*v_a.get_normal(0));
    matrix1[2][3] = 0;

    matrix1[3][0] = 0;
    matrix1[3][1] = 0;
    matrix1[3][2] = 0;
    matrix1[3][3] = 1;



    matrix2[0][0] = cos((PI/180)*(-1)*v_b.get_normal(1))*cos((PI/180)*(-1)*v_b.get_normal(2));
    matrix2[0][1] = (-1)*cos((PI/180)*(-1)*v_b.get_normal(1))*sin((PI/180)*(-1)*v_b.get_normal(2));
    matrix2[0][2] = sin((PI/180)*(-1)*v_b.get_normal(1));
    matrix2[0][3] = 0;

    matrix2[1][0] = sin((PI/180)*(-1)*v_b.get_normal(0))*sin((PI/180)*(-1)*v_b.get_normal(1))*cos((PI/180)*(-1)*v_b.get_normal(2)) + cos((PI/180)*(-1)*v_b.get_normal(0))*sin((PI/180)*(-1)*v_b.get_normal(2));
    matrix2[1][1] = (-1)*sin((PI/180)*(-1)*v_b.get_normal(0))*sin((PI/180)*(-1)*v_b.get_normal(1))*sin((PI/180)*(-1)*v_b.get_normal(2)) + cos((PI/180)*(-1)*v_b.get_normal(0))*cos((PI/180)*(-1)*v_b.get_normal(2));
    matrix2[1][2] = (-1)*sin((PI/180)*(-1)*v_b.get_normal(0))*cos((PI/180)*(-1)*v_b.get_normal(1));
    matrix2[1][3] = 0;

    matrix2[2][0] = (-1)*cos((PI/180)*(-1)*v_b.get_normal(0))*sin((PI/180)*(-1)*v_b.get_normal(1))*cos((PI/180)*(-1)*v_b.get_normal(2)) + sin((PI/180)*(-1)*v_b.get_normal(0))*sin((PI/180)*(-1)*v_b.get_normal(2));
    matrix2[2][1] = cos((PI/180)*(-1)*v_b.get_normal(0))*sin((PI/180)*(-1)*v_b.get_normal(1))*sin((PI/180)*(-1)*v_b.get_normal(2)) + sin((PI/180)*(-1)*v_b.get_normal(0))*cos((PI/180)*(-1)*v_b.get_normal(2));
    matrix2[2][2] = cos((PI/180)*(-1)*v_b.get_normal(0))*cos((PI/180)*(-1)*v_b.get_normal(1));
    matrix2[2][3] = 0;

    matrix2[3][0] = 0;
    matrix2[3][1] = 0;
    matrix2[3][2] = 0;
    matrix2[3][3] = 1;

    for(int i=0; i<4; i++)
	v_aux2[i] = matrix2[i][0]*v_b.get_pose(0) + matrix2[i][1]*v_b.get_pose(1) + matrix2[i][2]*v_b.get_pose(2);
    for(int i=0; i<4; i++)
	v_aux[i] = matrix1[i][0]*v_aux2[0] + matrix1[i][1]*v_aux2[1] + matrix1[i][2]*v_aux2[2];  //Transformamos las coordenadas del objeto fuente, y obtenemos el nuevo punto que transladaríamos hasta el punto destino si la orientación requerida fuese la misma que el objeto destino.

    if(v_aux[0]<0.0001 && v_aux[0]>-0.0001)    //No sé por qué, pero los parámetros que deberían ser nulos, arrastran pequeños decimales.
	v_aux[0]=0;
    if(v_aux[1]<0.0001 && v_aux[1]>-0.0001)
	v_aux[1]=0;
    if(v_aux[2]<0.0001 && v_aux[2]>-0.0001)
	v_aux[2]=0;

    if(v_aux[1]!=0 && v_aux[0]!=0)		// Hasta aquí hemos conseguido la orientación del objeto destino, pero hay que invertirla.
    {
	if(v_aux[0]/v_aux[1]>0)
	{
	    v_ang[0]=0; v_ang[1]=180; v_ang[2]=90;
	}
	else
	{
	    v_ang[0]=180; v_ang[1]=0; v_ang[2]=90;
	}
    }
    else if(v_aux[1]!=0 && v_aux[0]==0)
    {
	v_ang[0]=180; v_ang[1]=0; v_ang[2]=0;
    }
    else
    {
	v_ang[0]=0; v_ang[1]=180; v_ang[2]=0;
    }

    // Ahora contruimos la matriz de transformación para los ángulos con el objetivo de invertir.

    matrix1[0][0] = cos((PI/180)*v_ang[1])*cos((PI/180)*v_ang[2]);
    matrix1[0][1] = (-1)*cos((PI/180)*v_ang[0])*sin((PI/180)*v_ang[2]) + sin((PI/180)*v_ang[0])*sin((PI/180)*v_ang[1])*cos((PI/180)*v_ang[2]);
    matrix1[0][2] = sin((PI/180)*v_ang[0])*sin((PI/180)*v_ang[2]) + cos((PI/180)*v_ang[0])*sin((PI/180)*v_ang[1])*cos((PI/180)*v_ang[2]);
    matrix1[0][3] = 0;

    matrix1[1][0] = sin((PI/180)*v_ang[2])*cos((PI/180)*v_ang[1]);
    matrix1[1][1] = cos((PI/180)*v_ang[0])*cos((PI/180)*v_ang[2]) + sin((PI/180)*v_ang[0])*sin((PI/180)*v_ang[1])*sin((PI/180)*v_ang[2]);
    matrix1[1][2] = (-1)*sin((PI/180)*v_ang[0])*cos((PI/180)*v_ang[2]) + cos((PI/180)*v_ang[0])*sin((PI/180)*v_ang[1])*sin((PI/180)*v_ang[2]);
    matrix1[1][3] = 0;

    matrix1[2][0] = (-1)*sin((PI/180)*v_ang[1]);
    matrix1[2][1] = cos((PI/180)*v_ang[1])*sin((PI/180)*v_ang[0]);
    matrix1[2][2] = cos((PI/180)*v_ang[1])*cos((PI/180)*v_ang[0]);
    matrix1[2][3] = 0;

    matrix1[3][0] = 0;
    matrix1[3][1] = 0;
    matrix1[3][2] = 0;
    matrix1[3][3] = 1;


    for(int i=0; i<4; i++)
	v_aux2[i] = matrix1[i][0]*v_aux[0] + matrix1[i][1]*v_aux[1] + matrix1[i][2]*v_aux[2];  //Aplicamos la matriz de transformación al vector, para hallar a que coordenadas se ha ido nuestro objeto, y estas si que son las definitivas.

    //Por último, rotamos según la orientación del objeto fuente, rotamos según el objeto destino, aplicamos la orientación opuesta, y trasladamos el objeto hasta el punto de unión.

    c = a + b.rotate(0,0,-v_b.get_normal(2)).rotate(0,-v_b.get_normal(1),0).rotate(-v_b.get_normal(0),0,0).rotate(v_a.get_normal(0),v_a.get_normal(1),v_a.get_normal(2)).rotate(v_ang[0], v_ang[1], v_ang[2]).translate(v_a.get_pose(0)-v_aux2[0],v_a.get_pose(1)-v_aux2[1],v_a.get_pose(2)-v_aux2[2]);

    return c;
}




int main()
{
    Obj obj;
    Cube cube(20,10,20);
    ServoWheel servowheel(5,1,10,2,2);
    Obj servowheel2 = servowheel.translate(0,0,20);
    Vector v_cube(-10,0,0,90,0,90);
    Vector v_servowheel2(0,0,15,0,0,180);
    obj = attach(cube,servowheel2, v_cube,v_servowheel2);
    cout << obj.gen_scad();

    return 0;
}
