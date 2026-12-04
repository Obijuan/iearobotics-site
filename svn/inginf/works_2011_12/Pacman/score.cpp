#include "score.h"
#include "stdio.h"
#include "string.h"
#include <iostream>
#include <string>
#include <fstream>
#include <stdio.h>
#include <stdlib.h>

Score::Score(int x, int y, double Points, int NumMonedas, vector<ObjectGL*>* world):ObjectGL("Score", world)
{
    this->x=x;
    this->y=y;
    this->Points=Points;
    this->NumMonedas=NumMonedas;

}

void Score::drawGL() const
{
    glPushMatrix();

       char static label[100];
       char static label2[100];
       char static label3[100];
       char static label4[100];
       char static label5[100];


       /*--------------------------------PUNTOS HECHOS-----------------------------------------*/
       /* Write Score */
       glColor3f (1, 1, 1);
       sprintf (label, "SCORE"); // Escribimos en pantalla la palabra SCORE
       glRasterPos2f (x, y);

       unsigned int i;
       for (i = 0; i < strlen (label); i++)
         glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label[i]);   // Escribe las letras en tamaño grande

       /* Escribimos el número que indica el valor de los puntos acumulados */
       glColor3f (1, 1, 1);
       double puntos = Points;
       sprintf (label2, " %5.0f ", puntos); // Escribe los puntos (atributo Points)
       glRasterPos2f (x+20,y-15);

       unsigned int j;
       for (j = 0; j < strlen (label2); j++)
         glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label2[j]);   // Escribe las letras en tamaño grande


       /*------------------------------RECORDS---------------------------------------------------*/
       /* Write HIGHSCORE */
       glColor3f (1, 1, 1);
       sprintf (label3, "HIGH"); // Escribimos en pantalla la palabra HIGH
       glRasterPos2f (x+10, y-50);

       for (i = 0; i < strlen (label3); i++)
         glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label3[i]);


       glColor3f (1, 1, 1);
       sprintf (label4, "SCORE"); // Escribimos en pantalla la palabra SCORE
       glRasterPos2f (x, y-70);

       for (i = 0; i < strlen (label4); i++)
         glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label4[i]);


       /* Escribimos el número que indica el valor de los puntos máximos acumulados */
       glColor3f (1, 1, 1);
       sprintf (label5, " %5.0f ", Highscore); // Escribe los puntos máximos alcanzados(atributo HighScore)
       glRasterPos2f (x+20,y-85);

       for (j = 0; j < strlen (label5); j++)
         glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, label5[j]);   // Escribe las letras en tamaño grande


    glPopMatrix(); //End drawing map
}
void Score::GhostPoints()
{
    Points = Points + 200;  // Por matar fantasmas la puntuación será mucho más alta
}
void Score::AddPoints()
{
    Points = Points + 10;
    // Añadir puntuación en el archivo scores.txt
    // Puntuación a continuación del nombre del jugador

}
void Score::SetScore(){}

double Score::GetScore()
{
    return Points;
}

void Score:: simulate(){}

void Score::AddCoin()
{
    NumMonedas+=1;
}

void Score::ResetCoin()
{
    NumMonedas=0;
}

// Gestión de NumMonedas
    void Score::SetNumMonedas(int num)
    {
        NumMonedas=num;
    }

    int Score::GetNumMonedas()
    {
        return NumMonedas;
    }


// Gestión de Name
    void Score::SetName(string nombre)
    {
        Name= nombre;
    }
    string Score::GetName()
    {
        return Name;
    }


// Gestión de Fichero
    void Score::FicherosSalida()
    {
        /*------------------------------------------------------------------------------------*/
        // Abrimos el fichero llamado SCORES para ir guardando la puntuación
        ofstream outfile;

        outfile.open("scores.txt",ios::app);    //fichero de escritura

                if(!outfile.is_open()) //comprueba si el fichero ha sido abierto correctamente
                {
                    try    //Excepcion

                    {
                      throw 1;
                    }


                    catch (int i)
                      {
                            cerr << "Output file (score.txt) fail" << endl;
                      }
                }

        // Escribimos el nombre en el archivo

               outfile << "SCORES" <<endl;
               outfile << Name << ":";
               outfile << Points <<endl;


        // Cerramos el archivo
        outfile.close();

       /*------------------------------------------------------------------------------------*/

    }

    void Score::FicherosEntrada()   //FUNCION QUE LEE EL FICHERO DE LOS RECORDS Y DEVUELVE EL MAYOR
    {
        double mayor;
        double auxiliar=0.0;
        string numero;
        string aux; // Variable donde se guardan las puntuaciones con nombre incluido

        size_t pos;


        /* Abriendo un fichero para lectura */

        ifstream input("scores.txt", ios::in); //fichero de lectura en modo texto

        if(!input)
        {

            try    //Excepcion

            {
              throw 2;
            }


            catch (int i)
              {
                    cerr << "Error opening input file" << endl;
              }
        }


        if (input.is_open())
        {
            while (!input.eof())
            {
                getline(input, aux);    // Guardo cada linea del fichero en la variable aux

                if (aux!= "SCORES")
                {
                    pos= aux.find(":");    //Busco la posicion donde se encuentran los dos puntos

                    numero= aux.substr(pos+1);  // Quito todo lo anterior a ":" y me quedo solo con la parte numerica

                    mayor= atof(numero.c_str());  //Numero lo paso a char y lo paso a double

                    if (mayor > auxiliar)
                    {
                        auxiliar= mayor;       //Solo guardo el valor mas alto en la variable auxiliar
                    }
                }

            }
        }

        Highscore=auxiliar;
       //Cerramos fichero
        input.close();

    }
