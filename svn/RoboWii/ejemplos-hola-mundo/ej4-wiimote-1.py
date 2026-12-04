#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej4-wiimote-1.py.  Ejemplo de prueba de la libreria python-libcwiid
#--										 Mediante un menu de opciones se puede cambiar el estado del led 1
#-- 									 del wiimote, leer los acelerometros y calcular el pitch y roll
#-------------------------------------------------------------------------------
#-- Juan Gonzalez
#-- Antonio Jose Cerezo
#--------------------------------------------------------------------------------
#-- CEIEC. Centro de Innovacion Experimental del Conocimiento.
#-- Universidad Francisco de Vitoria
#--------------------------------------------------------------------------------
#-- LICENCIA GPL
#--------------------------------------------------------------------------------

import sys
import cwiid
import consola_io
import math

#-- Caracter de escape
ESC = '\x1B'

#-----------------
#-- Sacar el menu
#-----------------
def menu():
  print """

     Menu de opciones
     ----------------

     1.- Cambiar led 1
     2.- Leer acelerometros
     3.- Estado Bateria
     4.- Leer IR

  SP.- Volver a sacar el menu
  ESC.- Terminar
  """

def estado_bateria (state):
	bateria = state['battery']
	porcentaje = (100.0 * bateria / cwiid.BATTERY_MAX)
	print 'Battery:', int(porcentaje), '%'

#---------------------
#- Comienzo programa
#---------------------
led=0;
reintentos=0;
ok=False;
a_x= 0;
a_y= 0;
a_z= 0;

print 'Pulsa las teclas 1+2 en el Wiimote...'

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

#-- Encender el led 1
wiimote.led = cwiid.LED1_ON

#-- Activar los acelerometros
wiimote.rpt_mode = cwiid.RPT_ACC

#-- Activar los IR
wiimote.rpt_mode = cwiid.RPT_IR

#-- Sacar menu
menu()

#-- bucle principal
while 1:
  #-- Leer tecla
  c = consola_io.getkey()

  #-- Procesar tecla
  if c == '1':
    led ^= cwiid.LED1_ON;
    wiimote.led=led;
    print "Led 1 cambiado!"
  elif c=='2':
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

    if a_z!=0:
      roll = math.atan(a_x/a_z);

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

    #-- Sacar por pantalla
    print "X: %f, Y: %f, Z: %f.  Roll: %f, Pitch: %f" % (a_x,a_y,a_z,roll,pitch)

#-- Con la opcion 3 lo que hacermos es mostrar el porcentaje de la bateria que nos queda en el mando
  elif c=='3': estado_bateria(wiimote.state)
  elif c=='4': print wiimote.state['ir_src']

  elif c==' ': menu()
  elif c==ESC: break   #-- Salir del bucle

#-- Terminar
wiimote.close()
print "-- FIN --"
