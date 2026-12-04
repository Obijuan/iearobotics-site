#! /usr/bin/python
# -*- coding: utf-8 -*-
#-------------------------------------------------------------------------------
#--  ej8-wiimote-pygame-pitch-roll.py
#--  Visualizacion del pitch y roll del wiimote mediante pygame
#-------------------------------------------------------------------------------
#-- Juan Gonzalez 
#-- Antonio Jose Cerezo
#-------------------------------------------------------------------------------
#-- CEIEC. Centro de Innovacion Experimental del Conocimiento.
#-- Universidad Francisco de Vitoria
#-------------------------------------------------------------------------------
#-- LICENCIA GPL
#-------------------------------------------------------------------------------


import sys
import cwiid
import math
import sys
import time
import sys, pygame

#-- Caracter de escape
ESC = '\x1B'

#-----------------------------------------------
#-- Leer los angulos pitch y roll del wiimote  
#-----------------------------------------------
def wiimote_pitch_roll(wiimote):
  #-- Leer el calibrado
  ext_type = wiimote.state['ext_type']
  cal = wiimote.get_acc_cal(ext_type)

  #-- Leer las aceleraciones
  acc = wiimote.state['acc']

  #-- Calcular las aceleraciones normalizadas
  a_x = float( acc[cwiid.X]    - cal[0][cwiid.X] ) /  \
        float( cal[1][cwiid.X] - cal[0][cwiid.X] )

  a_y = float( acc[cwiid.Y]    - cal[0][cwiid.Y] ) /  \
        float( cal[1][cwiid.Y] - cal[0][cwiid.Y] )

  a_z = float( acc[cwiid.Z]    - cal[0][cwiid.Z] ) /  \
        float( cal[1][cwiid.Z] - cal[0][cwiid.Z] )

  #-- Calcular pitch y roll

  if a_z!=0:
    roll = math.atan(a_x/a_z);
  else:
    roll = math.pi/2;

  if (a_z<=0.0):
    if (a_x!=0):
      signo = (a_x/a_x)
      roll += math.pi * signo
    else:
      roll += math.pi

  roll *= -1

  divisor = a_z*math.cos(roll)
  if divisor!=0:
    pitch = math.atan(a_y/a_z*math.cos(roll))
  else:
    pitch=0

  #-- Pasar pitch y roll a grados
  roll = roll * 180.0/math.pi
  pitch = pitch * 180.0/math.pi
  
  return (pitch,roll)



#---------------------
#- Comienzo programa
#---------------------
led=0;
reintentos=0;
ok=False;


print 'Pulsa las teclas 1+2 en el Wiimote...'


#---- Paso 2: Establecer conexion con Wiimote
while reintentos<3 and not ok:
  try:
    print "Reintento ",reintentos
    if len(sys.argv) > 1:
      wiimote = cwiid.Wiimote(sys.argv[1])
    else:
      wiimote = cwiid.Wiimote()

    ok=True
  except RuntimeError, msg:
    #print "Error: ",msg
    reintentos+=1;

#-- Si se superan los reintentos, terminar
if reintentos==3:
  print "Sin conexion con wiimote", reintentos
  sys.exit(-1)

#------------------ Conexion establecida -----------------

#-- Encender el led 1 del wiimote
wiimote.led = cwiid.LED1_ON

#-- Activar los acelerometros
wiimote.rpt_mode = cwiid.RPT_ACC

#--- Configurar pygame
pygame.init()

#-- Damos valores al tamaño de la ventana que se generara
size = width, height = 640, 400
black = 0, 0, 0
white = 255,255,255
red = 255, 0, 0
blue = 0, 0, 255
font = pygame.font.Font(None, 17)
screen = pygame.display.set_mode(size)

#-- Coordenadas del centro para los controles de roll y pitch
rox,roy = 2*width/3, height/2
pox,poy = width/3, height/2


#-- bucle principal
while 1:

  #-- Si se cierra la ventana de pygame terminar
  for event in pygame.event.get():
        if event.type == pygame.QUIT: sys.exit()

  #-- Leer pitch y roll del wiimote
  (pitch,roll) = wiimote_pitch_roll(wiimote)  

  #-- Calcular coordenadas de los controladores de pitch y roll
  rx = 150*math.cos(roll*math.pi/180)
  ry = 150*math.sin(roll*math.pi/180)

  px = pox
  py = -int(150.0 * pitch/90.0)
  
  #-- Boorar lo que habia antes
  screen.fill(black)
  
  #-- Dibujar roll
  pygame.draw.circle(screen, white, (rox,roy), 5)
  pygame.draw.aaline (screen, red, (rox, roy), (rox+rx, roy-ry))

  text_roll = font.render('Roll', True, white, black)
  screen.blit(text_roll, (rox, roy-160))

  #-- Dibujar pitch
  pygame.draw.circle(screen, white, (pox,poy), 5)
  pygame.draw.circle (screen, blue,(pox, poy-py),5)
  text_pitch = font.render('Pitch', True, white, black)
  screen.blit(text_pitch, (pox, poy-160))

  #-- Refrescar pantalla
  pygame.display.flip()
  time.sleep(0.01)

 

    

 
