#!/usr/bin/env python
# -*- coding: iso-8859-15 -*-

# Description: File downloader library for SkyPIC
# Copyright (C) 2007 by Rafael Treviño Menéndez
# Author: Rafael Treviño Menéndez <skasi.7@gmail.com>

# This program is free software; you can redistribute it and/or
# modify it under the terms of the GNU Library General Public
# License as published by the Free Software Foundation; either
# version 2 of the License, or (at your option) any later version.

# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Library General Public License for more details.

# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.

import serial, time, urllib2

#############
# CONSTANTS #
#############

VERSION = '1.0'

###################
# STATE CONSTANTS #
###################

WRITING_START=1      #-- Comienzo de la escritura
WRITING_INC=2        #-- Escritura de una palabra
WRITING_END=3        #-- Fin de la escritura

############################
# TIMEOUT VALUES (seconds) #
############################

TIMEOUT_IDENT = 0.1
TIMEOUT_WRITING = 0.3

#################
# URL CONSTANTS #
#################

URL_BASE = 'http://www.iearobotics.com/proyectos/stargate/servidores/'
URL_DICT = {'sg-echo' : 'sg-echo-pic16F876A-skypic-0-BOOT.hex',
		'sg-generic' : 'sg-generic-pic16f876a-skypic-0-BOOT.hex',
		'sg-null' : 'sg-null-pic16F876A-skypic-0-BOOT.hex',
		'sg-picp' : 'picp-pic16f876-skypic-2.hex',
		'sg-servos8' : 'sg-servos8-pic16f876-skypic.hex'}

class ReaderError (Exception):
	pass

class HexReader:

  # Read a program from fd and return its contents
  def readHex (self, fd):
    # Read file
    lines = fd.readlines ()
    fd.close ()

    # Init variables
    prog = []

    for line in lines:
      if line [0] != ':':
        raise ReaderError, 'Bad HEX file format: Bad begin.'

      count = int (line [1:3], 16)
      addr = int (line [3:7], 16) / 2
      rectype = int (line [7:9], 16)

      #-- Si es un registro de tipo 1 se termina
      if rectype == 1:
        return prog

      #-- Si es un registro mayor a 1 se ignora
      #-- Los registro de tipo 4 no tengo muy claro para que son
      #-- Creo que indican cual es la direccion de comienzo del
      #-- programa
      if rectype > 1:
        continue

      for loop in xrange (0, count / 2):
        data = (int (line [11 + 4 * loop: 13 + 4 * loop], 16),
                int (line [9 + 4 * loop: 11 + 4 * loop], 16))
        if data [0] > 0x3F:
          raise ReaderError, 'Bad HEX file format: Bad data register.'
        prog.append ((addr, data))
        addr += 1

    raise ReaderError, 'Bad HEX file format: Bad end.'
    
  #-----------------------------------------------------------------  
  #-- Leer una memoria y agruparla en bloques contiguos de datos
  #-----------------------------------------------------------------
  def dataBlocks(self,data):
  
    #-- Obtener la primera tupla
    address, (d0, d1) = data [0]
    del data [0]
    a = address
  
    #-- Inicializar programa. Un programa es una lista de bloques contiguos
    #-- de palabras
    program = []
    
    #-- Comenzar el primer bloque. Situar el primer elemento
    block = [a, (d0 * 0x100 + d1)]
  
    #-- Repetir para cada palabra del fichero .hex
    while len (data):
    
      #-- Obtener la siguiente palabra y su direccion
      address, (d0, d1) = data [0]
      del data [0]
      
      #-- Si la palabra esta a continuacion de la anterior
      if address== a + 1: 
        #-- Anadir palabra al bloque
        block.append (d0 * 0x100 + d1)
        a = address
      else:  
        #-- La palabra NO es contigua
        #-- Hay dos casos:
        #-- 1) Que este en el mismo subbloque de 8. En ese caso se considera
        #-- que forman parte del mismo bloque. Los "gaps" se rellenan con ceros
        #-- 2) Que esten en diferentes subbloques. Eso significa que 
        #--    pertenecen a bloques separados.
        if address/8 == (a+1)/8:  #-- Caso 1. Mismo subbloque
          block.extend ((address - (a + 1)) * [0])
          block.append (d0 * 0x100 + d1)
          a = address
        else:   #-- Caso 2: Distinto Bloque
          #-- Anadir el bloque actual al programa
          #-- Pero SOLO si es un bloque de codigo. Es decir, si su direccion
          #-- de inicio esta por debajo de 0x2000. A partir de esa direccion
          #-- lo que se tiene es la configuracion
          program.append (block)
          
          #-- Crear el bloque nuevo. Meter el primer elemento
          a = address
          block = [a, (d0 * 0x100 + d1)]
        
    #-- Falta por añadir al programa el ultimo bloque leido
    #-- Solo se anade si es de CODIGO y NO si es de configuracion    
    program.append (block)
      
    return program
    
    
  #-------------------------------------------------------------------
  #-- Salida en formato python de un programa
  #-- Se crea una cadena con syntaxis python con el codigo maquina
  #-- El parametro name es el nombre del programa en el codigo python
  #-------------------------------------------------------------------
  def outputPython(self,program,name="prog"):
  
    #-- Comienzo de la cadena
    prog_str = "%s=[" % (name)
    
    #-- Recorrer todos los bloques y pasarlos a un string
    for block in program:
      cad=["0x%04X" % (palabra) for palabra in block]
      prog_str = prog_str + "[" + ", ".join(cad) + "],"
      
    #-- Final de la cadena  
    prog_str+="]"  
    
    #-- Devolver la cadena
    return prog_str  
         
    
class IrisError (Exception):
	pass

class Iris:

	def __init__ (self, serialName, serial = None, logCallback = None, stateCallback = None):
		self.__serialName = serialName
		self.__serial = serial
		self.__managed = False
		self.__baudrate = None
		self.__log = logCallback
		self.__state = stateCallback
		if self.__serial:
			self.__managed = True
			self.__baudrate = self.__serial.baudrate
	
	def __openSerial (self):
		# Open and serial port
		try:
			self.__serial = serial.Serial (self.__serialName, 38400)
		except serial.SerialException:
			raise IrisError, 'Unable to open %s port.' % self.__serialName

		# Empty buffers
		self.__serial.flushInput ()
		self.__serial.flushOutput ()

		if self.__log:
			self.__log ('Serial port %s opened.' % self.__serialName)
	
	def __skypicReset (self):
		self.__serial.setDTR (0)
		time.sleep (0.5)
		self.__serial.setDTR (1)

	def __identBootloader (self):
		# Configure Port
		self.__serial.timeout = TIMEOUT_IDENT

		if self.__log:
			self.__log ('Identifing bootloader. (press skypic reset button if hangs)')

		# Timeout or bad reply
		for i in xrange (60):
			
			# Send identification
			self.__serial.write ('\xEA')
		
			# Wait reply
			id = self.__serial.read (1)
			
			self.__serial.flushOutput ()

			if len (id) == 1 and id == '\xEB':
				break
		else:
			raise IrisError, 'Bootloader not identified.'

	def __write (self, prog):
		self.__serial.timeout = TIMEOUT_WRITING

		if self.__state:
			self.__state (WRITING_START, 0, len (prog))
		#-- Writting algorithm: 
		#--  1)	Find contiguous blocks with length less or equal to 0
		#--  2) Write the block
		
		while len (prog):

			data = []
			
			# Initial address and data
			address, (d0, d1) = prog [0]
			
			data.append (d0)
			data.append (d1)

			a = address

			# Find the next contiguous block with a
			# length less or equal to 32 words (16 double-words)
			for i in xrange (1, 16):
				try:
					b, (d0, d1) = prog [i]
				except IndexError:
					break
				if a + 1 == b:
					data.append (d0)
					data.append (d1)
					a = b
				else:
					break;

			count = len (data)
			del prog [:count / 2]

			if self.__state:
				self.__state (WRITING_INC, count / 2, 0)

			# Calcule the checksum
			chk = sum (data)
			
			#print 'address: %x %x' % (address >> 8, address & 0xFF)
			
			# Write down!
			self.__serial.write ('\xE3')
			self.__serial.write ('%c%c' % (chr (address >> 8 & 0xFF), chr (address & 0xFF)))
			self.__serial.write (chr (count & 0xFF))
			self.__serial.write (chr (chk & 0xFF))
			for d in data:
				self.__serial.write (chr (d))

			# Wait reply (data ok?)
			ch = self.__serial.read (1)
			if ch != '\xE7':
				raise IrisError, 'Data error.'

			# Wait reply (write ok?)
			ch = self.__serial.read (1)
			if ch != '\xE4':
				raise IrisError, 'Write error.'

		if self.__state:
			self.__state (WRITING_END, 0, 0)

		if self.__log:
			self.__log ('Writting... OK')

	def __sendDone (self):
		# Write Done
		self.__serial.write ('\xED')
		
		# Wait reply
		ch = self.__serial.read (1)
		if ch != '\xE4':
			raise IrisError, 'Done Error'

		if self.__log:
			self.__log ('Activating program... OK')
		
	def download (self, file):
		fd = None
		try:
			fd = open (file)
		except IOError:
			url = URL_DICT.get (file, None)
			if url:
				file = '%s%s%s%s' % (URL_BASE, file, '/download/', url)
				
			try:
				fd = urllib2.urlopen (file)
			except ValueError, URLError:
				raise IrisError, 'Invalid filename or url "%s".' % file
			
			if self.__log:
				self.__log ('File from "%s" opened.' % file)
		else:
			if self.__log:
				self.__log ('File "%s" opened.' % file)
		
		if self.__managed:
			self.__serial.baudrate = 38400
		else:
			self.__openSerial ()
		try:
			self.__skypicReset ()
			self.__identBootloader ()
			hr = HexReader ()
			self.__write (hr.readHex (fd))
			self.__sendDone ()
		except IrisError:
			if self.__managed:
				self.__serial.baudrate = self.__baudrate
			else:
				self.__serial.close ()
				self.__serial = None
			raise
		else:
			if self.__managed:
				self.__serial.baudrate = self.__baudrate
			else:
				self.__serial.close ()
				self.__serial = None
