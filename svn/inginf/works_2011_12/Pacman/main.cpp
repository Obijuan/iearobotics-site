#include "bonus.h"
#include "coin.h"
#include "enemy.h"
#include "life.h"
#include "pacman.h"
#include "wall.h"
#include "objectgl.h"
#include "score.h"
#include "text.h"

#include <GL/glut.h>
#include <GL/glu.h>
#include <GL/gl.h>

#include <vector>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <string>
#include <string.h>
#include <time.h>
#include "math.h"

using namespace std;

void clearWorld(vector<ObjectGL*> & mundo);//clear all allocated memory
void initializeWorld(int nivel); //creates the world en función del nivel
void initializeGame();
void OnDraw(void);  //it will be called when the screen needs to be redrawn
void OnTimer(int value); //it will be called with a timer
void OnKeyboard(int key, int x, int y); //when a key is pressed
void Keyboard(unsigned char key2,int x, int y);

void Bienvenida();
void Muros(bool color,float R, float G, float B );
void Monedas();

void changeIsGood(int nivel);     // Función para redibujar el mundo según el nivel en el que estemos

int times=0; // inicialización de una variable para el tiempo de los bonus
int nivel=1; // inicializanción de la variable de nivel


vector<ObjectGL*> world;


/*******************************************************************************/
/*-------------------------------- M A I N ------------------------------------*/
/*******************************************************************************/

int main(int argcp, char *argv[])
{

        Bienvenida(); // Da la bienvenida al jugador

    // Pedimos el nombre
        cout << "Introduzca su nombre de jugador" <<endl;
        string nombre;
        cin >> nombre;

    // Creamos el mundo en OpenGL
         glutInit(&argcp, argv);
         glutInitWindowSize(800,600);
         glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
         glutInitWindowPosition(300, 200);   //Posicion en la pantalla
         glutCreateWindow("PACMAN");
         glutDisplayFunc(OnDraw);
         glutSpecialFunc(OnKeyboard);         
         glutKeyboardFunc(Keyboard);

         initializeGame(); //
         initializeWorld(nivel); // Iniciamos el mundo en OpenGL

         glutTimerFunc(5,OnTimer,0);

         ((world)[0])->SetName(nombre);    // Pasamos el nombre a la clase Score para que lo guarde en archivo
         ((world)[0])->FicherosEntrada();  //Funcion para poder tener el highscore

         glutMainLoop();

         return 0;

} // end main

/*******************************************************************************/

void initializeGame()
{
    cout<< "Inicializando juego (initializeGame)"<<endl;
    //SCORE (wolrd[0])
        ObjectGL* marcador= new Score(725,550,0,0,&world);
        world.push_back(marcador);

    // LIFE SCORE (wolrd[1])
        ObjectGL* vidas = new Life(40,50,40,40,3,&world);
        world.push_back(vidas);

    // MR PACMAN (world[2])
         ObjectGL* comecocos = new PacMan(400,50,&world);
         comecocos->setHeight(40);
         comecocos->setWidth(40);
         world.push_back(comecocos);

}

/*******************************************************************************/

void initializeWorld(int nivel)
{
   cout<< " 1. Inicializando mundo (initializeWorld)"<<endl;
    //MAZE WALLS (PAREDES DEL LABERINTO)
         //variables utilizadas
         float R,G,B;
         if (nivel==1)
         {
             cout<< "Ejecutando initializeWorld nivel 1" <<endl;
             cout<< "Numero de Monedas: " <<((world)[0])->GetNumMonedas() << endl;
             R=1.0; G=1.0; B=1.0;

             Muros(true,R,G,B); // Función que dibuja los muros de un color dado
             Monedas(); // Función que dibuja las monedas

             ObjectGL* letra1= new Text(725,250,'N',&world);
             world.push_back(letra1);
             ObjectGL* letra2= new Text(740,250,'i',&world);
             world.push_back(letra2);
             ObjectGL* letra3= new Text(745,250,'v',&world);
             world.push_back(letra3);
             ObjectGL* letra4= new Text(755,250,'e',&world);
             world.push_back(letra4);
             ObjectGL* letra5= new Text(765,250,'l',&world);
             world.push_back(letra5);
             ObjectGL* letra6= new Text(775,250,':',&world);
             world.push_back(letra6);
             ObjectGL* letra7= new Text(785,250,'1',&world);
             world.push_back(letra7);

             //MURO ESPECIAL
                  cout<< " 2. Constryendo muro especial"<<endl;
                  ObjectGL* center_SquareUpCENTER = new Wall(400,355,60,10,true,&world);
                  world.push_back(center_SquareUpCENTER);

            // BONUS
                  //There are 6 bonus on the screen
                  // Y = 550
                  cout<< " 3. Dibujando Bonus"<<endl;
                  ObjectGL* bonus1 = new Bonus(125,550,20,20,&world);
                  world.push_back(bonus1);
                  ObjectGL* bonus2 = new Bonus(675,550,20,20,&world);
                  world.push_back(bonus2);
                  // Y = 300
                  ObjectGL* bonus3 = new Bonus(200,300,20,20,&world);
                  world.push_back(bonus3);
                  ObjectGL* bonus4 = new Bonus(600,300,20,20,&world);
                  world.push_back(bonus4);
                  // Y = 50
                  ObjectGL* bonus5 = new Bonus(125,50,20,20,&world);
                  world.push_back(bonus5);
                  ObjectGL* bonus6 = new Bonus(675,50,20,20,&world);
                  world.push_back(bonus6);


           // TEXT
                   cout<< " 4. Dibujando Texto PACMAN"<<endl;
                   ObjectGL* texto1= new Text(34,510,'P',&world);
                   world.push_back(texto1);
                   ObjectGL* texto2= new Text(32,480,'A',&world);
                   world.push_back(texto2);
                   ObjectGL* texto3= new Text(30,450,'C',&world);
                   world.push_back(texto3);
                   ObjectGL* texto4= new Text(30,420,'M',&world);
                   world.push_back(texto4);
                   ObjectGL* texto5= new Text(32,390,'A',&world);
                   world.push_back(texto5);
                   ObjectGL* texto6= new Text(32,360,'N',&world);
                   world.push_back(texto6);



            // THE GHOSTS
                   cout<< " 5. Dibujando Fantasmas"<<endl;
                   ObjectGL* ghost = new Enemy(400,400,40,40,0,&world);
                   world.push_back(ghost);

                   ObjectGL* ghost1 = new Enemy(400,300,40,40,1,&world);
                   world.push_back(ghost1);
                   ObjectGL* ghost2 = new Enemy(450,300,40,40,2,&world);
                   world.push_back(ghost2);
                   ObjectGL* ghost3 = new Enemy(350,300,40,40,3,&world);
                   world.push_back(ghost3);

                   cout << "Tamaño del vector: " << world.size() <<endl;

         }

         if (nivel==2)
         {
            cout<< "Ejecutando initializeWorld nivel 2" <<endl;
            cout<< "Numero de Monedas: " <<((world)[0])->GetNumMonedas() << endl;

            R=0.0; G=0.0; B=1.0;

             Muros(true,R,G,B); // Función que dibuja los muros de un color dado
             Monedas(); // Función que dibuja las monedas

             ObjectGL* letra1= new Text(725,250,'N',&world);
             world.push_back(letra1);
             ObjectGL* letra2= new Text(740,250,'i',&world);
             world.push_back(letra2);
             ObjectGL* letra3= new Text(745,250,'v',&world);
             world.push_back(letra3);
             ObjectGL* letra4= new Text(755,250,'e',&world);
             world.push_back(letra4);
             ObjectGL* letra5= new Text(765,250,'l',&world);
             world.push_back(letra5);
             ObjectGL* letra6= new Text(775,250,':',&world);
             world.push_back(letra6);
             ObjectGL* letra7= new Text(785,250,'2',&world);
             world.push_back(letra7);


             ObjectGL* letra8= new Text(725,200,'A',&world);
             world.push_back(letra8);
             ObjectGL* letra9= new Text(740,200,'n',&world);
             world.push_back(letra9);
             ObjectGL* letra10= new Text(750,200,'i',&world);
             world.push_back(letra10);
             ObjectGL* letra11= new Text(755,200,'m',&world);
             world.push_back(letra11);
             ObjectGL* letra12= new Text(765,200,'o',&world);
             world.push_back(letra12);

             //MURO ESPECIAL
                  cout<< " 2. Constryendo muro especial"<<endl;
                  ObjectGL* center_SquareUpCENTER = new Wall(400,355,60,10,true,&world);
                  world.push_back(center_SquareUpCENTER);

            // BONUS
                  //There are 6 bonus on the screen
                  // Y = 550
                  cout<< " 3. Dibujando Bonus"<<endl;
                  ObjectGL* bonus1 = new Bonus(125,550,20,20,&world);
                  world.push_back(bonus1);
                  ObjectGL* bonus2 = new Bonus(675,550,20,20,&world);
                  world.push_back(bonus2);
                  // Y = 300
                  ObjectGL* bonus3 = new Bonus(200,300,20,20,&world);
                  world.push_back(bonus3);
                  ObjectGL* bonus4 = new Bonus(600,300,20,20,&world);
                  world.push_back(bonus4);
                  // Y = 50
                  ObjectGL* bonus5 = new Bonus(125,50,20,20,&world);
                  world.push_back(bonus5);
                  ObjectGL* bonus6 = new Bonus(675,50,20,20,&world);
                  world.push_back(bonus6);


           // TEXT
                   cout<< " 4. Dibujando Texto PACMAN"<<endl;
                   ObjectGL* texto1= new Text(34,510,'P',&world);
                   world.push_back(texto1);
                   ObjectGL* texto2= new Text(32,480,'A',&world);
                   world.push_back(texto2);
                   ObjectGL* texto3= new Text(30,450,'C',&world);
                   world.push_back(texto3);
                   ObjectGL* texto4= new Text(30,420,'M',&world);
                   world.push_back(texto4);
                   ObjectGL* texto5= new Text(32,390,'A',&world);
                   world.push_back(texto5);
                   ObjectGL* texto6= new Text(32,360,'N',&world);
                   world.push_back(texto6);



            // THE GHOSTS
                   cout<< " 5. Dibujando Fantasmas"<<endl;
                   ObjectGL* ghost = new Enemy(400,400,40,40,0,&world);
                   world.push_back(ghost);

                   ObjectGL* ghost1 = new Enemy(400,300,40,40,1,&world);
                   world.push_back(ghost1);
                   ObjectGL* ghost2 = new Enemy(450,300,40,40,2,&world);
                   world.push_back(ghost2);
                   ObjectGL* ghost3 = new Enemy(350,300,40,40,3,&world);
                   world.push_back(ghost3);

                   cout << "Tamaño del vector: " << world.size() <<endl;

         }





}

void clearWorld(vector<ObjectGL*> & mundo)
{

    cout<< "Ejecutando clearWorld"<<endl;
    cout << "Tamaño del vector: " << world.size() <<endl;
    world.erase(world.begin()+3, world.begin() + ( world.size() ) );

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

/*******************************************************************************/
void OnTimer(int value)
{


        glutTimerFunc(20,OnTimer,0); //set again the timer

        for(unsigned int i=0;i<world.size();i++)
        {
                 world[i]->simulate();
        }

        if( ((world)[2])->GetModeAttack() == true )
        {
            times++;
            int divisor;
            divisor = (400/nivel);

            if ( times == divisor )
            {
                cout << "--El divisor es: " << divisor <<endl;
                cout << "ModeAttack = false" <<endl;
                ((world)[2])->SetModeAttack(false);
                times=0;
            }
        }


        if (((world)[0])->GetNumMonedas() == 51)
        {
            ((world)[0])->SetNumMonedas(0); // Pone el NumMonedas a cero
            nivel+=1;
            cout << "--->Pasas al nivel: " << nivel <<endl;
            changeIsGood(nivel); // Cambia de nivel
        }



        glutPostRedisplay();
}
/*******************************************************************************/

void changeIsGood(int nivel)
{
   if (nivel == 3)
    {
        cout<< "Ejecutando changeIsGood para nivel=3"<<endl;
        clearWorld(world);
        cout<<"¡¡¡LO HICISTES, HAS GANADO!!! "<<endl;
        ((world)[0])->FicherosSalida(); // Se guarda la puntuacion
        exit(0);

    }

    if (nivel == 2)
    {
        cout<< "Ejecutando changeIsGood para nivel=2"<<endl;
        clearWorld(world);
        initializeWorld(nivel);


    }

} // end changeIsGood

/*******************************************************************************/

void Bienvenida()
{
    // Presentación
    cout << "---------------------------------------" <<endl;
    cout << "            Bienvenido                 " <<endl;
    cout << "              PacMan                   " <<endl;
    cout << "---------------------------------------" <<endl;
    cout << "Creado por Carmabyte" <<endl;
    cout << "Desarrolladores: María y Carlos" <<endl;
    // Fecha actual
    time_t rawtime;
    time ( &rawtime );
    cout << "La fecha actual es: " << ctime (&rawtime);
    cout << "---------------------------------------" <<endl;
    cout << "---------------------------------------" <<endl;
    cout << "|            Controles                |" <<endl;
    cout << "---------------------------------------" <<endl;
    cout << "|   Dirección: Flechas de teclado     |" <<endl;
    cout << "|    Para salir: teclas q o ESC       |" <<endl;
    cout << "---------------------------------------" <<endl;
}

void Muros(bool colores, float R, float G, float B )
{
    cout<< "Dibujando muros"<<endl;

    // WALLS OF THE EDGES OF SCREEN (PAREDES DE LOS BORDES DE PANTALLA)
            // FORRMAT: Wall(x, y, width, heigth, world)
            ObjectGL* wall_left = new Wall(88,300,colores, R,G,B,25,600,&world);
            world.push_back(wall_left);
            ObjectGL* wall_right = new Wall(712,300,colores, R,G,B,25,600,&world);
            world.push_back(wall_right);
            ObjectGL* wall_top = new Wall(400,590,colores, R,G,B,800,20,&world);
            world.push_back(wall_top);
            ObjectGL* wall_bottom = new Wall(400,10,colores, R,G,B,800,20,&world);
            world.push_back(wall_bottom);

    // Center Square
            ObjectGL* center_SquareUpLeft = new Wall(335,355,colores, R,G,B,70,25,&world);
            world.push_back(center_SquareUpLeft);
            ObjectGL* center_SquareUpRight = new Wall(465,355,colores, R,G,B,70,25,&world);
            world.push_back(center_SquareUpRight);
            ObjectGL* center_SquareBottom = new Wall(400,238,colores, R,G,B,200,25,&world);
            world.push_back(center_SquareBottom);
            ObjectGL* center_SquareRight = new Wall(488,300,colores, R,G,B,25,100,&world);
            world.push_back(center_SquareRight);
            ObjectGL* center_SquareLeft = new Wall(312,300,colores, R,G,B,25,100,&world);
            world.push_back(center_SquareLeft);
    /**************************************************************/
    // HORIZONTAL
        // horizontal Y = 512
            ObjectGL* wall_horizontal512_1 = new Wall(225,512,colores, R,G,B,150,20,&world);
            world.push_back(wall_horizontal512_1);
            ObjectGL* wall_horizontal512_2 = new Wall(575,512,colores, R,G,B,150,20,&world);
            world.push_back(wall_horizontal512_2);
        // symmetric horizontal Y = 88
            ObjectGL* wall_horizontal88_1 = new Wall(225,88,colores, R,G,B,150,20,&world);
            world.push_back(wall_horizontal88_1);
            ObjectGL* wall_horizontal88_2 = new Wall(575,88,colores, R,G,B,150,20,&world);
            world.push_back(wall_horizontal88_2);

        //horizontal Y = 462
            ObjectGL* wall_horizontal462_1 = new Wall(338,442,colores, R,G,B,75,25,&world);
            world.push_back(wall_horizontal462_1);
            ObjectGL* wall_horizontal462_2 = new Wall(462,442,colores, R,G,B,75,25,&world);
            world.push_back(wall_horizontal462_2);
        // symmetric horizontal Y = 162
            ObjectGL* wall_horizontal162_1 = new Wall(338,162,colores, R,G,B,75,25,&world);
            world.push_back(wall_horizontal162_1);
            ObjectGL* wall_horizontal162_2 = new Wall(462,162,colores, R,G,B,75,25,&world);
            world.push_back(wall_horizontal162_2);

        //horizontal Y = 388
            ObjectGL* wall_horizontal388_1 = new Wall(200,388,colores, R,G,B,100,25,&world);
            world.push_back(wall_horizontal388_1);
            ObjectGL* wall_horizontal388_2 = new Wall(600,388,colores, R,G,B,100,25,&world);
            world.push_back(wall_horizontal388_2);
        // symmetric horizontal Y = 212
            ObjectGL* wall_horizontal212_1 = new Wall(200,212,colores, R,G,B,100,25,&world);
            world.push_back(wall_horizontal212_1);
            ObjectGL* wall_horizontal212_2 = new Wall(600,212,colores, R,G,B,100,25,&world);
            world.push_back(wall_horizontal212_2);

        //horizontal Y = 300 (medium)
            ObjectGL* wall_horizontal300_1 = new Wall(125,300,colores, R,G,B,98,50,&world);
            world.push_back(wall_horizontal300_1);
            ObjectGL* wall_horizontal300_2 = new Wall(675,300,colores, R,G,B,98,50,&world);
            world.push_back(wall_horizontal300_2);
            ObjectGL* wall_horizontal300_3 = new Wall(237,300,colores, R,G,B,25,50,&world);
            world.push_back(wall_horizontal300_3);
            ObjectGL* wall_horizontal300_4 = new Wall(562,300,colores, R,G,B,25,50,&world);
            world.push_back(wall_horizontal300_4);

    /**************************************************************/
    //VERTICAL
        //vertical Y = 425
            ObjectGL* wall_vertical425_1 = new Wall(162,425,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical425_1);
            ObjectGL* wall_vertical425_2 = new Wall(638,425,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical425_2);
        // simetric vertical Y = 175
            ObjectGL* wall_vertical175_1 = new Wall(162,175,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical175_1);
            ObjectGL* wall_vertical175_2 = new Wall(638,175,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical175_2);

        //vertical Y = 477
            ObjectGL* wall_vertical477_1 = new Wall(237,477,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical477_1);
            ObjectGL* wall_vertical477_2 = new Wall(562,477,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical477_2);
        // simetric vertical Y = 123
            ObjectGL* wall_vertical123_1 = new Wall(237,123,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical123_1);
            ObjectGL* wall_vertical123_2 = new Wall(562,123,colores, R,G,B,25,50,&world);
            world.push_back(wall_vertical123_2);

        //vertical Y = 488
            ObjectGL* wall_vertical488_1 = new Wall(363,488,colores, R,G,B,25,75,&world);
            world.push_back(wall_vertical488_1);
            ObjectGL* wall_vertical488_2 = new Wall(437,488,colores, R,G,B,25,75,&world);
            world.push_back(wall_vertical488_2);
        // simetric vertical Y = 114
            ObjectGL* wall_vertical114_1 = new Wall(363,114,colores, R,G,B,25,75,&world);
            world.push_back(wall_vertical114_1);
            ObjectGL* wall_vertical114_2 = new Wall(437,114,colores, R,G,B,25,75,&world);
            world.push_back(wall_vertical114_2);
}

void Monedas()
{
    cout<< "Dibujando monedas"<<endl;

    bool cogida=false;
       //There are 51 coins on the screen
             // Y = 550

             ObjectGL* moneda1 = new Coin(200,550,15,15,cogida,&world);
             world.push_back(moneda1);
             ObjectGL* moneda2 = new Coin(275,550,15,15,cogida,&world);
             world.push_back(moneda2);
             ObjectGL* moneda3 = new Coin(400,550,15,15,cogida,&world);
             world.push_back(moneda3);
             ObjectGL* moneda4 = new Coin(525,550,15,15,cogida,&world);
             world.push_back(moneda4);
             ObjectGL* moneda5 = new Coin(600,550,15,15,cogida,&world);
             world.push_back(moneda5);
             ObjectGL* moneda6 = new Coin(325,550,15,15,cogida,&world);
             world.push_back(moneda6);
             ObjectGL* moneda7 = new Coin(475,550,15,15,cogida,&world);
             world.push_back(moneda7);
             // Y = 475
             ObjectGL* moneda8 = new Coin(125,475,15,15,cogida,&world);
             world.push_back(moneda8);
             ObjectGL* moneda9 = new Coin(200,475,15,15,cogida,&world);
             world.push_back(moneda9);
             ObjectGL* moneda10 = new Coin(275,475,15,15,cogida,&world);
             world.push_back(moneda10);
             ObjectGL* moneda11 = new Coin(400,475,15,15,cogida,&world);
             world.push_back(moneda11);
             ObjectGL* moneda12 = new Coin(525,475,15,15,cogida,&world);
             world.push_back(moneda12);
             ObjectGL* moneda13 = new Coin(600,475,15,15,cogida,&world);
             world.push_back(moneda13);
             ObjectGL* moneda14 = new Coin(675,475,15,15,cogida,&world);
             world.push_back(moneda14);
             ObjectGL* moneda13bis = new Coin(325,475,15,15,cogida,&world);
             world.push_back(moneda13bis);
             ObjectGL* moneda14bis = new Coin(475,475,15,15,cogida,&world);
             world.push_back(moneda14bis);
             // Y = 425
             ObjectGL* moneda15 = new Coin(125,425,15,15,cogida,&world);
             world.push_back(moneda15);
             ObjectGL* moneda16 = new Coin(200,425,15,15,cogida,&world);
             world.push_back(moneda16);
             ObjectGL* moneda17 = new Coin(275,425,15,15,cogida,&world);
             world.push_back(moneda17);
             ObjectGL* moneda18 = new Coin(400,425,15,15,cogida,&world);
             world.push_back(moneda18);
             ObjectGL* moneda19 = new Coin(525,425,15,15,cogida,&world);
             world.push_back(moneda19);
             ObjectGL* moneda20 = new Coin(600,425,15,15,cogida,&world);
             world.push_back(moneda20);
             ObjectGL* moneda21 = new Coin(675,425,15,15,cogida,&world);
             world.push_back(moneda21);
             // Y = 350
             ObjectGL* moneda22 = new Coin(125,350,15,15,cogida,&world);
             world.push_back(moneda22);
             ObjectGL* moneda23 = new Coin(200,350,15,15,cogida,&world);
             world.push_back(moneda23);
             ObjectGL* moneda24 = new Coin(275,350,15,15,cogida,&world);
             world.push_back(moneda24);
             ObjectGL* moneda25 = new Coin(525,350,15,15,cogida,&world);
             world.push_back(moneda25);
             ObjectGL* moneda26 = new Coin(600,350,15,15,cogida,&world);
             world.push_back(moneda26);
             ObjectGL* moneda27 = new Coin(675,350,15,15,cogida,&world);
             world.push_back(moneda27);

             // Simetric side
             // Y = 250
             ObjectGL* moneda28 = new Coin(125,250,15,15,cogida,&world);
             world.push_back(moneda28);
             ObjectGL* moneda29 = new Coin(200,250,15,15,cogida,&world);
             world.push_back(moneda29);
             ObjectGL* moneda30 = new Coin(275,250,15,15,cogida,&world);
             world.push_back(moneda30);
             ObjectGL* moneda31 = new Coin(525,250,15,15,cogida,&world);
             world.push_back(moneda31);
             ObjectGL* moneda32 = new Coin(600,250,15,15,cogida,&world);
             world.push_back(moneda32);
             ObjectGL* moneda33 = new Coin(675,250,15,15,cogida,&world);
             world.push_back(moneda33);
             // Y = 175
             ObjectGL* moneda34 = new Coin(125,175,15,15,cogida,&world);
             world.push_back(moneda34);
             ObjectGL* moneda35 = new Coin(200,175,15,15,cogida,&world);
             world.push_back(moneda35);
             ObjectGL* moneda36 = new Coin(275,175,15,15,cogida,&world);
             world.push_back(moneda36);
             ObjectGL* moneda37 = new Coin(400,175,15,15,cogida,&world);
             world.push_back(moneda37);
             ObjectGL* moneda38 = new Coin(525,175,15,15,cogida,&world);
             world.push_back(moneda38);
             ObjectGL* moneda39 = new Coin(600,175,15,15,cogida,&world);
             world.push_back(moneda39);
             ObjectGL* moneda40 = new Coin(675,175,15,15,cogida,&world);
             world.push_back(moneda40);
             // Y = 125
             ObjectGL* moneda41 = new Coin(125,125,15,15,cogida,&world);
             world.push_back(moneda41);
             ObjectGL* moneda42 = new Coin(200,125,15,15,cogida,&world);
             world.push_back(moneda42);
             ObjectGL* moneda43 = new Coin(275,125,15,15,cogida,&world);
             world.push_back(moneda43);
             ObjectGL* moneda44 = new Coin(400,125,15,15,cogida,&world);
             world.push_back(moneda44);
             ObjectGL* moneda45 = new Coin(525,125,15,15,cogida,&world);
             world.push_back(moneda45);
             ObjectGL* moneda46 = new Coin(600,125,15,15,cogida,&world);
             world.push_back(moneda46);
             ObjectGL* moneda47 = new Coin(675,125,15,15,cogida,&world);
             world.push_back(moneda47);
             ObjectGL* moneda48 = new Coin(325,125,15,15,cogida,&world);
             world.push_back(moneda48);
             ObjectGL* moneda49 = new Coin(475,125,15,15,cogida,&world);
             world.push_back(moneda49);

}

void OnKeyboard(int key, int x, int y)
{
         for (unsigned int i=0;i<world.size();i++){
                  world[i]->pressedKey(key);
         }


         glutPostRedisplay();
}


void Keyboard(unsigned char key2,int x, int y)
{
    switch (key2)
    {
        case 'q':
        case 27:
            exit (0);
    }

}

