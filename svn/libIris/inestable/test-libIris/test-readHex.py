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


#-- Volcar la memoria
def dump(data):
	print "Dir: Contenido"
	print "---- ---------"
	for addres,palabra in data:
		print "%04X: %04X" % (addres, palabra[0]*0x100 + palabra[1])

#-- Volcar los bloques
def dump_blocks(program):
  for block in program:
    print "Comienzo: %04X" % (block[0])
    cad=["%04X" % (palabra) for palabra in block[1:]]
    print " ".join(cad);
    print ""  

# Parameter analisys
try:
	file = sys.argv [1]
except IndexError:
	file = "ledp.hex"
	
# Verbose output
print 'File: "%s"' % file


hr = IntelHex.HexReader ()
fd = open (file)
data = hr.readHex (fd)

#-- Visualizacion 1: tabla con direccion y contenido
dump(data)
print ""

#-- Visualizacion 2: lista de bloaues
print "---------------------- Vista 2 ---------------------------"
program = hr.dataBlocks(data)
dump_blocks(program)
prog2 = hr.dataBlocks16(data)
dump_blocks(prog2)
