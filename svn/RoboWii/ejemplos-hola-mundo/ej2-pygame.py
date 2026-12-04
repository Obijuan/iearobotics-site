#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej2-pygame.py.  Ejemplo de uso de Pygame. Dibujo de un circulo y una linea  
#-------------------------------------------------------------------------------
#-- Juan Gonzalez 
#-- Antonio Jose Cerezo
#--------------------------------------------------------------------------------
#-- CEIEC. Centro de Innovacion Experimental del Conocimiento.
#-- Universidad Francisco de Vitoria
#--------------------------------------------------------------------------------
#-- LICENCIA GPL
#--------------------------------------------------------------------------------
import sys, pygame
import time

#-- Con esto lo que hacemos es crear un objeto del tipo pygame
pygame.init()

#-- Damos valores al tamaño de la ventana que se generara
size = width, height = 320, 240
black = 0, 0, 0
white = 255,255,255

#-- Generamos la ventana de la aplicacion usando el objeto de tipo pygame
screen = pygame.display.set_mode(size)

vox,voy = width/2, height/2

#-- Bucle infinito del programa principal
while 1:
#-- Bucle que se queda esperando un evento del programa.
    for event in pygame.event.get():
        if event.type == pygame.QUIT: sys.exit()

    vx,vy = (100,100)
#-- Pintamos el fondo de la ventana de negro
    screen.fill(black)
#-- Dibujamos un circulo en el centro de la ventana
    pygame.draw.circle(screen, white, (vox,voy), 5)
#-- Dibujamos una linea desde el centro de la ventan
    pygame.draw.line (screen, white, (vox, voy), (vox+vx, voy-vy))
#-- Bolcamos todos los cambios realizados en la ventana
    pygame.display.flip()
#-- Tiempo de espera
    time.sleep(0.01)

