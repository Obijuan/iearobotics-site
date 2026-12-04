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

import sys
sys.path = ['..'] + sys.path
import IntelHex


#--------------------------
#-- Analizar argumentos  
#--------------------------
# --- Primer argumento: fichero .hex
try:
  file = sys.argv [1]
except IndexError:
  print "Forma de uso: hex2python <fichero.hex> [nombre lista]"
  print "Ejemplo: "
  print "  hex2python ledp.hex ledp"
  sys.exit(0)

#--- Segundo argumento [opcional]: Nombre de la lista
try:
  prog_name = sys.argv[2]
except IndexError:
  prog_name = "prog"


#--------------------------
#-- Abrir fichero .hex
#-------------------------
try:
  fd = open(file)
except IOError:
  sys.stderr.write("Error al abrir fichero\n")
  sys.exit(-1)

#--- Parsear el fichero .hex
try:
  hr = IntelHex.HexReader (fd)
except IntelHex.ReaderError,msg:
  sys.stderr.write(str(msg))
  sys.stderr.write("\n")
  sys.exit(-1)

#------------------------
#-- Generar la salida
#------------------------
  
#-- Obtener el programa como una lista de bloques contiguos
cad = hr.outputPython(prog_name)

#-- Sacar por la salida estandar
sys.stdout.write("\n")
sys.stdout.write(cad)
sys.stdout.write("\n")
