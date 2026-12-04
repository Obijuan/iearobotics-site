#! /usr/bin/python
# -*- coding: utf-8 -*-
#--------------------------------------------------------------------------------
#-- ej2-1-pygame-sonido.py.  Ejemplo de uso de Pygame. SONIDO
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
import pygame.mixer
import consola_io

#-- Caracter de escape
ESC = '\x1B'

#-----------------
#-- Sacar el menu
#-----------------
def menu():
  print """
  
     Menu de opciones
     ----------------
     
     1.- Sonido 1
     2.- Sonido 2
     3.- Sonido 3
     4.- Sonido 4
     
  SP.- Volver a sacar el menu
  ESC.- Terminar
  """

#---------------------
#- Comienzo programa
#---------------------
#pygame.mixer.init(22050,-16,1,4096)
pygame.mixer.init(22050,-16,2,4096)
sound1_file = os.path.join('data','brick.wav')
sound1 = pygame.mixer.Sound(sound1_file)

sound2_file = os.path.join('data','drip.wav')
sound2 = pygame.mixer.Sound(sound2_file)

sound3_file = os.path.join('data','eat.wav')
sound3 = pygame.mixer.Sound(sound3_file)

sound4_file = os.path.join('data','tuxok.wav')
sound4 = pygame.mixer.Sound(sound4_file)

#-- Sacar menu
menu()

#-- bucle principal
while 1:

  #-- Leer tecla
  c = consola_io.getkey()
  
  #-- Procesar tecla
  if   c=='1': 
    sound1.play()
  elif c=='2': 
    sound2.play()
  elif c=='3': 
    sound3.play()
  elif c=='4': 
    sound4.play()
  elif c==' ': menu()
  elif c==ESC: break   #-- Salir del bucle
 
#-- Terminar 
print "-- FIN --"






