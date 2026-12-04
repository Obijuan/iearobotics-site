#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej7-wiimote-botones-pygame.py.
#--	Monitorizacion del estado del wiimote.
#-------------------------------------------------------------------------------
#-- Juan Gonzalez 
#-- Antonio Jose Cerezo
#--------------------------------------------------------------------------------
#-- CEIEC. Centro de Innovacion Experimental del Conocimiento.
#-- Universidad Francisco de Vitoria
#--------------------------------------------------------------------------------
#-- LICENCIA GPL
#--------------------------------------------------------------------------------
import sys, pygame, math
import time
import cwiid

def pintar_leds(leds,pygame):
	if leds["led1"]==True:
		pygame.draw.polygon(screen, blue, [(14,269),(18,269),(18,273),(14,273)])
#		pygame.draw.circle(screen, blue, (16,271), 3)
	if leds["led2"]==True:
		pygame.draw.polygon(screen, blue, [(27,269),(31,269),(31,273),(27,273)])
#		pygame.draw.circle(screen, blue, (30,271), 3)
	if leds["led3"]==True:
		pygame.draw.polygon(screen, blue, [(41,269),(45,269),(45,273),(41,273)])
#		pygame.draw.circle(screen, blue, (43,271), 3)
	if leds["led4"]==True:
		pygame.draw.polygon(screen, blue, [(54,269),(58,269),(58,273),(54,273)])
#		pygame.draw.circle(screen, blue, (56,271), 3)

def estado_bateria (state):
	bateria = state['battery']
	porcentaje = (100.0 * bateria / cwiid.BATTERY_MAX)
	return 'Battery: ' + str(int(porcentaje)) + '%'

def girar (perfil_lateral):
	perfil_lateral = pygame.transform.rotate(perfil_lateral, 45)

def deteccion_botones (list_botones,botones,cont=0):
	if (botones >0) and (cont<11):
		if botones >= list_botones[cont]:
			deteccion_botones(list_botones,botones-list_botones[cont],cont+1)
			if ((list_botones[cont] == cwiid.BTN_LEFT)):
#-- Dibujamos un circulo en el centro de la ventana)
				pygame.draw.circle(screen, black, (23,50), 5)
		#		print "Pulsada cruceta izquierda"
			elif ((list_botones[cont] == cwiid.BTN_RIGHT)):
				pygame.draw.circle(screen, black, (46,50), 5)
		#		print "Pulsada cruceta derecha"
			elif ((list_botones[cont] == cwiid.BTN_UP)):
				pygame.draw.circle(screen, black, (35,37), 5)
#				print "Pulsada cruceta arriba"
			elif ((list_botones[cont] == cwiid.BTN_DOWN)):
				pygame.draw.circle(screen, black, (35,60), 5)
		#		print "Pulsada cruceta abajo"
			elif ((list_botones[cont] == cwiid.BTN_A)):
				pygame.draw.circle(screen, black, (35,95), 10)
		#		print "Pulsado boton A"
			elif ((list_botones[cont] == cwiid.BTN_B)):
				pygame.draw.circle(screen, black, (163,75), 10)
		#		print "Pulsado boton gatillo"
			elif ((list_botones[cont] == cwiid.BTN_1)):
				pygame.draw.circle(screen, black, (36,223), 5)
		#		print "Pulsado boton 1"
			elif ((list_botones[cont] == cwiid.BTN_2)):
				pygame.draw.circle(screen, black, (36,250), 5)
		#		print "Pulsao boton 2"
			elif ((list_botones[cont] == cwiid.BTN_HOME)):
				pygame.draw.circle(screen, black, (35,145), 5)
		#		print "Pulsado boton HOME"
			elif ((list_botones[cont] == cwiid.BTN_MINUS)):
				pygame.draw.circle(screen, black, (15,145), 5)
		#		print "Pulsado boton -"
			elif ((list_botones[cont] == cwiid.BTN_PLUS)):
				pygame.draw.circle(screen, black, (56,145), 5)
		#		print "Pulsado boton +"
		else:
			deteccion_botones(list_botones,botones,cont+1)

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

led = 0
leds = {"led1":False,"led2":False,"led3":False,"led4":False}
rumble = 0
list_botones = [cwiid.BTN_PLUS,cwiid.BTN_UP,cwiid.BTN_DOWN,cwiid.BTN_RIGHT,cwiid.BTN_LEFT,cwiid.BTN_HOME,cwiid.BTN_MINUS,cwiid.BTN_A,cwiid.BTN_B,cwiid.BTN_1,cwiid.BTN_2]

#-- Con esto lo que hacemos es crear un objeto del tipo pygame
pygame.init()

#-- Damos valores al tamaño de la ventana que se generara
size = width, height = 700, 350
black = 0, 0, 0
white = 255,255,255
blue = 19,204,255
font = pygame.font.Font(None, 30)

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

#-- Inicializamos los botones para el mando.
wiimote.rpt_mode = cwiid.RPT_ACC | cwiid.RPT_BTN

#-- Generamos la ventana de la aplicacion usando el objeto de tipo pygame
screen = pygame.display.set_mode(size)

#-- Cargamos la imagen de una bola en la ventana creada anteriormente
mando = pygame.image.load("wiimote.png")
perfil_lateral = pygame.image.load("wiimote-lateral.png")
perfil_trasero = pygame.image.load("wiimote-perfil-trasero.png")

mandorect = mando.get_rect()
perfil_lateralrect = perfil_lateral.get_rect(center=(350,155))
perfil_traserorect = perfil_trasero.get_rect(center=(600,155))

screen.fill(black)
screen.blit(mando, mandorect)
screen.blit(perfil_lateral, perfil_lateralrect)
screen.blit(perfil_trasero, perfil_traserorect)

text_pitch = font.render(str(estado_bateria(wiimote.state)), True, white, black)
screen.blit(text_pitch, (5,315))

pygame.display.flip()

#-- Bucle infinito del programa principal
while 1:
#-- Bucle que se queda esperando un evento del programa.
	for event in pygame.event.get():
		if event.type == pygame.MOUSEMOTION:
			x, y = event.pos
#			print "x: ", x, " y: ", y
		if event.type == pygame.MOUSEBUTTONDOWN:
			if (x>10 and y>270) and (x<20 and y<275):
				leds["led1"] ^= True
				led ^= cwiid.LED1_ON
				wiimote.led = led
			elif (x>24 and y>270) and (x<35 and y<275):
				leds["led2"] ^= True
				led ^= cwiid.LED2_ON
				wiimote.led = led
			elif (x>38 and y>270) and (x<48 and y<275):
				leds["led3"] ^= True
				led ^= cwiid.LED3_ON
				wiimote.led = led
			elif (x>48 and y>270) and (x<60 and y<275):
				leds["led4"] ^= True
				led ^= cwiid.LED4_ON
				wiimote.led = led
			elif ((x>17 and y>278) and (x<53 and y<290)):
				rumble ^= 1
				wiimote.rumble = rumble
#			print "x: ", x, " y: ", y
		if event.type == pygame.QUIT:
			wiimote.close()
			sys.exit()

	screen.fill(black)
#	screen.blit(mando, mandorect)

#-- Comprobamos el estado de la bola para controlar que no se salga de las dimensiones de la ventana
	buttons = wiimote.state['buttons']
	screen.blit(mando, mandorect)
	deteccion_botones(list_botones,buttons)
	

#	screen.blit(perfil_lateral,perfil_lateralrect)
	(pitch,roll) = wiimote_pitch_roll(wiimote)

	perfil_lateral_rot = pygame.transform.rotate(perfil_lateral, pitch)
	perfil_lateralrect_rot = perfil_lateral_rot.get_rect(center=(350,155))
	screen.blit(perfil_lateral_rot,perfil_lateralrect_rot)

	perfil_trasero_rot = pygame.transform.rotate(perfil_trasero, roll)
	perfil_traserorect_rot = perfil_trasero_rot.get_rect(center=(600,155))
	screen.blit(perfil_trasero_rot,perfil_traserorect_rot)



#-- Mostramos los cambios en la ventana mediante pintar el fondo de negro, pintar la pelota
#-- en dicha ventana y bolcar todos los cambios sobre la ventana

	text_bateria = font.render(str(estado_bateria(wiimote.state)), True, white, black)
	screen.blit(text_bateria, (5,315))
	pintar_leds(leds,pygame)

	

	pygame.display.flip()
	time.sleep(0.01)

