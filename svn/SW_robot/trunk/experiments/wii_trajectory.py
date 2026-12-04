#-------------------------------------------------------------------------------
#--  Wii-trajectory.py
#--  Robot trajectory capture
#-------------------------------------------------------------------------------
#-- Juan Gonzalez-Gomez
#-- Carlos Pastor
#-- Feb/2011
#-------------------------------------------------------------------------------
#-- GPL LICENSE
#-------------------------------------------------------------------------------

# Importar modulos
import sys
import cwiid
import math
import time
import decimal
import pygame
import wave
import os

#-- Constants
IR_XMAX=1015
IR_YMAX=760
DATA_FILE = 'data.m'

# Variables
led=0;
reintentos=0;
ok=False;
blue = 0, 0, 255
black = 0, 0, 0
white = 255, 255, 255
red= 255, 0, 0
blue= 0, 0, 255

#-- Vector of coordinates
xv=[]
yv=[]

print 'Pulsa las teclas 1+2 en el Wiimote......'

#Establecer conexion con Wiimote
while reintentos<3 and not ok:
  try:
    print "Reintento ",reintentos
    if len(sys.argv) > 1:
      wiimote = cwiid.Wiimote(sys.argv[1])
    else:
      wiimote = cwiid.Wiimote()
    ok=True
  except RuntimeError, msg:
    print "Error: ",msg
    reintentos+=1;

#Si se superan los reintentos, terminar
if reintentos==3:
  print "Sin conexion con wiimote despues de "+repr(reintentos)+" reintentos"
  sys.exit(1)

#Conexion establecida
#Encender el led 1 del wiimote
wiimote.led = cwiid.LED1_ON  

#-- Activate Wiimote's button and IR reception
wiimote.rpt_mode = cwiid.RPT_IR | cwiid.RPT_BTN

#Configurar pygame
pygame.init()
#size = width, height = 512, 384
size = width, height = IR_XMAX, IR_YMAX
screen = pygame.display.set_mode(size)
pygame.display.set_caption("Wii_led")

#Coordenadas para el centro del control
cox = width/2
coy = height/2

screen.fill(white)

buttonsold = 0
screen.fill(white)
recording = False;

#-- File descriptor
fd=0;

#Bucle principal
while 1:

  #Dibujar ejes y punto
  pygame.draw.aaline (screen, black, (cox-cox, coy), (cox+cox, coy),5)
  pygame.draw.aaline (screen, black, (cox, coy-coy), (cox, coy+coy),5)

  for eventos in pygame.event.get():
	  if eventos.type == pygame.QUIT :
    	    sys.exit(0)

  state = wiimote.state

  if 'ir_src' in state:
      for src in state['ir_src']:
        if src:
          posicion=src['pos']
          #print posicion
          cx=width-posicion[0]
          cy=posicion[1]
          pygame.draw.circle(screen, blue, (cx,cy),3,0)
          #-- If in recording mode store the coordinates
          if (recording):
            xv.append(cx)
            yv.append(height-cy)

  buttons = state['buttons']
  if ((buttons == cwiid.BTN_A) and (buttonsold != buttons)):
    print "A button pressed!"
    #-- Change the recording state
    recording=not recording;
    print "Recording:" + str(recording);
    
    #-- Recording ON
    if (recording):
      xv=[]
      yv=[]
    #-- Recording OFF
    else:
      print "File %s created!" % DATA_FILE;
      f = open(DATA_FILE,'w');
      f.write("xv=%s;\n" % str(xv));
      f.write("yv=%s;\n" % str(yv));
      f.close();
    
  elif ((buttons == cwiid.BTN_B) and (buttonsold!=buttons)):
    print "B button pressed"	
    screen.fill(white)

  pygame.display.flip()
  buttonsold = buttons
  time.sleep(0.01)


	
		


