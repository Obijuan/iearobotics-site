#include <GL/glut.h>
#include <iostream>
#include <fstream>
#include <stdio.h>
#include <string>
#include <stdlib.h>

#include <objdibujable.h>
#include <heroe.h>
#include <muro.h>
#include <flechas.h>
#include <vidas.h>
#include <atributos.h>
#include <trampa.h>
#include <malo.h>
#include <hechizo.h>
#include <gema.h>
#include <mensaje.h>

#include "SDL/SDL.h"          // SONIDO
#include "SDL/SDL_mixer.h"    // SONIDO


using namespace std;


void clearWorld(vector<ObjDibujable*> &mundo);          /// Borra el vector Mundo a partir de la posición 5 (Atributos y Muros exteriores siguen igual)
void clearAllWorld(vector<ObjDibujable*> & mundo);

void inicializaVentanaPrincipal();                      /// Crea los muros exteriores y los Atributos de tu héroe
void inicializaMundo(int map);                          /// Crea el resto del mundo
void OnDraw(void);                                      /// Redibujar todo
void OnTimer(int value);                                /// Temporizador
void OnKeyboardDown(unsigned char key, int x, int y);   /// Cada vez que se pulsa una tecla
void cambio_mapa(int &map);

void guardar();                                         /// Guarda el juego
void cargar(int& map);                                  /// Carga el juego


int win_x=800;  /// ANCHO de nuestro mapa de juego (solo mapa, no ventana total)
int win_y=600;  /// ALTURA de nuestro mapa de juego


int v_iniciales = 6; /// VIDAS INICIALES


int map=1;           /// MAPA INICIAL - MAPA 1


vector<ObjDibujable*> mundo;



/// ************************************************************************
/// ///////////// M A I N /////////////////////////////////////////////////
/// ************************************************************************


int main(int argc, char *argv[])
{

    string nombre;
    char menu='0';

    /// MÚSICA ------------------------------------------------------------

        //The music that will be played
        Mix_Music *music = NULL;



        //Initialize all SDL subsystems
        if( SDL_Init( SDL_INIT_EVERYTHING ) == -1 )
            {
                return false;
            }

        //Initialize SDL_mixer
        if( Mix_OpenAudio( 22050, MIX_DEFAULT_FORMAT, 2, 4096 ) == -1 )
            {
                return false;
            }

        //Load the music
        music = Mix_LoadMUS( "MonkeyIsland.mp3" );

        //Play the music
         if( Mix_PlayMusic( music, -1 ) == -1 )
            {
                return 1;
            }

     /// ---------------------------------------------------------------------------



         cout<<"****** Bienvenido a los bosques mágicos de HYRKANIA *******"<<endl;
         cout<<endl;

         cout<<"Escribe el nombre de tu heroe: "<<endl;
         cin>> nombre;
         cout<<"¿En serio? No, venga, piensa un nombre más épico:"<<endl;
         cin>> nombre;
         cout<<endl;

   while ((menu!='1')&&(menu!='4')){

         cout << "Que deseas hacer valiente "<< nombre <<"? Selecciona una de las siguientes opciones " << endl;
         cout << endl;
         cout << "[1] Crear pantalla de Juego. Nueva partida"<< endl;
         cout << "[2] Ver la Introducción"<<endl;
         cout << "[3] Ver el Tutorial" <<endl;
         cout << "[4] Salir"<<endl;
         cout << endl;
         cin >> menu;

         while (menu!='1' && menu!='2' && menu!='3' && menu!='4'){

             cerr << "Seleccion incorrecta. Seleccione una de las siguientes opciones." <<endl;
             cout << endl;
             cout << "Que deseas hacer "<< nombre <<"? Selecciona una de las siguientes opciones " << endl;
             cout << endl;
             cout << "[1] Crear pantalla de Juego. Nueva partida"<< endl;
             cout << "[2] Ver la Introducción"<<endl;
             cout << "[3] Ver el Tutorial" <<endl;
             cout << "[4] Salir"<<endl;
             cout << endl;
             cin >> menu;
             cout << endl;
         }

         switch (menu){

         case '1':{

             glutInit(&argc, argv);
             glutInitWindowPosition(20,20);
             glutInitWindowSize(1000,600);
             glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
             glutCreateWindow("HYRKANIA");

             glutDisplayFunc(OnDraw);

             glutKeyboardFunc(OnKeyboardDown);

             inicializaVentanaPrincipal();

             inicializaMundo(map);                          /// Carga mapa inicial (map)

             cout << "Comienza el MAPA "<< map << endl;     /// Indica en que mapa estas

             glutTimerFunc(5,OnTimer,0);                    /// Inicializa el temporizador
             glutMainLoop();



         }

         case '2':{

         /// INTRODUCCION

                     ifstream mi_introduccion("introduccion.txt",ios::out);      /// Declaro y abro el archivo.

                     if(!mi_introduccion){                                       /// Si no existe el archivo avisa del error.
                            cerr << "Imposible abrir el archivo: ¡No se encuentra el archivo donde está la introducción!" << endl;
                        }

                     while (mi_introduccion.good()){                             /// Mientras se pueda leer algo (sigue copiando texto en terminal).
                         char auxiliar;
                         auxiliar=mi_introduccion.get();
                         cout <<auxiliar;
                     }

                     /// Cerramos el fichero
                     mi_introduccion.close();
                     cout<<endl;

                break;

         }

         case '3':{

          /// TUTORIAL
                 ifstream mi_tutorial("tutorial.txt",ios::out);      /// Declaro y abro el archivo.

                 if(!mi_tutorial){                                   /// Si no existe el archivo avisa del error.
                     cerr << "Imposible abrir el archivo: ¡No se encuentra el archivo donde está el tutorial!" << endl;
                 }

                 while (mi_tutorial.good()){                         /// Mientras se pueda leer algo (sigue copiando texto en terminal).
                     char auxiliar;
                         auxiliar=mi_tutorial.get();
                         cout <<auxiliar;
                 }

              /// Cerramos el fichero
               mi_tutorial.close();
               cout<<endl;

            break;

         }
         case '4':{

             /// Salida del Juego
             cout<<"Que la fuerza te acompañe..."<<endl;
             break;
         }

         }


   }



    clearWorld(mundo);


    /// DESACTIVA MUSICA

               Mix_HaltMusic();
               Mix_FreeMusic( music );

               //Quit SDL_mixer
               Mix_CloseAudio();


    return 0;

}




/// ************************************************************************
/// ////////// FUNCIONES //////////////////////////////////////////////////
/// ************************************************************************

void inicializaVentanaPrincipal(){

/// /////////BARRA ATRIBUTOS  -  VIDA  - GEMAS
       ObjDibujable* atributos_heroe = new Atributos(v_iniciales,&mundo); /// v_iniciales definidas al principio del programa
       mundo.push_back(atributos_heroe);

/// /////////MUROS EXTERIORES de la Mamorra
       ObjDibujable* wall_left = new Muro(10, 300 ,20,win_y,&mundo); /// Muro lateral 20x600, colocado en posicion (10,300) que es la mitad de las dimensiones (el centro)
       mundo.push_back(wall_left);

       ObjDibujable* wall_right = new Muro(790,300,20,win_y,&mundo);
       mundo.push_back(wall_right);

       ObjDibujable* wall_top = new Muro(400,590,win_x,20,&mundo);/// Muro horizontal 800x20
       mundo.push_back(wall_top);

       ObjDibujable* wall_bottom = new Muro(400,10,win_x,20,&mundo);
       mundo.push_back(wall_bottom);

}


void inicializaMundo(int map){



 if( map==1){   /// /*  -----------------   MAPA : 1  -----------------  */

/// /////////OBJETOS TRAMPA:
       ObjDibujable* trampa_1 = new Trampa(1,400,480,&mundo); //Trampa 1 en la posición (400,500)
       trampa_1->setHeight(35);  //Dimension de la trampa
       trampa_1->setWidth(35);
       mundo.push_back(trampa_1);

       ObjDibujable* trampa_2 = new Trampa(1,615,350,&mundo); //Trampa 2 en la posición (400,500)
       trampa_2->setHeight(35);  //Dimension de la trampa
       trampa_2->setWidth(35);
       mundo.push_back(trampa_2);

/// /////////OBJETOS PUNTO DE VIDA:
       ObjDibujable* punto_vida_1 = new Vidas(400,300,&mundo); //Vida 1 en la posición (400,300)
       mundo.push_back(punto_vida_1);

       ObjDibujable* punto_vida_2 = new Vidas(600,200,&mundo); //Vida 2 en la posición (600,200)
       mundo.push_back(punto_vida_2);

       ObjDibujable* punto_vida_3 = new Vidas(600,400,&mundo); //Vida 2 en la posición (600,400)
       mundo.push_back(punto_vida_3);

/// /////////HEROE  ***  Dimension 30x30  -  Posicion Inicial 400x60
       ObjDibujable* mi_heroe = new Heroe(400,50,&mundo);
       mi_heroe->setHeight(30);  //Dimension del heroe
       mi_heroe->setWidth(30);
       mundo.push_back(mi_heroe);

/// /////////FLECHAS
       ObjDibujable* flechas = new Flechas(&mundo);
       mundo.push_back(flechas);

/// /////////MALO FINAL MAPA 1  ***  Dimension 40x40  -  Posicion Inicial 450x550 - Vidas de este malo = 5 - Tipo = 0

       ObjDibujable* malo_1 = new Malo(550,400,5,0, &mundo);
       malo_1->setHeight(40);  //Dimension del MALO
       malo_1->setWidth(40);
       mundo.push_back(malo_1);

/// /////////HECHIZOS

       ObjDibujable* hechizo_1 = new Hechizo(0,&mundo);
       mundo.push_back(hechizo_1);

       ObjDibujable* hechizo_2 = new Hechizo(1,&mundo);
       mundo.push_back(hechizo_2);

       ObjDibujable* hechizo_3 = new Hechizo(2,&mundo);
       mundo.push_back(hechizo_3);

       ObjDibujable* hechizo_4 = new Hechizo(3,&mundo);
       mundo.push_back(hechizo_4);


/// /////////GEMAS

       ObjDibujable* gema_1 = new Gema(400,540,&mundo);
       mundo.push_back(gema_1);

       ObjDibujable* gema_2 = new Gema(300,380,&mundo);
       mundo.push_back(gema_2);

       ObjDibujable* gema_3 = new Gema(480,400,&mundo);
       mundo.push_back(gema_3);


/// /////////MALOS  ***  Dimension 20x20 - Vidas de estos malos = 2 - Tipo = 2 y 3

       ObjDibujable* malo_2 = new Malo(50,550,2,2,&mundo);
       malo_2 ->setHeight(20);
       malo_2 ->setWidth(20);
       mundo.push_back(malo_2);

       ObjDibujable* malo_3 = new Malo(560,250,2,2,&mundo);
       malo_3 ->setHeight(20);
       malo_3 ->setWidth(20);
       mundo.push_back(malo_3);

       ObjDibujable* malo_4 = new Malo(350,150,2,3,&mundo);
       malo_4 ->setHeight(20);
       malo_4 ->setWidth(20);
       mundo.push_back(malo_4);

       ObjDibujable* malo_5 = new Malo(750,300,2,3,&mundo);
       malo_5 ->setHeight(20);
       malo_5 ->setWidth(20);
       mundo.push_back(malo_5);

       ObjDibujable* malo_6 = new Malo(320,400,2,2,&mundo);
       malo_6 ->setHeight(20);
       malo_6 ->setWidth(20);
       mundo.push_back(malo_6);




/// /////////MUROS INTERIORES de la Mamorra

     /*  -----------------   MAPA : 1  -----------------  */

        /* Esquema de los diferentes muros adjunto en la memoria */
        /* Estructura de los muros:(Centroide_x, Centroide_y, Dim_x, Dim_y) */

       ObjDibujable* wall_1 = new Muro(400,85,580,10,&mundo);
       mundo.push_back(wall_1);

       ObjDibujable* wall_2 = new Muro(65,300,10,440,&mundo);
       mundo.push_back(wall_2);

       ObjDibujable* wall_3 = new Muro(735,300,10,440,&mundo);
       mundo.push_back(wall_3);

       ObjDibujable* wall_4 = new Muro(115,275,10,390,&mundo);
       mundo.push_back(wall_4);

       ObjDibujable* wall_5 = new Muro(685,325,10,390,&mundo);
       mundo.push_back(wall_5);

       ObjDibujable* wall_6 = new Muro(400,515,580,10,&mundo);
       mundo.push_back(wall_6);

       ObjDibujable* wall_7 = new Muro(375,320,10,380,&mundo);
       mundo.push_back(wall_7);

       ObjDibujable* wall_8 = new Muro(425,395,10,150,&mundo);
       mundo.push_back(wall_8);

       ObjDibujable* wall_9 = new Muro(425,185,10,190,&mundo);
       mundo.push_back(wall_9);

       ObjDibujable* wall_10 = new Muro(530,325,220,10,&mundo);
       mundo.push_back(wall_10);

       ObjDibujable* wall_11 = new Muro(635,210,10,240,&mundo);
       mundo.push_back(wall_11);

       ObjDibujable* wall_12 = new Muro(635,420,10,100,&mundo);
       mundo.push_back(wall_12);

       ObjDibujable* wall_13 = new Muro(530,465,220,10,&mundo);
       mundo.push_back(wall_13);

       ObjDibujable* wall_14 = new Muro(165,300,10,340,&mundo);
       mundo.push_back(wall_14);

       ObjDibujable* wall_15 = new Muro(200,135,80,10,&mundo);
       mundo.push_back(wall_15);

       ObjDibujable* wall_16 = new Muro(240,265,10,270,&mundo);
       mundo.push_back(wall_16);

       ObjDibujable* wall_17 = new Muro(305,465,140,10,&mundo);
       mundo.push_back(wall_17);

       ObjDibujable* wall_18= new Muro(310,320,130,10,&mundo);
       mundo.push_back(wall_18);

       ObjDibujable* wall_19= new Muro(530,550,10,60,&mundo);
       mundo.push_back(wall_19);

     /*  ------------------------------------------------  */
}


 if (map==2){  /// /*  -----------------   MAPA : 2  -----------------  */

/// /////////OBJETOS TRAMPA:
       ObjDibujable* trampa_1 = new Trampa(1,330,170,&mundo); //Trampa 1 en la posición (330,170)
       trampa_1->setHeight(35);  //Dimension de la trampa
       trampa_1->setWidth(35);
       mundo.push_back(trampa_1);

       ObjDibujable* trampa_2 = new Trampa(1,170,380,&mundo); //Trampa 2 en la posición (170,380)
       trampa_2->setHeight(35);  //Dimension de la trampa
       trampa_2->setWidth(35);
       mundo.push_back(trampa_2);

/// /////////OBJETOS PUNTO DE VIDA:
       ObjDibujable* punto_vida_1 = new Vidas(450,550,&mundo); //Vida 1 en la posición (450,550)
       mundo.push_back(punto_vida_1);

       ObjDibujable* punto_vida_2 = new Vidas(700,50,&mundo); //Vida 2 en la posición (700,50)
       mundo.push_back(punto_vida_2);

       ObjDibujable* punto_vida_3 = new Vidas(120,280,&mundo); //Vida 2 en la posición (120,200)
       mundo.push_back(punto_vida_3);

/// /////////HEROE  ***  Dimension 30x30  -  Posicion Inicial 400x60
       ObjDibujable* mi_heroe = new Heroe(400,50,&mundo);
       mi_heroe->setHeight(30);  //Dimension del heroe
       mi_heroe->setWidth(30);
       mundo.push_back(mi_heroe);

/// /////////FLECHAS
       ObjDibujable* flechas = new Flechas(&mundo);
       mundo.push_back(flechas);


/// /////////MALO FINAL MAPA 2  ***  Dimension 40x40  -  Posicion Inicial 700x500 - Vidas de este malo = 5 - Tipo = 1

       ObjDibujable* malo_1 = new Malo(700,500,5,1,&mundo);
       malo_1->setHeight(40);  //Dimension del MALO
       malo_1->setWidth(40);
       mundo.push_back(malo_1);


    /// /////////HECHIZOS

              ObjDibujable* hechizo_1 = new Hechizo(0,&mundo);
              mundo.push_back(hechizo_1);

              ObjDibujable* hechizo_2 = new Hechizo(1,&mundo);
              mundo.push_back(hechizo_2);

              ObjDibujable* hechizo_3 = new Hechizo(2,&mundo);
              mundo.push_back(hechizo_3);

              ObjDibujable* hechizo_4 = new Hechizo(3,&mundo);
              mundo.push_back(hechizo_4);


     /// /////////GEMAS

              ObjDibujable* gema_1 = new Gema(430,230,&mundo);
              mundo.push_back(gema_1);

              ObjDibujable* gema_2 = new Gema(600,480,&mundo);
              mundo.push_back(gema_2);

              ObjDibujable* gema_3 = new Gema(220,380,&mundo);
              mundo.push_back(gema_3);


    /// /////////MALOS  ***  Dimension 20x20 - Vidas de este malo = 2 - Tipo = 2 y 3

       ObjDibujable* malo_2 = new Malo(550,170,2,2,&mundo);
       malo_2->setHeight(20);  //Dimension del MALO
       malo_2->setWidth(20);
       mundo.push_back(malo_2);

       ObjDibujable* malo_3 = new Malo(250,120,2,3,&mundo);
       malo_3->setHeight(20);  //Dimension del MALO
       malo_3->setWidth(20);
       mundo.push_back(malo_3);

       ObjDibujable* malo_4 = new Malo(180,320,2,3,&mundo);
       malo_4->setHeight(20);  //Dimension del MALO
       malo_4->setWidth(20);
       mundo.push_back(malo_4);

       ObjDibujable* malo_5 = new Malo(650,60,2,2,&mundo);
       malo_5->setHeight(20);  //Dimension del MALO
       malo_5->setWidth(20);
       mundo.push_back(malo_5);

       ObjDibujable* malo_6 = new Malo(430,500,2,2,&mundo);
       malo_6->setHeight(20);  //Dimension del MALO
       malo_6->setWidth(20);
       mundo.push_back(malo_6);

       ObjDibujable* malo_7 = new Malo(250,470,2,3,&mundo);
       malo_7->setHeight(20);  //Dimension del MALO
       malo_7->setWidth(20);
       mundo.push_back(malo_7);

       ObjDibujable* malo_8 = new Malo(400,300,2,3,&mundo);
       malo_8->setHeight(20);  //Dimension del MALO
       malo_8->setWidth(20);
       mundo.push_back(malo_8);



/// /////////MUROS INTERIORES de la Mamorra

    /*  -----------------   MAPA : 2  -----------------  */

        /* Esquema de los diferentes muros adjunto en la memoria */
        /* Estructura de los muros:(Centroide_x, Centroide_y, Dim_x, Dim_y) */

       ObjDibujable* muro_1 = new Muro(305,75,10,150,&mundo);
       mundo.push_back(muro_1);

       ObjDibujable* muro_2 = new Muro(495,150,10,300,&mundo);
       mundo.push_back(muro_2);

       ObjDibujable* muro_3 = new Muro(445,205,90,10,&mundo);
       mundo.push_back(muro_3);

       ObjDibujable* muro_4 = new Muro(300,195,120,10,&mundo);
       mundo.push_back(muro_4);

       ObjDibujable* muro_5 = new Muro(355,165,10,50,&mundo);
       mundo.push_back(muro_5);

       ObjDibujable* muro_6 = new Muro(540,105,80,10,&mundo);
       mundo.push_back(muro_6);

       ObjDibujable* muro_7 = new Muro(615,35,10,30,&mundo);
       mundo.push_back(muro_7);

       ObjDibujable* muro_8 = new Muro(720,105,120,10,&mundo);
       mundo.push_back(muro_8);

       ObjDibujable* muro_9 = new Muro(585,130,10,60,&mundo);
       mundo.push_back(muro_9);

       ObjDibujable* muro_10 = new Muro(630,165,100,10,&mundo);
       mundo.push_back(muro_10);

       ObjDibujable* muro_11 = new Muro(705,225,150,10,&mundo);
       mundo.push_back(muro_11);

       ObjDibujable* muro_12 = new Muro(715,285,10,110,&mundo);
       mundo.push_back(muro_12);

       ObjDibujable* muro_13 = new Muro(235,220,10,160,&mundo);
       mundo.push_back(muro_13);

       ObjDibujable* muro_14 = new Muro(405,240,10,80,&mundo);
       mundo.push_back(muro_14);

       ObjDibujable* muro_15 = new Muro(350,275,100,10,&mundo);
       mundo.push_back(muro_15);

       ObjDibujable* muro_16 = new Muro(95,125,150,10,&mundo);
       mundo.push_back(muro_16);

       ObjDibujable* muro_17 = new Muro(175,100,10,60,&mundo);
       mundo.push_back(muro_17);

       ObjDibujable* muro_18 = new Muro(160,65,40,10,&mundo);
       mundo.push_back(muro_18);

       ObjDibujable* muro_19 = new Muro(145,225,170,10,&mundo);
       mundo.push_back(muro_19);

       ObjDibujable* muro_20 = new Muro(365,345,350,10,&mundo);
       mundo.push_back(muro_20);

       ObjDibujable* muro_21 = new Muro(545,285,10,130,&mundo);
       mundo.push_back(muro_21);

       ObjDibujable* muro_22 = new Muro(590,295,90,10,&mundo);
       mundo.push_back(muro_22);

       ObjDibujable* muro_23 = new Muro(635,340,10,100,&mundo);
       mundo.push_back(muro_23);

       ObjDibujable* muro_24 = new Muro(680,385,100,10,&mundo);
       mundo.push_back(muro_24);

       ObjDibujable* muro_25 = new Muro(675,455,230,10,&mundo);
       mundo.push_back(muro_25);

       ObjDibujable* muro_26 = new Muro(565,495,10,70,&mundo);
       mundo.push_back(muro_26);

       ObjDibujable* muro_27 = new Muro(610,525,80,10,&mundo);
       mundo.push_back(muro_27);

       ObjDibujable* muro_28 = new Muro(505,505,10,150,&mundo);
       mundo.push_back(muro_28);

       ObjDibujable* muro_29 = new Muro(470,425,80,10,&mundo);
       mundo.push_back(muro_29);

       ObjDibujable* muro_30 = new Muro(435,385,10,80,&mundo);
       mundo.push_back(muro_30);

       ObjDibujable* muro_31 = new Muro(65,305,10,150,&mundo);
       mundo.push_back(muro_31);

       ObjDibujable* muro_32 = new Muro(35,305,50,10,&mundo);
       mundo.push_back(muro_32);

       ObjDibujable* muro_33 = new Muro(105,385,90,10,&mundo);
       mundo.push_back(muro_33);

       ObjDibujable* muro_34 = new Muro(265,385,10,75,&mundo);
       mundo.push_back(muro_34);

       ObjDibujable* muro_35 = new Muro(195,390,10,100,&mundo);
       mundo.push_back(muro_35);

       ObjDibujable* muro_36 = new Muro(350,455,80,10,&mundo);
       mundo.push_back(muro_36);

       ObjDibujable* muro_37= new Muro(385,485,10,70,&mundo);
       mundo.push_back(muro_37);

       ObjDibujable* muro_38 = new Muro(365,425,10,50,&mundo);
       mundo.push_back(muro_38);

       ObjDibujable* muro_39= new Muro(255,550,10,60,&mundo);
       mundo.push_back(muro_39);

       ObjDibujable* muro_40 = new Muro(295,525,70,10,&mundo);
       mundo.push_back(muro_40);

       ObjDibujable* muro_41= new Muro(60,465,80,10,&mundo);
       mundo.push_back(muro_41);

       ObjDibujable* muro_42 = new Muro(105,485,10,50,&mundo);
       mundo.push_back(muro_42);

       ObjDibujable* muro_43 = new Muro(150,495,100,10,&mundo);
       mundo.push_back(muro_43);


    /// //////COMPUERTA

       ObjDibujable* compuerta_1 = new Trampa(2,520,205,&mundo);
       compuerta_1->setHeight(10);  //Dimension de la trampa
       compuerta_1->setWidth(30);
       mundo.push_back(compuerta_1);


    /*  ------------------------------------------------  */


    }

 if (map==3){ /// /*  -----------------   MAPA : 3  -----------------  */

/// /////////OBJETOS TRAMPA:
       ObjDibujable* trampa_1 = new Trampa(1,330,170,&mundo); //Trampa 1 en la posición (330,170)
       trampa_1->setHeight(35);  //Dimension de la trampa
       trampa_1->setWidth(35);
       mundo.push_back(trampa_1);

       /// /* Compresor de Basura */
       ObjDibujable* trampa_3 = new Trampa(3,400,590,&mundo);
       trampa_3->setHeight(10);  //Dimension de la trampa
       trampa_3->setWidth(800);
       mundo.push_back(trampa_3);


/// /////////OBJETOS PUNTO DE VIDA:
       ObjDibujable* punto_vida_1 = new Vidas(400,200,&mundo); //Vida 1 en la posición (400,200)
       mundo.push_back(punto_vida_1);

       ObjDibujable* punto_vida_2 = new Vidas(700,50,&mundo); //Vida 2 en la posición (700,50)
       mundo.push_back(punto_vida_2);

       ObjDibujable* punto_vida_3 = new Vidas(120,280,&mundo); //Vida 2 en la posición (120,280)
       mundo.push_back(punto_vida_3);

/// /////////HEROE  ***  Dimension 30x30  -  Posicion Inicial 400x60
       ObjDibujable* mi_heroe = new Heroe(400,50,&mundo);
       mi_heroe->setHeight(30);  //Dimension del heroe
       mi_heroe->setWidth(30);
       mundo.push_back(mi_heroe);

/// /////////FLECHAS
       ObjDibujable* flechas = new Flechas(&mundo);
       mundo.push_back(flechas);


/// /////////MALO FINAL MAPA 3  ***  Dimension 60x60  -  Posicion Inicial 400x300 - Vidas de este malo = 10 - Tipo = 4

       ObjDibujable* malo_1 = new Malo(400,300,10,4,&mundo);
       malo_1->setHeight(60);  //Dimension del MALO
       malo_1->setWidth(60);
       mundo.push_back(malo_1);


/// /////////HECHIZOS

        ObjDibujable* hechizo_1 = new Hechizo(0,&mundo);
        mundo.push_back(hechizo_1);

        ObjDibujable* hechizo_2 = new Hechizo(1,&mundo);
        mundo.push_back(hechizo_2);

        ObjDibujable* hechizo_3 = new Hechizo(2,&mundo);
        mundo.push_back(hechizo_3);

        ObjDibujable* hechizo_4 = new Hechizo(3,&mundo);
        mundo.push_back(hechizo_4);

    /*  ------------------------------------------------  */
 }

if(map==4){   /// /*  -----------------   MAPA : 4  ---- FIN ---¡GANASTE!----------  */


/// /////////OBJETOS PUNTO DE VIDA:
       ObjDibujable* punto_vida_1 = new Vidas(350,350,&mundo); //Vida 1 en la posición (350,350)
       mundo.push_back(punto_vida_1);

       ObjDibujable* punto_vida_2 = new Vidas(350,250,&mundo);
       mundo.push_back(punto_vida_2);

       ObjDibujable* punto_vida_3 = new Vidas(450,350,&mundo);
       mundo.push_back(punto_vida_3);

       ObjDibujable* punto_vida_4 = new Vidas(450,250,&mundo);
       mundo.push_back(punto_vida_4);

       ObjDibujable* punto_vida_5 = new Vidas(400,250,&mundo);
       mundo.push_back(punto_vida_5);

       ObjDibujable* punto_vida_6 = new Vidas(400,350,&mundo);
       mundo.push_back(punto_vida_6);

       ObjDibujable* punto_vida_7 = new Vidas(350,300,&mundo);
       mundo.push_back(punto_vida_7);

       ObjDibujable* punto_vida_8 = new Vidas(450,300,&mundo);
       mundo.push_back(punto_vida_8);

/// /////////HEROE  ***  Dimension 30x30  -  Posicion Inicial 400x60
       ObjDibujable* mi_heroe = new Heroe(400,300,&mundo);
       mi_heroe->setHeight(30);  //Dimension del heroe
       mi_heroe->setWidth(30);
       mundo.push_back(mi_heroe);

/// /////////MENSAJE

       ObjDibujable* mensaje_1 = new Mensaje(320,430,1,&mundo);
       mundo.push_back(mensaje_1);

       ObjDibujable* mensaje_2 = new Mensaje(60,150,2,&mundo);
       mundo.push_back(mensaje_2);


/// /////////GEMAS

       ObjDibujable* gema_1 = new Gema(285,100,&mundo);
       mundo.push_back(gema_1);

       ObjDibujable* gema_2 = new Gema(335,100,&mundo);
        mundo.push_back(gema_2);

       ObjDibujable* gema_3 = new Gema(385,100,&mundo);
       mundo.push_back(gema_3);

       ObjDibujable* gema_4 = new Gema(435,100,&mundo);
       mundo.push_back(gema_4);

       ObjDibujable* gema_5 = new Gema(485,100,&mundo);
        mundo.push_back(gema_5);


    }
}





/**
 * @brief Funcion que borra el vector mundo a partir de la posicion 5 (pantalla de juego menos Atributos y muros exteriores)
 * @param mundo: vector de punteros de la clase ObjDibujable
 */
void clearWorld(vector<ObjDibujable*> & mundo){

    mundo.erase(mundo.begin()+5,mundo.begin()+ (mundo.size()) );

}



/**
 * @brief Funcion que borra todo el vector mundo
 * @param mundo: vector de punteros de la clase ObjDibujable
 */
void clearAllWorld(vector<ObjDibujable*> & mundo){

    mundo.erase(mundo.begin(),mundo.begin()+(mundo.size()) );

}



/**
 * @brief Funcion llama a todas las funciones de dibujar de los objetos (DibujaGL)
 * @param mundo: Vector de punteros de la clase ObjDibujable
 */
void OnDraw(void)
{

         /// Borrado de la pantalla
         glClear(GL_COLOR_BUFFER_BIT );
         glClearColor(0.0,0.0,0.0,0.0);
         glClear(GL_DEPTH_BUFFER_BIT);

         /// Para definir el punto de vista
         glMatrixMode(GL_MODELVIEW);
         glLoadIdentity();

         gluOrtho2D(0,1000,0,600);


         for(unsigned int i=0;i<mundo.size();i++)
         {
                  mundo[i]->DibujaGL();
                     glFlush();
         }


        glutSwapBuffers();
}


/**
 * @brief Funcion del TEMPORIZADOR. Se encarga de llamar a las funciones de simulacion de los objetos para temporizar los turnos del juego
 */
void OnTimer(int value)
{

    glutTimerFunc(20,OnTimer,0); /// Temporizador de Turnos cada 20 ms

        for(unsigned int i=0;i<mundo.size();i++)
        {
            mundo[i]->simular(); /// Llamada a las funciones de simulacion
        }

        /// Comprobacion para el cambio de mapas
        if ((map!=3) &&((mundo[12]->getEstadoMalo())==false) && ((mundo[0]->getGemas())>2)){ /// Si muere MALO FINAL (mundo[12]) y has cogido al menos 3 GEMAS

            cambio_mapa(map);  /// Ejecuta la función cambio de mapa.
        }

        if((map==3)&&(mundo[12]->getEstadoMalo()==false)){

            cambio_mapa(map);  /// Ejecuta la función cambio de mapa.

        }


        glutPostRedisplay();
}


/**
 * @brief Funcion que controla que hayas pulsado una tecla durante el juego. Ejecuta las funciones pressedKey() de los objetos
 */
void OnKeyboardDown(unsigned char key, int x, int y)
{
         for (unsigned int i=0;i<mundo.size();i++){
                  mundo[i]->pressedKey(key);
         }

         switch(key){

         case 27:
         case 'q':
             exit(0); // Si pulsas 'q' o la tecla 'ESCAPE' termina el programa
             break;

         case 'g':
             guardar(); // Si pulsas 'g' se GUARDA
             break;

         case 'l':
             cargar(map); // Si pulsas 'l' CARGAS la partida guardada
             break;


         }

         glutPostRedisplay();
}


/**
 * @brief Funcion que efectua los cambios de mapa
 */
void cambio_mapa(int &map){

    switch (map){

        case 1:

            clearWorld(mundo);
            map = 2;
            inicializaMundo(map);

            cout << "Comienza el MAPA "<< map << endl;

        break;


        case 2:

        clearWorld(mundo);
        map=3;
        inicializaMundo(map);

        cout << "Comienza el MAPA" << map <<endl;

        break;


        case 3:

            clearWorld(mundo);
            map = 4;
            inicializaMundo(map);

            cout<<"¡¡¡GANASTE!!! ERES TODO UN HÉROE  :D "<<endl;

        break;

    }
}



/**
 * @brief Funcion que guarda la partida en un fichero. Guarda el mapa en el que te encuentras
 * @param map: mapa
 */
void guardar(){

    ofstream output;
    int x,y,h;
    bool malo;

    output.open("save.txt", ios::out | ios::trunc);

    if (output.is_open())
        cerr<<"Su partida está siendo guardada..."<<endl;

    output<< map <<endl;
    output.close();

    cout<<"Su partida ha sido guardada"<<endl;

}



/**
 * @brief Funcion que carga la partida anteriormente guardada desde un fichero. Carga el mapa en el que te encontrabas
 * @param map: mapa
 */
void cargar(int& map){

    ifstream input;

    input.open("save.txt", ios::in);

    if(!input){
       cerr << "Error opening input file" << endl;
   }

    while(!input.eof()){

               char cadena[256];
               input.getline(cadena,256,'\n');
               map=atoi(cadena);

               clearAllWorld(mundo);
               inicializaVentanaPrincipal();
               inicializaMundo(map);
               break;

    }

    input.close();


}
