
#include "SDL/SDL.h"
#include "SDL/SDL_mixer.h"

#include "ball.h"
#include "spaceship.h"
#include "wall.h"
#include "brick.h"
#include "objectgl.h"
#include "life.h"
#include "bonus.h"

#include <GL/glut.h>
#include <vector>
#include <iostream>
#include <fstream>

using namespace std;

//------------------------------CABECERAS DE FUNCIONES-------------------------

//!Borra los dos mundos.
void clearAllWorlds();
//!Inicializa el mundo 1.
void initializeWorld(int a, int ap);
//!Inicializa el mundo 2.
void initializeWorld2(int a, int ap);
//!Función para dibujar.
void OnDraw();
//!Reloj de Glut.
void OnTimer(int value);
//!Función que controla el teclado.
void OnKeyboardDown(unsigned char key, int x, int y);
//!Función para guardar la partida.
void saveGame();
//!Función para cargar.
void loadGame (int &n, int &np, int &Lifes1, int &Lifes2, int &level, int &WinGame1, int &WinGame2);


//-------------------------------------VARIABLES----------------------------//

//!\param pauses Variable para pausar el juego.
int pauses=0;
//!\param level Indica el número de nivel de juego.
int level = 1;
//!\param savefile Array que almacena el nombre del fichero para guardar / cargar.
char* savefile = new char [10];

//------Nivel 1-------//

//!\param world Vector de objetos dibujables.
vector<ObjectGL*> world;
//!\param WinGame1 Número de ladrillos que quedan.
int WinGame1=24;
//!\param Lifes1 Número de vidas.
int Lifes1=3;

//------Nivel 2-------//
//!\param world Vector de objetos dibujables.
vector<ObjectGL*> world2;
//!\param WinGame2 Número de ladrillos que quedan.
int WinGame2=23;
//!\param Lifes2 Número de vidas.
int Lifes2=3;


//!\param n Velocidad de las pelotas.
int n;
//!\param np Número de las pelotas.
int np;


//!\param aux1 Variable auxiliar para el control de la música.
int aux1=0;
//!\param aux2 Variable auxiliar para el control de la música.
int aux2=0;


//--------------Música----------//
//!\param music Parámetro necesario para la reproducción de la música.
Mix_Music *music = NULL;



//------------------------------>>>>>>MAIN<<<<<<-------------------------------------//


int main(int argcp, char *argv[]){

    //!\param inicio Variable que habilita el inicio del juego.
    int inicio = 0;
    //!\param nuevojuego Variable que habilita la apertura del menú.
    string nuevojuego="0";
    //!\param dificultad Variable para elegir la dificultad.
    string dificultad="0";


                   //----------------MENU-------------//

    cout<<"                            ARKANOID"<<endl<<endl<<endl;
    cout <<"¡Bienvenido a Arkanoid!"<<endl<<"Pulsa '1' para abrir el menú"<<endl<<endl;

    // Bucle para confirmar un juego nuevo.
    while( nuevojuego!="1")
    {cin>>nuevojuego;
        cout<<endl;

        if ( nuevojuego!="1")
        {cout<<"¡¡No es tan difícil pulsar la tecla correcta!! '¬¬"<<endl<<endl;}

     }

             //-----Carga la música-----//

            //Inicializa los SDL
            if( SDL_Init( SDL_INIT_EVERYTHING ) == -1 )
                {
                    return false;
                }

            //Inicializa SDL_mixer
            if( Mix_OpenAudio( 22050, MIX_DEFAULT_FORMAT, 2, 4096 ) == -1 )
                {
                    return false;
                }

            //Carga la música.
            music = Mix_LoadMUS( "arkanoid_theme.mp3" );

            //Inicia la música.
             if( Mix_PlayMusic( music, -1 ) == -1 )
                {
                    return 1;
                }
            //--------------------------//

    cout<<endl;
    if (nuevojuego=="1"){                       // Menú de Arkanoid
    cout<<"Selecciona el nivel de dificultad para empezar a jugar: "<<endl<<endl;
    cout<<"1.- Fácil     (Una bola / Velocidad normal)"<<endl;
    cout<<"2.- Normal    (Una bola / Velocidad aumentada)"<<endl;
    cout<<"3.- Difícil   (Dos bolas / Velocidad normal)"<<endl;
    cout<<"4.- Locura    (Dos bolas / Velocidad aumentada)"<<endl<<endl;

    cout << "                       CONTROLES" << endl;
    cout << "----------------------------------------------------------" << endl;
    cout << "A:Izquierda  D:Derecha  W:Disparo  Spacebar:Libera bolas" << endl << endl;

    cout << "                      INSTRUCCIONES                     " << endl;
    cout << "----------------------------------------------------------" << endl<<endl;
    cout<<"A) Existen dos niveles de juego"<<endl;
    cout<<"B) Existen tres tipos de power-up:"<<endl;
    cout<<"   Rojo: Vida extra    Azul: Expansión temporal de nave    Verde: 3 Disparos"<<endl;
    cout<<"C) Para pausar el juego en cualquier momento, pulsa P"<<endl;
    cout<<"D) Para guardar una partida en cualquier momento, pulsa S"<<endl;
    cout<<"E) Para cargar una partida en cualquier momento, pulsa L"<<endl;
    cout<<"F) Se recomienda guardar y cargar partidas en pausa"<<endl;
    cout<<"G) Al guardar y cargar partidas, se perderán los power-ups que se posean"<<endl<<endl;

    //!\param troll Variable para controlar a los TROLLS.
    int troll=-1;

    // Bucle para matar a los TROLLS.
    while( dificultad!="1" && dificultad!="2" && dificultad!="3" && dificultad!="4" )
    {cin>>dificultad;
        cout<<endl;

        troll+=1;

        if ( dificultad!="1" && dificultad!="2" && dificultad!="3" && dificultad!="4" && troll==0)
        {cout<<"Introduzca una opción válida."<<endl<<endl;}

        if ( dificultad!="1" && dificultad!="2" && dificultad!="3" && dificultad!="4" && troll==1)
        {cout<<"Stop trolling"<<endl<<endl;}

        if ( dificultad!="1" && dificultad!="2" && dificultad!="3" && dificultad!="4" && troll>1)
        {cout<<"STOP TROLLING!!"<<endl<<endl;}


     }

    // Según la dificultad, se define el número de pelotas y la velocidad de las mismas.

    if(dificultad=="1"){n=2; np=1; inicio=1;}
    if(dificultad=="2"){n=3; np=1; inicio=1;}
    if(dificultad=="3"){n=2; np=2; inicio=1;}
    if(dificultad=="4"){n=3; np=2; inicio=1; cout << "¿Locura? ¿Estás seguro? Qué poco aprecias tu integridad mental..."<< endl << endl;}

    }

    cout << "Selecciona, del 1 al 5, el bloque que usará para guardar y cargar: " << endl;
    cout << "Archivo 1     Archivo 2     Archivo 3     Archivo 4     Archivo 5" << endl;
    string selection = "0";

    while( selection!="1" && selection!="2" && selection!="3" && selection!="4" && selection!="5") // Bucle para guardar / cargar
    {cin>>selection;
        cout<<endl<<endl;

        if ( selection!="1" && selection!="2" && selection!="3" && selection!="4" && selection!="5")
        {cout<<"Introduzca una opción válida."<<endl<<endl;}


     }

    // Según la selección, se define el nombre del fichero de texto.

    if(selection=="1"){savefile="save1.txt";}
    if(selection=="2"){savefile="save2.txt";}
    if(selection=="3"){savefile="save3.txt";}
    if(selection=="4"){savefile="save4.txt";}
    if(selection=="5"){savefile="save5.txt";}

                //---------------------------------------//

    //--------------------Inicio del juego----------------------//

    cout<<endl<<"                                       NIVEL 1 "<<endl<<endl;

    if (inicio==1){

        // Lista de funciones de Glut

         atexit(clearAllWorlds);        // Borra los mundos al cerrar la ventana.
         glutInit(&argcp, argv);        // Inicia Glut.
         glutInitWindowSize(800,600);   // Define el tamaño de la ventana.
         glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);      // Configura la pantalla.
         glutCreateWindow("Arkanoid");                                  // Crea la ventana.
         glutDisplayFunc(OnDraw);       // Función de Glut para dibujar.
         glutKeyboardFunc(OnKeyboardDown);  // Función de Glut para controlar el teclado.
         initializeWorld(n, np);            // Se inicializa el mundo 1.
         initializeWorld2(n, np);           // Se inicializa el mundo 2.
         glutTimerFunc(5,OnTimer,0);        // Reloj de Glut.
         glutMainLoop();                    // Bucle global de Glut.

    }
         return 0;
}


//---------------------------------------------------------------------------------------//

//-----------------------IMPLEMENTACION DE LAS FUNCIONES--------------------//


// Función para borrar los mundos. Borra todos los elementos de los vectores.

void clearAllWorlds(){
    for (int i = 0; i < world.size(); i++)
       { delete world[i]; }
    for (int i = 0; i < world2.size(); i++)
       { delete world2[i]; }

    // Termina la música

              Mix_HaltMusic();
              Mix_FreeMusic( music );

              //Cierra el SDL_mixer
              Mix_CloseAudio();

     if (Lifes1<=0 || Lifes2<=0)
    {cout<<endl<<"                                      GAME OVER           "<<endl<<endl; }

    cout << endl << "¡Vuelve a jugar cuando quieras!" << endl;

}

// Función para dibujar los elementos del mundo

void OnDraw()
{

         //Borrado de la pantalla
         glClear(GL_COLOR_BUFFER_BIT );

         //Para definir el punto de vista
         glMatrixMode(GL_MODELVIEW);
         glLoadIdentity();

         gluOrtho2D(0,800,0,600); // Función para ajustar la dimensión de los elemtnos dibujados a la pantalla

         if(WinGame1>0 && Lifes1>0 ){ // Condición para dibujar el mundo 1
         for(unsigned int i=0;i<world.size();i++)
         {
                  world[i]->drawGL(); // Llama a la función dibujar de cada elemento del mundo
         }
         }         

         if(WinGame1==0 && WinGame2 >0 && Lifes2 > 0){ // Condición para dibujar el mundo 2
         for(unsigned int i=0;i<world2.size();i++)
         {
                  world2[i]->drawGL();
         }

         if (level == 1) // Cuando se pasa de nivel, la variable de nivel cambia de 1 a 2
             level = 2;
         }
        glutSwapBuffers();
}

// Reloj de glut

void OnTimer(int value)
{
        glutTimerFunc(5,OnTimer,0); // Regula los ciclos de repetición de las funciones glut.

        if(WinGame1>0 && Lifes1>0 && pauses==0) {
        for(unsigned int i=0;i<world.size();i++)
        {
                 world[i]->simulate();              // Controla el movimiento de las pelotas.
                 world[i]->CheckBricks(WinGame1);   // Actualiza el número de ladrillos.
                 world[i]->CheckLife(Lifes1);       // Actualiza el número de vidas.
        }}

        if (WinGame1==0 && WinGame2>0 && Lifes2>0 && pauses==0){
        for(unsigned int i=0;i<world2.size();i++)
        {
                 world2[i]->simulate();
                 world2[i]->CheckBricks(WinGame2);
                 world2[i]->CheckLife(Lifes2);
        }}

        if(WinGame1==0){        // Cuando se supera el nivel 1, se reproduce un sonido una vez.
            if (aux1==0){

                Mix_Chunk *scratch = NULL;
                scratch = Mix_LoadWAV( "yeah.wav" );
                Mix_PlayChannel( -1, scratch, 0 );

                cout<<endl<<"                                       NIVEL 2 "<<endl<<endl;

                aux1=1;
                }
        }


        if(WinGame2==0){        // Cuando se supera el nivel 2, se reproduce un sonido una vez.
            if (aux2==0){

                Mix_Chunk *scratch = NULL;
                scratch = Mix_LoadWAV( "yeahmathafacka.wav" );
                Mix_PlayChannel( -1, scratch, 0 );


                cout<<endl<<"                                      YOU WIN!!! "<<endl;


                aux2=1;}
        }


        glutPostRedisplay();
}

// Función para controlar el teclado.

void OnKeyboardDown(unsigned char key, int x, int y)
{

        if(WinGame1>0 && Lifes1>0 && pauses==0) {
         for(unsigned int i=0;i<world.size();i++)
         {
             world[i]->pressedKey(key);
         }}

         if(WinGame1<=0 && pauses==0){ // Las condiciones en este caso cambian, para poder cerrar la ventana cuando se acaba el juego
         for(unsigned int i=0;i<world2.size();i++)
         {
                  world2[i]->pressedKey(key);
         }}

         switch(key){       // Casos de tecla pulsada
         case 27:           // Tecla ESC: Salir
             exit(0);
             break;
         case 'p':          // Caso especial para pausar el juego
             if (pauses==0){
                 pauses=1;
                 cout<< "                                    JUEGO PAUSADO"<<endl<<endl;
                }
             else if (pauses==1){
                 pauses=0;
                 cout<< "                                   JUEGO REANUDADO"<<endl<<endl;
                }
             break;
         case 's':          // Caso especial para guardar partida
                saveGame();
                break;
         case 'l':          // Caso especial para cargar partida
                loadGame(n,np,Lifes1,Lifes2,level,WinGame1,WinGame2);
                cout << "En el mundo 1 quedan " << WinGame1 << " ladrillos." << endl;
                cout << "En el mundo 2 quedan " << WinGame2 << " ladrillos." << endl;
                break;
                }


         glutPostRedisplay();
}

//Función para inicializar el mundo 2.

void initializeWorld2(int a, int ap){

   int n=a;
   int np=ap;

   // Se crean las paredes, los ladrillos, las vidas, la nave y las pelotas usando
   // np y n definidos al principio.
   // Crea los elementos de uno en uno, y los alamcena en el vector uno tras otro

            // Las paredes
         ObjectGL* wall_left = new Wall(10, 300 ,20,600,&world2);
         world2.push_back(wall_left);

         ObjectGL* wall_right = new Wall(790,300,20,600,&world2);
         world2.push_back(wall_right);

         ObjectGL* wall_top = new Wall(400,590,800,50,&world2);
         world2.push_back(wall_top);


         //Contador de vida

         ObjectGL* life = new Life(Lifes2,400,10,760,20, &world2);
         world2.push_back(life);

         //Ladrillos

         //C++

         ObjectGL* Brick1 = new Brick (120, 405, 60, 30, &world2, 4);
         world2.push_back(Brick1);

         ObjectGL* Brick2 = new Brick (180, 405, 60, 30, &world2, 4);
         world2.push_back(Brick2);

         ObjectGL* Brick3 = new Brick (420, 405, 60, 30, &world2, 4);
         world2.push_back(Brick3);

         ObjectGL* Brick4 = new Brick (660, 405, 60, 30, &world2, 4);
         world2.push_back(Brick4);

         ObjectGL* Brick5 = new Brick (60, 370, 60, 30, &world2, 4);
         world2.push_back(Brick5);

         ObjectGL* Brick6 = new Brick (240, 370, 60, 30, &world2, 4 );
         world2.push_back(Brick6);

         ObjectGL* Brick7 = new Brick (420, 370, 60, 30, &world2, 4);
         world2.push_back(Brick7);

         ObjectGL* Brick8 = new Brick (660, 370, 60, 30, &world2, 4);
         world2.push_back(Brick8);

         ObjectGL* Brick9 = new Brick (60, 335, 60, 30, &world2, 4);
         world2.push_back(Brick9);

         ObjectGL* Brick10 = new Brick (360, 335, 60, 30, &world2, 4);
         world2.push_back(Brick10);

         ObjectGL* Brick11 = new Brick (420, 335, 60, 30, &world2, 3);
         world2.push_back(Brick11);

         ObjectGL* BonusB11 = new Bonus (420, 335, 20, 20, &world2, 3);
         world2.push_back(BonusB11);

         ObjectGL* Brick12 = new Brick (480, 335, 60, 30, &world2, 4);
         world2.push_back(Brick12);

         ObjectGL* Brick13 = new Brick (600, 335, 60, 30, &world2, 4);
         world2.push_back(Brick13);

         ObjectGL* Brick14 = new Brick (660, 335, 60, 30, &world2, 1);
         world2.push_back(Brick14);

         ObjectGL* BonusB14 = new Bonus (660, 335, 20, 20, &world2, 1);
         world2.push_back(BonusB14);

         ObjectGL* Brick15 = new Brick (720, 335, 60, 30, &world2, 4);
         world2.push_back(Brick15);

         ObjectGL* Brick16 = new Brick (60, 300, 60, 30, &world2, 4);
         world2.push_back(Brick16);

         ObjectGL* Brick17 = new Brick (240, 300, 60, 30, &world2, 4);
         world2.push_back(Brick17);

         ObjectGL* Brick18 = new Brick (420, 300, 60, 30, &world2, 4);
         world2.push_back(Brick18);

         ObjectGL* Brick19 = new Brick (660, 300, 60, 30, &world2, 4);
         world2.push_back(Brick19);

         ObjectGL* Brick20 = new Brick (120, 265, 60, 30, &world2, 4);
         world2.push_back(Brick20);

         ObjectGL* Brick21 = new Brick (180, 265, 60, 30, &world2, 2);
         world2.push_back(Brick21);

         ObjectGL* BonusB21 = new Bonus (180, 265, 20, 20, &world2, 2);
         world2.push_back(BonusB21);

         ObjectGL* Brick22 = new Brick (420, 265, 60, 30, &world2, 4);
         world2.push_back(Brick22);

         ObjectGL* Brick23 = new Brick (660, 265, 60, 30, &world2, 4);
         world2.push_back(Brick23);


         //Pelotas extra. Si es necesario, también se crean.

         if(np==2){
           ObjectGL* ball2 = new Ball(400,73,n,&world2);
           world2.push_back(ball2);
         }

         // La nave.
         ObjectGL* ship = new SpaceShip(400,50,&world2);
         ship->setHeight(25);
         ship->setWidth(100);
         world2.push_back(ship);


         //La pelota.

         ObjectGL* ball = new Ball(400,73,n,&world2);
         world2.push_back(ball);


}

//La misma función para el mundo 1, con una distribución diferente de los ladrillos.

void initializeWorld(int a, int ap){

   int n=a;
   int np=ap;

            // Las paredes
         ObjectGL* wall_left = new Wall(10, 300 ,20,600,&world);
         world.push_back(wall_left);

         ObjectGL* wall_right = new Wall(790,300,20,600,&world);
         world.push_back(wall_right);

         ObjectGL* wall_top = new Wall(400,590,800,50,&world);
         world.push_back(wall_top);


         //Contador de vida

         ObjectGL* life = new Life(Lifes1,400,10,760,20, &world);
         world.push_back(life);

         //Ladrillos

         //Primera fila

         ObjectGL* Brick1 = new Brick (60, 300, 60, 30, &world, 0);
         world.push_back(Brick1);

         ObjectGL* Brick2 = new Brick (120, 300, 60, 30, &world, 0);
         world.push_back(Brick2);

         ObjectGL* Brick3 = new Brick (180, 300, 60, 30, &world, 0);
         world.push_back(Brick3);

         ObjectGL* Brick4 = new Brick (240, 300, 60, 30, &world, 0);
         world.push_back(Brick4);

         ObjectGL* Brick5 = new Brick (300, 300, 60, 30, &world, 0);
         world.push_back(Brick5);

         ObjectGL* Brick6 = new Brick (360, 300, 60, 30, &world, 2);
         world.push_back(Brick6);

         ObjectGL* BonusB6 = new Bonus (360, 300, 20, 20, &world, 2);
         world.push_back(BonusB6);

         ObjectGL* Brick7 = new Brick (420, 300, 60, 30, &world, 0);
         world.push_back(Brick7);

         ObjectGL* Brick8 = new Brick (480, 300, 60, 30, &world, 0);
         world.push_back(Brick8);

         ObjectGL* Brick9 = new Brick (540, 300, 60, 30, &world, 0);
         world.push_back(Brick9);

         ObjectGL* Brick10 = new Brick (600, 300, 60, 30, &world, 0);
         world.push_back(Brick10);

         ObjectGL* Brick11 = new Brick (660, 300, 60, 30, &world, 0);
         world.push_back(Brick11);

         ObjectGL* Brick12 = new Brick (720, 300, 60, 30, &world, 0);
         world.push_back(Brick12);

         //Segunda fila.

         ObjectGL* Brick13 = new Brick (60, 335, 60, 30, &world, 0);
         world.push_back(Brick13);

         ObjectGL* Brick14 = new Brick (120, 335, 60, 30, &world, 0);
         world.push_back(Brick14);

         ObjectGL* Brick15 = new Brick (180, 335, 60, 30, &world, 0);
         world.push_back(Brick15);

         ObjectGL* Brick16 = new Brick (240, 335, 60, 30, &world, 3);
         world.push_back(Brick16);

         ObjectGL* BonusB16 = new Bonus (240, 335, 20, 20, &world, 3);
         world.push_back(BonusB16);

         ObjectGL* Brick17 = new Brick (300, 335, 60, 30, &world, 0);
         world.push_back(Brick17);

         ObjectGL* Brick18 = new Brick (360, 335, 60, 30, &world, 0);
         world.push_back(Brick18);

         ObjectGL* Brick19 = new Brick (420, 335, 60, 30, &world, 0);
         world.push_back(Brick19);

         ObjectGL* Brick20 = new Brick (480, 335, 60, 30, &world, 0);
         world.push_back(Brick20);

         ObjectGL* Brick21 = new Brick (540, 335, 60, 30, &world, 1);
         world.push_back(Brick21);

         ObjectGL* BonusB21 = new Bonus (540, 335, 20, 20, &world, 1);
         world.push_back(BonusB21);

         ObjectGL* Brick22 = new Brick (600, 335, 60, 30, &world, 0);
         world.push_back(Brick22);

         ObjectGL* Brick23 = new Brick (660, 335, 60, 30, &world, 0);
         world.push_back(Brick23);

         ObjectGL* Brick24 = new Brick (720, 335, 60, 30, &world, 0);
         world.push_back(Brick24);


         //Pelotas extra.

         if(np==2){
           ObjectGL* ball2 = new Ball(400,73,n,&world);
           world.push_back(ball2);
         }

         // La nave.
         ObjectGL* ship = new SpaceShip(400,50,&world);
         ship->setHeight(25);
         ship->setWidth(100);
         world.push_back(ship);


         //La pelota

         ObjectGL* ball = new Ball(400,73,n,&world);
         world.push_back(ball);




}

// Función para guardar. Usa el array con el nombre del fichero para crearlo y guardar parámetros.

void saveGame() {

    ofstream output;
    output.open(savefile,ios::out | ios::trunc);
    if(output.is_open())
        cerr << "Guardando partida..." << endl;
    output << level << endl;            // Guarda en primer lugar el nivel, el número de bolas, la velocidad y los ladrillos restantes
    output << n << endl;
    output << np << endl;
    output << WinGame1 << endl;
    output << WinGame2 << endl;
    if (level == 1) {                   // Dependiendo del nivel, guardará el número de vidas de dicho nivel
        output << Lifes1 << endl;       // Guarda la x, la y, y el tamaño que corresponden a cada ladrillo
        if (np == 1) {
            for (int i = 4; i < (world.size()-2); i++) {
                output << world[i]->x << endl;
                output << world[i]->y << endl;
                output << world[i]->x_size << endl;
                output << world[i]->y_size << endl;
    }
            output << world[world.size()-2]->x << endl; // Por último, guarda la posición de la nave

    }
        else if (np == 2) {     // Si había 2 pelotas, el guardado es ligeramente diferente, salta una posición (de la pelota extra)
            for (int i = 4; i < (world.size()-3); i++) {
                output << world[i]->x << endl;
                output << world[i]->y << endl;
                output << world[i]->x_size << endl;
                output << world[i]->y_size << endl;
                }
            output << world[(world.size()-2)]->x << endl;

        }
    }
    else if (level == 2) {          // Exactamente igual para el nivel 2
        output << Lifes2 << endl;
        if (np == 1) {
            for (int i = 4; i < (world2.size()-2); i++) {
                output << world2[i]->x << endl;
                output << world2[i]->y << endl;
                output << world2[i]->x_size << endl;
                output << world2[i]->y_size << endl;
            }
        output << world2[(world2.size()-2)]->x << endl;
        }
        else if (np == 2) {
            for (int i = 4; i < (world2.size()-3); i++) {
                output << world2[i]->x << endl;
                output << world2[i]->y << endl;
                output << world2[i]->x_size << endl;
                output << world2[i]->y_size << endl;
                }
            output << world2[(world2.size()-2)]->x << endl;
        }


}
    output.close(); // Cuando se termina de guardar, se cierra el fichero
    cout << "Partida guardada" << endl << endl;
}

// Función para cargar.

void loadGame (int &n, int &np, int &Lifes1, int &Lifes2, int &level, int &WinGame1, int &WinGame2) {
    ifstream input;     // Carga el archivo con el nombre correspondiente
    input.open(savefile,ios::in);
    if(input.is_open())
        cerr << "Cargando partida..." << endl;
    char data [256];                    // Array que se usa como buffer pala leer los datos
    input.getline(data,256,'\n');       // Lee en primer lugar los parámetros importantes guardados anteriormente
    level = atoi(data);
    input.getline(data,256,'\n');
    n = atoi(data);
    input.getline(data,256,'\n');
    np = atoi(data);
    input.getline(data,256,'\n');
    WinGame1 = atoi(data);
    input.getline(data,256,'\n');
    WinGame2 = atoi(data);
    int in1, in2, in3, in4;             // Se crean cuatro variables para almacenar los datos de los ladrillos
    cout << "La partida cargada es de nivel: " << level << endl;
    cout << "La velocidad es: " << n << endl;
    cout << "El número de bolas es: " << np << endl;
    input.getline(data,256,'\n');
    if (level == 1) {                   // Dependiendo el nivel, se leen las vidas correspondientes
        Lifes1 = atoi(data);
        cout << "El número de vidas restantes es: " << Lifes1 << endl;
        world.clear();                  // Se vacía el vector del mundo que se carga

        // Las paredes                  // Se crean las paredes y las vidas, que son fijas
     ObjectGL* wall_left = new Wall(10, 300 ,20,600,&world);
     world.push_back(wall_left);

     ObjectGL* wall_right = new Wall(790,300,20,600,&world);
     world.push_back(wall_right);

     ObjectGL* wall_top = new Wall(400,590,800,50,&world);
     world.push_back(wall_top);


     //Contador de vida

     ObjectGL* life = new Life(Lifes1,400,10,760,20, &world);
     world.push_back(life);

        //Primera fila                  // Se usan las 4 variables para construir cada ladrillo
        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick1 = new Brick (in1, in2, in3, in4, &world, 0);       // Se crea cada ladrillo
        world.push_back(Brick1);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick2 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick2);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick3 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick3);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick4 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick4);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick5 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick5);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick6 = new Brick (in1, in2, in3, in4, &world, 2);
        world.push_back(Brick6);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* BonusB6 = new Bonus (in1, in2, in3, in4, &world, 2);
        world.push_back(BonusB6);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick7 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick7);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick8 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick8);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick9 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick9);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick10 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick10);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick11 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick11);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick12 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick12);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick13 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick13);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick14 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick14);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick15 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick15);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick16 = new Brick (in1, in2, in3, in4, &world, 3);
        world.push_back(Brick16);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* BonusB16 = new Bonus (in1, in2, in3, in4, &world, 3);
        world.push_back(BonusB16);


        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick17 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick17);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick18 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick18);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick19 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick19);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick20 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick20);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick21 = new Brick (in1, in2, in3, in4, &world, 1);
        world.push_back(Brick21);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* BonusB21 = new Bonus (in1, in2, in3, in4, &world, 1);
        world.push_back(BonusB21);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick22 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick22);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick23 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick23);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick24 = new Brick (in1, in2, in3, in4, &world, 0);
        world.push_back(Brick24);

        if (np ==1) {       // Se usa la posición leída de la nave para crea la nave y las bolas

            input.getline(data,256,'\n');
            int in1 = atoi(data);

            ObjectGL* ship = new SpaceShip(in1,50,&world);
            ship->setHeight(25);
            ship->setWidth(100);
            world.push_back(ship);

            ObjectGL* ball = new Ball(in1,73,n,&world);
            world.push_back(ball);



        }

        else {

            input.getline(data,256,'\n');
            int in1 = atoi(data);

            ObjectGL* ball2 = new Ball(in1,73,n,&world);
            world.push_back(ball2);

            ObjectGL* ship = new SpaceShip(in1,50,&world);
            ship->setHeight(25);
            ship->setWidth(100);
            world.push_back(ship);

            ObjectGL* ball = new Ball(in1,73,n,&world);
            world.push_back(ball);



        }




    }
    else if (level == 2) {      // Exactamente igual para el mundo 2
        Lifes2 = atoi(data);
        cout << "El número de vidas restantes es: " << Lifes2 << endl;

        world2.clear();

        // Las paredes
     ObjectGL* wall_left = new Wall(10, 300 ,20,600,&world2);
     world2.push_back(wall_left);

     ObjectGL* wall_right = new Wall(790,300,20,600,&world2);
     world2.push_back(wall_right);

     ObjectGL* wall_top = new Wall(400,590,800,50,&world2);
     world2.push_back(wall_top);


     //Contador de vida

     ObjectGL* life = new Life(Lifes2,400,10,760,20, &world2);
     world2.push_back(life);

        //Primera fila
        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick1 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick1);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick2 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick2);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick3 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick3);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick4 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick4);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick5 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick5);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick6 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick6);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick7 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick7);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick8 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick8);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick9 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick9);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick10 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick10);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick11 = new Brick (in1, in2, in3, in4, &world2, 3);
        world2.push_back(Brick11);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* BonusB11 = new Bonus (in1, in2, in3, in4, &world2, 3);
        world2.push_back(BonusB11);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick12 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick12);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick13 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick13);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick14 = new Brick (in1, in2, in3, in4, &world2, 1);
        world2.push_back(Brick14);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* BonusB14 = new Bonus (in1, in2, in3, in4, &world2, 1);
        world2.push_back(BonusB14);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick15 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick15);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick16 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick16);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick17 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick17);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick18 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick18);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick19 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick19);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick20 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick20);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick21 = new Brick (in1, in2, in3, in4, &world2, 2);
        world2.push_back(Brick21);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* BonusB21 = new Bonus (in1, in2, in3, in4, &world2, 2);
        world2.push_back(BonusB21);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick22 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick22);

        input.getline(data,256,'\n');
        in1 = atoi(data);
        input.getline(data,256,'\n');
        in2 = atoi(data);
        input.getline(data,256,'\n');
        in3 = atoi(data)*2;
        input.getline(data,256,'\n');
        in4 = atoi(data)*2;
        ObjectGL* Brick23 = new Brick (in1, in2, in3, in4, &world2, 4);
        world2.push_back(Brick23);

        if (np ==1) {

            input.getline(data,256,'\n');
            in1 = atoi(data);



            ObjectGL* ship = new SpaceShip(in1,50,&world2);
            ship->setHeight(25);
            ship->setWidth(100);
            world2.push_back(ship);

            ObjectGL* ball = new Ball(in1,73,2,&world2);
            world2.push_back(ball);



        }

        else {



            input.getline(data,256,'\n');
            in1 = atoi(data);

            ObjectGL* ball2 = new Ball(in1,73,n,&world2);
            world2.push_back(ball2);

            ObjectGL* ship = new SpaceShip(in1,50,&world2);
            ship->setHeight(25);
            ship->setWidth(100);
            world2.push_back(ship);

            ObjectGL* ball = new Ball(in1,73,n,&world2);
            world2.push_back(ball);



        }
    }
    input.close();
    cout << "Partida completamente cargada" << endl << endl;
 }

