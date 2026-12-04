#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej2-pygame.py.  Ejemplo de uso de Pygame. Una ventana en la aparece una bola
#--									rebotanto  dentro de ella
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
speed = [2, 2]
black = 0, 0, 0

#-- Generamos la ventana de la aplicacion usando el objeto de tipo pygame
screen = pygame.display.set_mode(size)

#-- Cargamos la imagen de una bola en la ventana creada anteriormente
ball = pygame.image.load("ball.png")
ballrect = ball.get_rect()

#-- Bucle infinito del programa principal
while 1:
#-- Bucle que se queda esperando un evento del programa.
    for event in pygame.event.get():
        if event.type == pygame.QUIT: sys.exit()

#-- Comprobamos el estado de la bola pora controlar que no se salga de las dimensiones de la ventana
    ballrect = ballrect.move(speed)
    if ballrect.left < 0 or ballrect.right > width:
        speed[0] = -speed[0]
    if ballrect.top < 0 or ballrect.bottom > height:
        speed[1] = -speed[1]

#-- Mostramos los cambios en la ventana mediante pintar el fondo de negro, pintar la pelota
#-- en dicha ventana y bolcar todos los cambios sobre la ventana
    screen.fill(black)
    screen.blit(ball, ballrect)
    pygame.display.flip()
    time.sleep(0.01)

