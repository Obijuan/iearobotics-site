#!/usr/bin/env python
# -*- coding: iso-8859-15 -*-

# Description: libSkyBot is a library for comunication to SkyBots
# Copyright: (C) 2007 by Rafael Treviño Menéndez
# Authors: Juan González Gómez     <juan@iearobotics.com>
#          Rafael Treviño Menéndez <skasi.7@gmail.com>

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

import libStargate, time

class SkyBot:

	def __init__ (self, port = 0, logCallback = None, stateCallback = None):
		self.__server = libStargate.Generic (port, logCallback, stateCallback)
		# Hacer la configuración del robot
	
	def simular (self, command, params):
		pass
	
	def avanzar (self):
		pass

	def girarIzq (self):
		pass

	def girarDer (self):
		pass

	def rotarIzq (self):
		pass

	def rotarDer (self):
		pass
	
	def retroceder (self):
		pass
	
	def parar (self):
		pass
	
	def encenderLed (self):
		pass
	
	def apagarLed (self):
		pass
	
	def pausaTiempo (self, tiempo):
		pass
	
	def leerIR (self, code):
		pass
	
	def leerBumper (self, code):
		pass
	
	def leerPulsador (self, code):
		pass
