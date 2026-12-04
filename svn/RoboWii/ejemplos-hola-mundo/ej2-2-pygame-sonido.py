#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej2-2-pygame-sonido.py.  Ejemplo de uso de Pygame. SONIDO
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
import os
import pygame
import pygame.mixer
import time

#---------------------
#- Comienzo programa
#---------------------

pygame.init()
size = width, height = 320, 240
black = 0, 0, 0

#-- Generamos la ventana de la aplicacion usando el objeto de tipo pygame
screen = pygame.display.set_mode(size)

#-- Inicializar sonidos
pygame.mixer.init(22050,8,1,2048)
sound1_file = os.path.join('data','Bubo.wav')
sound1 = pygame.mixer.Sound(sound1_file)

sound2_file = os.path.join('data','vocal-a.wav')
sound2 = pygame.mixer.Sound(sound2_file)

sound3_file = os.path.join('data','eat.wav')
sound3 = pygame.mixer.Sound(sound3_file)

sound4_file = os.path.join('data','tuxok.wav')
sound4 = pygame.mixer.Sound(sound4_file)

#-- bucle principal
while 1:
  #-- Comprobar si programa terminado
  for event in pygame.event.get():
    if event.type == pygame.QUIT: 
        sys.exit()
    elif event.type == pygame.KEYDOWN:
      if event.key==pygame.K_1:
        sound1.play()
      elif event.key==pygame.K_2:
        sound2.play()

  #-- Mostrar en pantalla
  screen.fill(black)
  pygame.display.flip()
  time.sleep(0.01)







