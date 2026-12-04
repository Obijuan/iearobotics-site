#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej9-wiiboard-sensores.py.  Ejemplo de prueba de la libreria python-libcwiid
#--     para manejar la wiiboard. Se muestran en la consola los valores de los
#--     4 sensores de presion sin realizar ningun tipo de procesado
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
import time

#-- Imprimir una cadena y situar el cursor al comienzo
def print_back(str):
  sys.stdout.write(str)
  back='';
  for c in list(str):
    back+='\b'
  sys.stdout.write(back)
  sys.stdout.flush()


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
print "Estado de las Pilas: %d%%" % int(100.0 * state['battery'] / cwiid.BATTERY_MAX)

time.sleep(0.2)

#-- bucle principal
try:
    while 1:
       #-- Leer el estado de la wiiboard
       wiimote.request_status()
       state = wiimote.state

       #-- Leer los 4 sensores de presion
       a = state['balance']['left_top']
       b = state['balance']['right_top']
       c = state['balance']['left_bottom']
       d = state['balance']['right_bottom']
       
       #-- Imprimir en pantalla
       str = "A=%d, B=%d, C=%d, D=%d" % (a,b,c,d)
       print_back(str);
       time.sleep(0.1)  

#-- Terminar con Control-C
except KeyboardInterrupt:
  wiimote.close()
  print "\n-- FIN --"


