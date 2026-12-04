#! /usr/bin/python
# -*- coding: utf-8 -*-
#-------------------------------------------------------------------------------
#-- ej10-wiiboard-peso.py.  Ejemplo de prueba de la libreria python-libcwiid
#--     para manejar la wiiboard. Se muestran en la consola los valores de los
#--     4 sensores de presion (normalizados) y el peso del individuo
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
import time

#-- Imprimir una cadena y situar el cursor al comienzo
def print_back(str):
  sys.stdout.write(str)
  back='';
  for c in list(str):
    back+='\b'
  sys.stdout.write(back)
  sys.stdout.flush()

#-- Leer los valores normalizados de los 4 sensores
def leer_sensores(wiimote,calibration):
  wiimote.request_status()
  state = wiimote.state

  sensor = 'left_top'
  valor = state['balance'][sensor]
  valor0 = calibration[sensor][0]
  valor1 = calibration[sensor][1]
  a = 1700 * float((valor - valor0)) / float((valor1-valor0))

  sensor = 'right_top'
  valor = state['balance'][sensor]
  valor0 = calibration[sensor][0]
  valor1 = calibration[sensor][1]
  b = 1700 * float((valor - valor0)) / float((valor1-valor0))

  sensor = 'left_bottom'
  valor = state['balance'][sensor]
  valor0 = calibration[sensor][0]
  valor1 = calibration[sensor][1]
  c = 1700 * float((valor - valor0)) / float((valor1-valor0))

  sensor = 'right_bottom'
  valor = state['balance'][sensor]
  valor0 = calibration[sensor][0]
  valor1 = calibration[sensor][1]
  d = 1700 * float((valor - valor0)) / float((valor1-valor0))

  return (a,b,c,d)

#---------------------
#- Comienzo programa
#---------------------
reintentos=0;
ok=False;

print 'Pulsa el boton de sync de la wiiboard (donde estan las pilas)...'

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
#-- Encender el led de la wii-board
wiimote.led = cwiid.LED1_ON

#-- Activar la wii-board
wiimote.rpt_mode = cwiid.RPT_BALANCE

print "CONEXION ESTABLECIDA"

#-- Leer el estado de las baterias
wiimote.request_status()
state = wiimote.state
pilas = int(100.0 * state['battery'] / cwiid.BATTERY_MAX)
print "Estado de las Pilas: %d%%" % pilas

#-- Obtener los valores de calibracion, usados para calcular
#-- los valores normalizados de los sensores de presion
balance_calibration = wiimote.get_balance_cal()
calibration = {'right_top'   : balance_calibration[0],
						   'right_bottom': balance_calibration[1],
						   'left_top'    : balance_calibration[2],
						   'left_bottom' : balance_calibration[3]   }

time.sleep(0.2)

#-- bucle principal
try:
    while 1:

       #-- Leer los valores normalizados de los sensores
       a,b,c,d = leer_sensores(wiimote,calibration)

       #-- Calcular el peso, en Kg
       peso = (a+b+c+d)/100.0       

       #-- Imprimir la informacion en la consola
       str = "A=%5d, B=%5d, C=%5d, D=%5d, peso= %.1f Kg  " % (a,b,c,d,peso)
       print_back(str);
       time.sleep(0.1)  

#-- Terminar con Control-C
except KeyboardInterrupt:
  wiimote.close()
  print
  print "-- FIN --"


