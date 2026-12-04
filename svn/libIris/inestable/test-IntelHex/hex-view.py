#!/usr/bin/env python
# -*- coding: iso-8859-15 -*-

# Description: Example of use of libIris
# Copyright (C) 2007 by Rafael Treviño Menéndez
# Author: Rafael Treviño Menéndez <skasi.7@gmail.com>
#         Juan Gonzalez <juan@iearobotics.com>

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

#---------------------------------------------------------
#-- Visualizacion de ficheros .HEX 
#---------------------------------------------------------

import sys
sys.path = ['..'] + sys.path
import IntelHex

FORMATOS = ['f1','f2','f3']

#--------------------------
#-- Analizar argumentos  
#--------------------------
# --- Primer argumento: fichero .hex
try:
  file = sys.argv [1]
except IndexError:
  print "Forma de uso: hex-view <fichero.hex> [Formato salida]"
  print "-Formato de salida:"
  print "   f1: Tabla con direccion - contenido. Formato por defecto"
  print "   f2: Direccion - bloques contiguos"
  print "   f3: Direccion - bloques de tamano maximo 16 palabras"
  print "-Ejemplo:"
  print "  hex-view ledp.hex f2"
  sys.exit(-1)

#--- Segundo argumento [opcional]: Formato
try:
  formato = sys.argv[2]
except IndexError:
  formato = "f1"

#-- Comprobar si el formato especificado es correcto
if not formato in FORMATOS:
  print "Formato desconocido"
  sys.exit(-1)

#-- Imprimir nombre del fichero 
print '\nFichero: "%s"' % file

#--------------------------
#-- Abrir fichero .hex
#-------------------------
try:
  fd = open(file)
except IOError:
  sys.stderr.write("Error al abrir fichero\n")
  sys.exit(-1)

#-----------------------
#-- Realizar el parseo
#-----------------------

#-- Parsear!! Se controlan los errores
try:
  hr = IntelHex.HexReader (fd)
except IntelHex.ReaderError,msg:
  print "Error: %s" % msg
  sys.exit(-1)

mem = hr.program ()
  
print "Palabras: %d" % (len(mem))
print ""

#--------------------------------------------
# Mostrar el fichero con el formato elegido
#--------------------------------------------
if formato == FORMATOS[0]:
  print (hr.outputTable1())
  
elif formato == FORMATOS[1]:
  #-- Imprimir
  print hr.outputBlocks1()

elif formato == FORMATOS[2]:
  #-- Imprimir
  print hr.outputBlocks16()
