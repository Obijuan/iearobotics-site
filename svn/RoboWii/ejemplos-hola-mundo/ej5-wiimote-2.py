#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej5-wiimote-2.py. Ejemplo de lectura de los acelerometros. Se leen constantemente y 
#-- 									se muestra en pantalla los valores de pitch y roll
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
import math
import sys


#-- Caracter de escape
ESC = '\x1B'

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

#-- bucle principal
while 1:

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

    #-- Sacar por pantalla
    str = "Roll: %.1f, Pitch: %.1f       " % (roll,pitch)
    sys.stdout.write(str)
    back='';
    for c in list(str):
      back+='\b'
    sys.stdout.write(back)

    

 
