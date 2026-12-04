from pyrobot.brain import Brain
from pywii.pywii import Wiimote
from pywii.wiicon import WiiconError
import sys, math

class WiiBrain (Brain):

	def __init__ (self, name, engine, address):
		Brain.__init__ (self, name, engine)
		self.__wiimote = Wiimote ()

		try:
			self.__wiimote.start (address)
		except WiiconError:
			print 'Error al iniciar servicio Bluetooth'

	def step (self):
		events = [ev.data for ev in self.__wiimote.getEvents () if ev.type == 'Motion']
		if events:
			motion = events [-1]
			
			angle = math.atan2 (motion.x, motion.z)
			angle /= math.pi / 4
			if angle > 1:
				angle = 1
			elif angle < -1:
				angle = -1
			
			forward = math.atan2 (motion.y, motion.z) + math.pi / 8
			forward /= math.pi / 4
			if forward > 1:
				forward = 1
			elif forward < -1:
				forward = -1

			self.robot.move (forward, -angle)

def INIT (engine):
	wiiBrain = WiiBrain ('WiiBrain', engine, '00:19:1D:9D:E9:33')
	return wiiBrain
