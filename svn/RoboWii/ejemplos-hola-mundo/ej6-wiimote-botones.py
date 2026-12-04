#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej4-wiimote-1.py.  Ejemplo de acceso al boton pulsado del wiimote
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

#-- Caracter de escape
ESC = '\x1B'

#---------------------
#- Comienzo programa
#---------------------
reintentos = 0
ok = False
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

#-- Encender el led 1 del wiimote
wiimote.led = cwiid.LED1_ON

wiimote.rpt_mode = cwiid.RPT_BTN

try:
#-- bucle principal
	buttonsold = 0
	while 1:
		buttons = wiimote.state['buttons']
		if ((buttons == cwiid.BTN_LEFT) and (buttonsold != buttons)):
			print "Pulsada cruceta izquierda"
		elif ((buttons == cwiid.BTN_RIGHT) and (buttonsold != buttons)):
			print "Pulsada cruceta derecha"
		elif ((buttons == cwiid.BTN_UP) and (buttonsold != buttons)):
			print "Pulsada cruceta arriba"
		elif ((buttons == cwiid.BTN_DOWN) and (buttonsold != buttons)):
			print "Pulsada cruceta abajo"
		elif ((buttons == cwiid.BTN_A) and (buttonsold != buttons)):
			print "Pulsada boton A"
		elif ((buttons == cwiid.BTN_B) and (buttonsold != buttons)):
			print "Pulsada boton gatillo"
		elif ((buttons == cwiid.BTN_1) and (buttonsold != buttons)):
			print "Pulsada boton 1"
		elif ((buttons == cwiid.BTN_2) and (buttonsold != buttons)):
			print "Pulsada boton 2"
		elif ((buttons == cwiid.BTN_HOME) and (buttonsold != buttons)):
			print "Pulsada boton HOME"
		elif ((buttons == cwiid.BTN_MINUS) and (buttonsold != buttons)):
			print "Pulsada boton -"
		elif ((buttons == cwiid.BTN_PLUS) and (buttonsold != buttons)):
			print "Pulsada boton +"
		buttonsold = buttons

except KeyboardInterrupt:
	#-- Terminar 
	print "-- FIN --"

