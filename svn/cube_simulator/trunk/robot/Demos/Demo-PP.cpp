/*---------------------------------------------------------------------------*/
/**  \file Demo-cube-rev.cpp
  *  \brief Reproduction of sinusoidal sequences
  *
  *  The sequence is generated and sent to the real robot
  *  \author Juan Gonzalez Gomez. Licencia GPL
  *  \date March 2007
*/
/*---------------------------------------------------------------------------*/

#include <unistd.h>
#include <string.h>
#include "sg-tramas.h"
#include "sg-serial.h"
#include "T1D.h"
#include "consola_io.h"
#include "sg-tramas-servos8.h"

#define ABS(a)	   (((a) < 0) ? -(a) : (a))

#define NORMAL 0
#define PASO   1
#define PAUSA  2
#define STEP   3

#define DIR_ADELANTE 1
#define DIR_ATRAS    2


//-- Numero de modulos
#define NM 8

//-- Periodo
#define T  60


/****************************/
/* VARIABLES                */
/****************************/

//-- Configuracion del robot y la simulacion
static T1D_Robot worm;

//-- Vector de posicion actual
static int v_ini[RTK_MAX_MOD];

//-- Vector de posicion
static int v[RTK_MAX_MOD];

//-- Constante de tiempo en useg
unsigned long ct=3800;

//-- Cadena con el dispositivo serie
static char disp_serie[255];

//-- Matriz de conexionado
//-- Indica hacia que servo fisico se envia la funcion indicada por el 
//-- indice. Ejemplo:
//-- conexion[1] contiene el numero de servo al que enviar la funcion 1
//-- Valores para configuracion PYP:
static int conexion[]={0,5,7,1,1,1,1,1,1};

//-- Parametros
static int amplitud_h=0;
static int amplitud_v=0;
static int dfase_v = 0;
static int dfase_h = 0;
static int dfase_vh = 0;
static int periodo=T;
static int offset_h=0;
static int offset_v=0;
static int fase0=0;

//-- mas parametros
static int recto_Av_i = 0;
static int recto_Av[3]={20,40};
static int recto_T[3] = {60,40,20};
static int marcha = 0;
static int giro_Ah_i=0;
static int giro_Ah[3]={20,40,90};
static int sw_T[3]={100,50,20};
static int sw_inclinado_T[3]={200,100,50};

static int rot_T[3]={100,50,20};
static int rot_Ah[3]={20,30,40};
static int rot_Ah_i=0;
static int rolling_T[3]={200,100,200};


/************************/
/* Mostrar la ayuda     */
/************************/
static void help()
{
  printf ("Error en los parametros pasados\n");
  printf ("Forma de uso: \n");
  printf ("  Play Dispositivo-Serie [S1] [S2] ...[A T F O,...] [P|Y|X, ...] \n");
  printf ("donde,\n");
  printf ("  -Dispositivo-Serie: Nombre del puerto serie usado\n");
  printf ("  -Sx: Numero de servo asociado a la funcion 1, 2, 3...\n");
  printf ("  -El resto de parametros son los valores de los generadores y la \n");
  printf ("   estructura de la configuracion. Se pueden usar los programas \n");
  printf ("   Pn y PYn para simplificar\n");
  printf ("Ejemplo:\n");
  printf ("  Play test.mvm /dev/ttyUSB0 `./Pn 2 40 100 120 0`  \n");
  printf ("  Play PPP.mvm /dev/ttyS0 S5 S7 S3 `./PYn 3 10 45 45 0 0 0 0 90`\n");
}




/********************************/
/* Obtener la posicion inicial  */
/********************************/
int gen_get_ini_pos(RtkGenerator *gen)
{
  int pos;
  
  pos = (int) round(gen->f[0]);
  return pos;
}

/*************************************/
/* Obtener la posicion anterior      */
/*************************************/
int gen_get_pos_ant(RtkGenerator *gen)
{
  int pos;
   
  //-- Limpiar flag de transicion
  gen->period_transition=0;
  
  //-- Actualizar el indice de muestras
  if (gen->n==0) gen->n=gen->N-1;
  else gen->n = gen->n-1 ;
  
  //-- Si el indice llega al comienzo, se incrementa el contador de periodos
  if (gen->n==gen->N-1) {
          
    //-- Actualizar contador de periodos
    gen->period_counter++;
    gen->period_transition=1;
  }
              
  //-- Establecer la nueva posicion de referencia
  pos = (int) round(gen->f[gen->n]);
  return pos;
}

/*************************************/
/* Obtener la siguiente posicion     */
/*************************************/
int gen_get_pos(RtkGenerator *gen)
{
  int pos;
  
  //-- Limpiar flag de transicion
  gen->period_transition=0;
  
  //-- Actualizar el indice de muestras
  gen->n=(gen->n+1) % gen->N;
  
  //-- Si el indice llega al comienzo, se incrementa el contador de periodos
  if (gen->n==0) {
          
    //-- Actualizar contador de periodos
    gen->period_counter++;
    gen->period_transition=1;
  }
              
  //-- Establecer la nueva posicion de referencia
  pos = (int) round(gen->f[gen->n]);
  return pos;
}

/***********************************/
/* Leer vector de posicion inicial */
/***********************************/
void sec_get_vector_ini(T1D_Robot *worm, int *vec)
{
  for (int i=0; i<worm->nm; i++) {
    vec[i]=gen_get_ini_pos(&(worm->gen[i]));
  }
}

/*************************************/
/* Leer vector de posicion siguiente */
/*************************************/
void sec_get_vector(T1D_Robot *worm, int *vec, int dir)
{
  for (int i=0; i<worm->nm; i++) {
    if (dir==DIR_ADELANTE) 
      vec[i]=gen_get_pos(&(worm->gen[i]));
    else
      vec[i]=gen_get_pos_ant(&(worm->gen[i]));
  }
}

/***************************************/
/* Imprimir un vector de estado        */
/***************************************/
void vector_print(T1D_Robot *worm, int *vec)
{
  printf ("[");
  for (int i=0; i<worm->nm; i++) {
    printf ("%d, ",vec[i]);
  }
  printf ("];\n");
    
}

/***********************************************************/
/* Devolver la distancia entre dos vectores de posicion    */
/***********************************************************/
int vector_distancia(T1D_Robot *worm, int *v1, int *v2)
{
  int v_resta[RTK_MAX_MOD];
  int max;

  
  //-- Calcular el vector resta: v2 - v1
  for (int i=0; i<worm->nm; i++) {
    v_resta[i]= ABS(v2[i]-v1[i]);
  }
  
  max = 0;
  
  //-- Obtener el valor maximo
  for (int i=0; i<worm->nm; i++) {
    if (v_resta[i]>max) max=v_resta[i];
  }
  
  return max;
}

/*******************************************/
/* Asignar un vector a otro                */
/*******************************************/
void vector_asignar(T1D_Robot *worm, int *v_dest, int *v_fuente)
{
  for (int i=0; i<worm->nm; i++) {
    v_dest[i]= v_fuente[i];
  }
}

/******************************************/
/* Calcular el tiempo de transito         */
/******************************************/
unsigned long vector_tiempo_trans(T1D_Robot *worm, int *v1, int *v2, 
                                  unsigned long ct)
{
  unsigned long tt;
  int d;
  
  /* Calcular la distancia entre v1 y v2*/
  d = vector_distancia(worm,v1,v2);

  /* Calcular tiempo de transito */  
  tt = (unsigned long) (d*ct);
  
  /* Devolver el tiempo de transito */
  return tt;
}

/*************************************************************/
/* Posicionar el robot fisico                                */
/* Para el posicionamiento se utiliza la matriz de conexion  */
/*************************************************************/
void vector_posicionar(T1D_Robot *worm, int *v)
{
  for (int i=0; i<worm->nm; i++) {
    sg_servos8_pos1_grados(conexion[i+1], -v[i]);
  }
}

int id()
{
  int status;
  char is_cad[80];
  char im_cad[80];
  char placa_cad[80];
  byte is,im,ipv;

  status=sg_id(&is,&im,&ipv);
  switch(status) {
  case 1: 
    sg_tramas_is_to_string(is, is_cad);
    sg_tramas_im_to_string(im, im_cad);
    sg_tramas_ipv_to_string(im, ipv, placa_cad);
    printf ("SG-%s-%s-%s-%d\n",is_cad,im_cad,
	    placa_cad, (ipv&0x0F));
    break;
  case 0:
    printf ("[TIMEOUT]\n");
    break;
  default:
    printf ("[ERROR]\n");
  }

  return status;
}

void ping()
{
  int status;

  status=sg_ping();
  switch(status) {
  case 1: 
    printf ("PING OK\n");
    break;
  case 0:
    printf ("[TIMEOUT]\n");
    break;
  default:
    printf ("[ERROR]\n");
  }
}



int inicio()
{
  int status;
  int intentos=0;

  do {
    printf ("  Conectando...");
    fflush(stdout);
    status=id();
    intentos++;
  } while (status!=1 && intentos<3);

  if (status==1) {
    printf ("  Conexion establecida\n");
		sg_servos8_enable(0xFF);
		return 1;
  }
  else printf ("  Conexion NO establecida\n");
  printf ("\n");
  return 0;
}


/***********************************************************/
/* Obtener el numero de servo. Si hay error se devuelve 0  */
/***********************************************************/
int procesar_numero_servo(char *param)
{
  //-- El servo empieza por 's' o 'S'. Sino el argumento es incorrecto
  if (param[0]!='s' && param[0]!='S') return 0;
    
  return atoi(&param[1]);
}

/****************************************************/
/* Analizar los parametros de la linea de comandos  */
/****************************************************/
static int analizar_parametros(T1D_Robot *worm,int argc, char* argv[])
{
  int servo=0;
  int f=0;
 
  //-- Si argumentos incorrectos
  if (argc<2) {
    help();
    return 0;
  }
    
  int ok;
  
  //-- Leer el puerto serie
  strcpy(disp_serie, argv[1]);
  
  //-- Leer matriz de conexionado (parametro opcional)
  //int i=2;
  // do {
    
  //  servo=procesar_numero_servo(argv[i]); 
  //  if (servo!=0) {
  //    f=i-1;
  //    printf ("  Funcion %d --> Servo %d\n",f,servo);
  //    conexion[f]=servo;
  //    i++;
  //  }
    
  //} while (servo!=0 && i<argc);
  
   
  //-- Inicializar estructura worm
  //-- Almacenar numero de modulos
  worm->nm=NM;

  //-- Inicializar valores de los generadores
  for (int i=0; i<NM; i++) {
    worm->cpg_A[i]=0;
    worm->cpg_T[i]=T;
    worm->cpg_F[i]=0;
    worm->cpg_O[i]=0;
    worm->estructura[i]=T1D_PITCH;
  }  
  
 
   
  return 1;
}

void gen_update_Pn()
{
  for (int i=0; i<worm.nm; i++) {
    Rtk_Sampled_Function_new_from_sine_func(&(worm.sf[i]),
    amplitud_v,   // A
    fase0-dfase_v*(i),   // Fase
    offset_v,   // Offset
    periodo);  // Period
    Rtk_Generator_set_func(&(worm.gen[i]),&(worm.sf[i]));
  }
}

void set_cpg_Pn(int Av, int DFv, int Ov, int f0)
{
  amplitud_v=Av;
  offset_v=Ov;
  dfase_v=DFv;
  fase0=f0;
  gen_update_Pn();
}


void gen_update()
{
  //-- Verticales
  for (int i=0; i<worm.nm; i+=2) {
    
    
    Rtk_Sampled_Function_new_from_sine_func(&(worm.sf[i]),
    amplitud_v,   // A
    fase0-dfase_v*(i/2),   // Fase
    0,   // Offset
    periodo);  // Period
    Rtk_Generator_set_func(&(worm.gen[i]),&(worm.sf[i]));
  }
  
  //-- Horizontales
  for (int i=1; i<worm.nm; i+=2) {
    
    
    Rtk_Sampled_Function_new_from_sine_func(&(worm.sf[i]),
    amplitud_h,   // A
    fase0+180+dfase_vh-dfase_h*(i-1)/2,   // Fased dfase_v*(i-1)/2+
    offset_h,   // Offset
    periodo);  // Period
    Rtk_Generator_set_func(&(worm.gen[i]),&(worm.sf[i]));
  }
}


void set_cpg(int Av, int Ah, int Oh, int DFv, int DFh, int DFvh, int f0)
{
  amplitud_v=Av;
  amplitud_h=Ah;
  offset_h=Oh;
  dfase_v=DFv;
  dfase_h=DFh;
  dfase_vh=DFvh;
  fase0=f0;
  gen_update();
}


/*******************/
/*     MAIN        */
/*******************/
int main (int argc, char **argv)
{
  int ok;
  unsigned long pausa;
  char c;
  char cant=0;
  int serial_fd;  //-- Descriptor del puerto serie
  int modo=NORMAL;
  int dir=DIR_ADELANTE;
  
  
  //-- Analizar parametros y terminar si hay algun error
  ok=analizar_parametros(&worm,argc,argv);
  if (!ok) return 0;
    
  //-- CONSTRUIR CONFIGURACION y simulacion
  //-- Inicializar variables internas de la simulacion  
  T1D_new_robot(&worm,true,true);
  
  printf ("\n");
  printf ("Fichero: %s\n",argv[1]);  
  printf ("Numero de modulos: %d\n",worm.nm);
  printf ("Dispositivo serie: %s\n",disp_serie);
  
  //-- Debug: imprimir todas las funciones
  //for (int i=0; i<worm.nm; i++) 
  //  Rtk_Sampled_Function_print(&(worm.sf[i]));
  
  
  //------------------- INICIALIZAR --------------
  //-- Crear los generadores y asignar las funciones
  for (int i=0; i<worm.nm; i++) {
    Rtk_Generator_new(&(worm.gen[i]));
    Rtk_Generator_set_func(&(worm.gen[i]),&(worm.sf[i]));
  }
  
 
  
  //-- Abrir el puerto serie
  serial_fd=sg_serial_open(disp_serie);
  if (serial_fd==-1) {
    perror ("  Puerto serie");
    return 1;    
  }

  //-- Inicializar el módulo sg-tramas
  sg_tramas_init(serial_fd);
	sg_servos8_init(serial_fd);
  
  inicio();
  
  printf ("----------------------------------------\n");
  printf ("Teclas: \n");
  printf ("  p: Pausa\n");
  printf ("  d: Cambio de direccion\n");
  printf ("  t: Ejecutar solo un periodo\n");
  printf ("  ESC: Terminar\n");
  printf ("----------------------------------------\n");
  
  //-- Leer vector con posicion inicial
  sec_get_vector_ini(&worm,v_ini);
  vector_print(&worm,v_ini);
	vector_posicionar(&worm,v_ini);
  usleep(342000);
  
  //-- Configurar la consola
  abrir_consola();
  
  //----------------------------- Bucle principal ---------------------
  do {
    /* Leer el vector de posicion */
    sec_get_vector(&worm,v,dir);
    //vector_print(&worm,v);
    
    /* Calcular tiempo de transito en ms*/
    pausa = vector_tiempo_trans(&worm,v_ini,v,ct);
    
    //printf ("  Pausa: %ld\n",pausa);
        
    /* Mover las articulaciones */
    vector_posicionar(&worm,v);
    usleep(pausa);
    
    if (pausa==0) usleep(10000);
      
    // vini=v;
    vector_asignar(&worm,v_ini,v);
    
    switch(modo) {
      case PASO:  //-- Modo paso
        if (worm.gen[0].period_transition) {
          printf ("PASO!!\n");
          cant=getch();
          modo=NORMAL;
        }
        break;
        
      case PAUSA:  //-- Modo pausa
        cant=getch();
        modo=NORMAL;
        break;        
    }
    
    if (kbhit() || cant!=0) {
				if  (kbhit()) c=getch();
        else c=cant;
				if (c==27) break;
				switch(c) {
            
          //----------------
          //-- RECTO
          //----------------            
          case 'q': 
            ct=3800;
            periodo = recto_T[marcha];
            set_cpg_Pn(recto_Av[recto_Av_i], 120, 0,0);
            dir=DIR_ADELANTE;
            break;
          case 'a':
            ct=3800;
            periodo = recto_T[marcha];
            set_cpg_Pn(recto_Av[recto_Av_i], 120, 0,0);
            dir=DIR_ATRAS;
            break;
          case '1': 
            recto_Av_i = (recto_Av_i+1) % 2;
            printf ("Av: %d de 2\n",recto_Av_i+1);
            //set_cpg(recto_Av[recto_Av_i],0,0,-90,0,0);
            break;
          
          //------------------------------------------
          //-- RECTO: Amplitud baja. frecuencia baja
          //------------------------------------------
          case 'w':
            ct=3800;
            periodo = 60;
            set_cpg_Pn(20, 120, 0,0);
            dir=DIR_ADELANTE;
            break;
          case 's':
            ct=3800;
            periodo = 60;
            set_cpg_Pn(20, 120, 0,0);
            dir=DIR_ATRAS;
            break;
          
          //------------------------------------------
          //-- RECTO: Amplitud baja. frecuencia media
          //------------------------------------------
          case 'e':
            ct=3800;
            periodo = 40;
            set_cpg_Pn(20, 120, 0,0);
            dir=DIR_ADELANTE;
            break;
          case 'd':
            ct=3800;
            periodo = 40;
            set_cpg_Pn(20, 120, 0,0);
            dir=DIR_ATRAS;
            break;
          
          //------------------------------------------
          //-- RECTO: Amplitud baja. frecuencia alta
          //------------------------------------------
          case 'r':
            ct=3800;
            periodo = 20;
            set_cpg_Pn(20, 120, 0,0);
            dir=DIR_ADELANTE;
            break;
          case 'f':
            ct=3800;
            periodo = 20;
            set_cpg_Pn(20, 120, 0,0);
            dir=DIR_ATRAS;
            break;
          
          //------------------------------------------
          //-- RECTO: Amplitud alta. frecuencia baja
          //------------------------------------------
          case 't':
            periodo = 200;
            ct=3800;
            set_cpg_Pn(70, 140, 0,0);
            dir=DIR_ADELANTE;
            break;
          case 'g':
            periodo = 200;
            ct=3800;
            set_cpg_Pn(70, 140, 0,0);
            dir=DIR_ATRAS;
            break;
          
          //------------------------------------------
          //-- RECTO: Amplitud alta. frecuencia alta
          //------------------------------------------
          case 'y':
            ct=2800;
            periodo = 20;
            set_cpg_Pn(70, 140, 0,0);
            dir=DIR_ADELANTE;
            break;
          case 'h':
            ct=2800;
            periodo = 20;
            set_cpg_Pn(70, 140, 0,0);
            dir=DIR_ATRAS;
            break;
          
          //-----------------------------
          //-- Movimientos fase-desfase
          //----------------------------
          case 'o':
            periodo = 60;
            ct=3800;
            set_cpg_Pn(30, 0, -30,0);
            dir=DIR_ATRAS;
            break;
          case 'p':
            periodo = 60;
            ct=3800;
            set_cpg_Pn(40, 180, 0,0);
            dir=DIR_ADELANTE;
            break;
          
           case 'l':
            periodo = 20;
            ct=3800;
            set_cpg_Pn(30, 0, -30,0);
            dir=DIR_ATRAS;
            break;
          case 'ñ':
            periodo = 20;
            ct=3800;
            set_cpg_Pn(40, 180, 0,0);
            dir=DIR_ADELANTE;
            break;
          
          //----------------------
          //-- Curva
          //----------------------
           case 'u':
            periodo = recto_T[marcha];
            set_cpg(30,0,-giro_Ah[giro_Ah_i],110,0,0,0);
            dir=DIR_ADELANTE;
            break;
          case 'i':
            periodo = recto_T[marcha];
            set_cpg(30,0,giro_Ah[giro_Ah_i],110,0,0,0);
            dir=DIR_ADELANTE;
            break;
          case '2': 
            giro_Ah_i = (giro_Ah_i+1) % 3;
            printf ("Ah: %d de 3\n",giro_Ah_i+1);
            break;
          
          
          
          
          
          //-----------------------------
          //-- Rotating
          //-----------------------------
          case 'j':
            periodo = rot_T[marcha];
            set_cpg(20,rot_Ah[rot_Ah_i],0,140,70,0,0);
            dir=DIR_ADELANTE;
            break;
          case 'k':
            periodo = rot_T[marcha];
            set_cpg(20,rot_Ah[rot_Ah_i],0,140,70,0,0);
            dir=DIR_ATRAS;
            break; 
          case '4': 
            rot_Ah_i = (rot_Ah_i+1) % 3;
            printf ("Ah: %d de 3\n",rot_Ah_i+1);
            break;

           //------------------------------
           //-- Rolling
           //-----------------------------
           case '.':
             periodo = rolling_T[marcha];
             set_cpg(30,30,0,0,0,90,-90);
             dir=DIR_ATRAS;          
             break;
           case ',':
             periodo = rolling_T[marcha];
             set_cpg(30,30,0,0,0,90,90);
             dir=DIR_ADELANTE;          
             break;
          
          case ' ':
            modo=PAUSA;
            break;
          
          case '5': //set_cpg(42,-90);
            break;
          case '6': //set_cpg(85,-90);
            break;
          //case ' ': //set_cpg(0,0);
          //  break;
          case '+': 
            marcha = (marcha + 1) % 3;
            printf ("Marcha: %d\n",marcha);
            break;
          case '9': //set_cpg(17,-120);
            break;
                        
				}
      cant=0;         
		}
    
  } while (c!=27);
  
  //-- Consola a su estado inicial
  cerrar_consola();
  
  //-- Cerrar puerto serie
  close(serial_fd);
}
