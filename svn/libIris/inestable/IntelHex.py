#!/usr/bin/env python
# -*- coding: iso-8859-15 -*-

# Description: File downloader library for SkyPIC
# Copyright (C) 2007 by Rafael Treviño Menéndez
# Author: Rafael Treviño Menéndez <skasi.7@gmail.com>
#         Juan Gonzalez Gomez <juan@iearobotics.com>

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


#############
# CONSTANTS #
#############

VERSION = '1.0'

class ReaderError (Exception):
  pass

#--------------------------------------------------------------------------
#- FORMATOS DE DATOS. En esta libreria se usan tres tipos de formatos 
#-  para representar la informacion que hay en un fichero .HEX
#-
#- FORMATO 1: Memoria (mem). Se asocia cada direccion con su palabra.
#    Es una lista de tuplas (direccion,palabra). La palabra se representa
#    a su vez mediante una otra tupla con su byte alto y su byte bajo
#    El formato lo podemos expresar asi: 
#    mem = [tupla1, tupla2....] = [(dir1, pal1), (dir2,pal2), ...] =
#        = [ (dir1, (dato1h,dato1l)), (dir2,(dato2h,dato2l)), ... ]
#    Este es el formato mas generico
#
#- FORMATO STANDAR INTERNO
#- FORMATO 2: Lista de bloques. Los contenidos que estan en posiciones de
#    memoria consecutivas se agrupan en bloques. La representacion es una
#    lista de bloques:
#    programa = [bloque1, bloque2.....] Cada uno de estos bloques es a su 
#    vez una lista de PALABRAS (no bytes). La primera palabra es la direccion
#    de comienzo del bloque
#    bloque1 = [direccion, palabra1, palabra2,.....]
#
#- FORMATO 3: Lista de bloques de 16 palabras. Es el mismo que el formato 2
#    pero ahora los bloques son como maximo de 16 palabras
#----------------------------------------------------------------------------


#------------------------------
#- Clase principal 
#-----------------------------
class HexReader:

  #-- Importa listas en formato 2 (el formato 'standar' por así decirlo
  def __init__ (self, fd = None, data = None):
    if fd:
      self.__fd = fd
      self.__program = self.__readHex ()
    
    if data:
      self.__program = data

  # Read a program from fd and return its contents
  
  #--------------------------------------------------------------
  # Funciona principal para analizar ficheros .HEX.
  # ENTRADAS: Descriptor del fichero
  # DEVUELVE: Una lista en el FORMATO 2 (bloques contiguos)
  #--------------------------------------------------------------
  def __readHex (self):

    #-- Leer las lineas del fichero .hex
    lines = self.__fd.readlines ()

    # Inicializar las listas de salida
    mem = []
    block = []

    lastAddr = None

    #-- Recorrer todas las lineas del fichero
    for line in lines:
    
      #-- FORMAT .HEX
      #-- CAMPO 1. (1 byte) Comienzo de linea. Caracter ':'
      if line [0] != ':':
        raise ReaderError, 'Error en formato HEX: Comienzo de linea incorrecto'

      #-- CAMPO 2. (2 bytes) Numero de bytes de los datos
      count = int (line [1: 3], 16)
      
      #-- CAMPO 3. (2 bytes) Direccion de comienzo de los datos
      addr = int (line [3: 7], 16) / 2
      if lastAddr and lastAddr != addr:
        if (lastAddr - 1) / 8 != (addr / 8):
          mem.append (block)
          block = [addr]
        else:
          block.extend ([0] * (addr - lastAddr))
      elif not lastAddr:
        block = [addr]
      
      #-- CAMPO 4. (1 byte). Tipo de comando (registro)
      rectype = int (line [7: 9], 16)

      #-- El registro de tipo 1 indica que es el final del fichero
      #-- Si es asi se termina y se devuelve el contenido leido
      if rectype == 1:
        return mem

      #-- Si es un registro mayor a 1 se ignora
      #-- Los registro de tipo 4 no tengo muy claro para que son
      #-- Creo que indican cual es la direccion de comienzo del
      #-- programa
      #-- Los registros normales son los de tipo 0 (datos)
      if rectype > 1:
        continue

      #-- Inicializar Checksum
      chk = count + (addr * 2 & 0xFF) + (addr >> 7) + rectype

      #-- CAMPO 5: Datos. Una cadena de "count" bytes. Se deben interpretar
      #-- como palabras. El primer byte es el bajo y el segundo el alto
      for loop in xrange (0, count / 2):
        #-- Crear la tupla con el (byte alto, byte bajo)
        data = (int (line [11 + 4 * loop: 13 + 4 * loop], 16),
                int (line [9 + 4 * loop: 11 + 4 * loop], 16))

        chk += data [0] + data [1]
        data = data [0] * 0x100 + data [1]
                
        #-- En el pic las palabras son de 14 bits por lo que data
        #-- NUNCA puede ser mayor de 0x3FFF
        if data > 0x3FFF:
          raise ReaderError, 'Error en formato HEX: Palabra incorrecta'
          
        #-- Anadir la tupla con la direccion y data
        block.append (data)
        
        #-- Incrementar la direccion
        addr += 1

      #-- Checksum del fichero
      checksum = int (line [9 + count * 2: 11 + count * 2], 16)
      chk = (0x100 - chk & 0xFF) & 0xFF

      #-- Comprobación del checksum
      if chk != checksum:
        raise ReaderError, 'Error en formato HEX: Fallo en checksum'

      lastAddr = addr

    raise ReaderError, 'Error en formato HEX: Final erroneo'

  #-- Formato 1
  def program (self):
    program = []
    for block in self.__program:
      addr = block [0]
      program.extend ((addr + offset, (ins >> 8, ins & 0XFF )) for offset, ins in enumerate (block [1:]))
    return program

  #-- Formato 2
  def dataBlocks (self):
    return self.__program

  #-- Formato 3
  def dataBlocks16 (self):
    program = []
    for block in self.__program:
      addr = block [0]
      program.extend ([[addr + offset - 1] + block [offset: offset + 16] for offset in xrange (1, len (block) - 1, 16)])

    return program
  
  #-------------------------------------------------------------------
  #-- Salida en formato python de un programa
  #-- Se crea una cadena con sintaxis python con el codigo maquina
  #-- El parametro name es el nombre del programa en el codigo python
  #-- ENTRADAS:
  #--     -program: LIsta de bloques en FORMATO 2 o 3
  #--     -name: Cadena a asignar como nombre a la lista de salida
  #-- DEVUELVE: Una cadena con la lista, en formato PYTHON
  #-------------------------------------------------------------------
  def outputPython(self, name="prog"):
  
    #-- Comienzo de la cadena
    prog_str = "%s=[" % (name)
    
    #-- Recorrer todos los bloques y pasarlos a un string
    for block in self.__program:
      cad=["0x%04X" % (palabra) for palabra in block]
      prog_str = prog_str + "[" + ", ".join(cad) + "],"
      
    #-- Final de la cadena  
    prog_str+="]"  
    
    #-- Devolver la cadena
    return prog_str
  
    #-- Devolver la cadena (versión compacta, sustituye el resto)
    #-- return '%s = [%s]' % (name, ', '.join (['[%s]' % (', '.join (["0x%04X" % palabra for palabra in block])) for block in self.__program]))
  
  #------------------------------------------------------------
  #-- Salida como una tabla Direccion - Contenido
  #-- ENTRADAS: mem: Memoria en FORMATO 1
  #------------------------------------------------------------  
  def outputTable1(self):
    #-- Volcar la memoria
    lines = []
    for block in self.__program:
      address = block [0]
      lines.extend (['%04X: %04X' % (address + offset, ins) for offset, ins in enumerate (block [1:])])
    return 'Dir: Contenido\n---- ---------\n%s\n' % '\n'.join (lines)

  #-------------------------------------------------
  #-- Salida como bloques. Direccion - Bloque
  #-- ENTRADAS: data: datos en FORMATO 2 o 3
  #-------------------------------------------------
  def outputBlocks1(self):
    salida=""
    for block in self.__program:
      salida+= "Direccion: %04X\n" % (block[0])
      cad=["%04X" % (palabra) for palabra in block[1:]]
      salida= salida + " ".join(cad)
      salida+="\n\n"
    return salida

    #-- Versión compacta (sustituye al resto)
    #-- return ''.join (['Direccion: %04X\n%s\n\n' % (block [0], ' '.join (["%04X" % (palabra) for palabra in block[1:]])) for block in self.__program])

  #-------------------------------------------------
  #-- Salida como bloques. Direccion - Bloque
  #-- ENTRADAS: data: datos en FORMATO 2 o 3
  #-------------------------------------------------
  def outputBlocks16(self):
    salida=""
    for block in self.dataBlocks16 ():
      salida+= "Direccion: %04X\n" % (block[0])
      cad=["%04X" % (palabra) for palabra in block[1:]]
      salida= salida + " ".join(cad)
      salida+="\n\n"
    return salida

    #-- Versión compacta (sustituye al resto)
    #-- return ''.join (['Direccion: %04X\n%s\n\n' % (block [0], ' '.join (["%04X" % (palabra) for palabra in block[1:]])) for block in self.dataBlocks16 ()])
