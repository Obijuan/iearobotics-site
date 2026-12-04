#!/usr/bin/env python
# -*- coding: iso-8859-15 -*-

# Copyright: (C) 2007 by Juan González Gómez
#            (C) 2007 by Rafael Treviño Menéndez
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

#-----------------------------------------------------------------------
# Grabacion de firmware a bajo nivel para la tarjeta Skypic
#
# LICENCIA GPL
#-----------------------------------------------------------------------

import sys
sys.path = ['..'] + sys.path
import libStargate.Picp
import libIris.IntelHex
import libIris.Pic16_Firmware

bootloader=[[0x0000, 0x0000, 0x158A, 0x160A, 0x2E88],
[0x1E80, 0x158A, 0x160A, 0x2E80, 0x018A, 0x158A, 0x160A, 0x2E83, 0x0000, 0x1E03,
0x2E83, 0x1683, 0x3087, 0x0086, 0x1283, 0x0186, 0x3090, 0x0098, 0x1683, 0x1518,
0x1698, 0x301F, 0x0099, 0x1283, 0x3003, 0x00FA, 0x3031, 0x0090, 0x140C, 0x26F1,
0x3AEA, 0x1D03, 0x2EB4, 0x01FA, 0x2EBB, 0x26F1, 0x00F9, 0x3AE3, 0x1903, 0x2EBD,
0x0879, 0x3AEA, 0x1903, 0x2EBB, 0x0879, 0x3AED, 0x1D03, 0x2EA2, 0x30E4, 0x26EC,
0x3003, 0x00FA, 0x26F1, 0x0190, 0x0198, 0x1683, 0x0198, 0x1283, 0x018C, 0x2E83,
0x30EB, 0x2EEA, 0x26F1, 0x00F6, 0x26F1, 0x00F5, 0x26F1, 0x00F1, 0x00FB, 0x26F1,
0x00F3, 0x01F2, 0x3021, 0x1283, 0x1303, 0x0276, 0x1903, 0x2ED6, 0x0875, 0x3903,
0x00FC, 0x00FD, 0x1003, 0x0DFC, 0x3020, 0x077C, 0x2ED7, 0x3020, 0x0084, 0x26F1,
0x0080, 0x07F2, 0x0A84, 0x0BFB, 0x2ED8, 0x0872, 0x0673, 0x30E8, 0x1D03, 0x2EEA,
0x30E7, 0x26EC, 0x2703, 0x3800, 0x30E4, 0x1903, 0x30E5, 0x26EC, 0x2EA2, 0x0064,
0x1E0C, 0x2EEC, 0x0099, 0x0008, 0x0064, 0x087A, 0x1903, 0x2EFF, 0x1C0C, 0x2EFF,
0x1010, 0x0BFA, 0x2EFB, 0x3400, 0x100C, 0x300B, 0x008F, 0x1410, 0x1E8C, 0x2EF1,
0x081A, 0x0008, 0x3021, 0x0276, 0x1903, 0x2F55, 0x1683, 0x1703, 0x178C, 0x1283,
0x1303, 0x0875, 0x39FC, 0x1703, 0x008D, 0x1303, 0x0876, 0x1703, 0x008F, 0x3020,
0x0084, 0x1303, 0x087D, 0x1903, 0x2F2D, 0x1683, 0x1703, 0x140C, 0x0000, 0x0000,
0x1283, 0x080E, 0x0080, 0x0A84, 0x080C, 0x0080, 0x0A84, 0x0A8D, 0x1303, 0x03FD, 
0x03F5, 0x0AF1, 0x0AF1, 0x2F16, 0x0871, 0x00FC, 0x3E20, 0x0084, 0x1003, 0x0CFC,
0x0876, 0x1703, 0x008F, 0x1303, 0x0875, 0x1703, 0x008D, 0x1303, 0x087C, 0x1703,
0x078D, 0x1903, 0x0A8F, 0x1703, 0x080D, 0x3903, 0x1903, 0x2F55, 0x1683, 0x140C,
0x0000, 0x0000, 0x1283, 0x080E, 0x0080, 0x0A84, 0x080C, 0x0080, 0x0A84, 0x0A8D,
0x1303, 0x0AF1, 0x0AF1, 0x2F40, 0x0875, 0x00F7, 0x0876, 0x00F8, 0x01FB, 0x3002,
0x00F4, 0x0871, 0x027B, 0x1803, 0x3401, 0x087B, 0x3E20, 0x0084, 0x3021, 0x0278,
0x1703, 0x1683, 0x1903, 0x2F73, 0x178C, 0x0183, 0x301E, 0x0278, 0x3080, 0x1903,
0x0277, 0x1803, 0x2FBB, 0x2F75, 0x138C, 0x0183, 0x0877, 0x1703, 0x008D, 0x1303,
0x0878, 0x1D03, 0x2F8A, 0x3004, 0x0277, 0x1803, 0x2F8A, 0x1703, 0x1683, 0x1F8C,
0x2F87, 0x1283, 0x3084, 0x078D, 0x0183, 0x301E, 0x2F8B, 0x0878, 0x1703, 0x008F,
0x0800, 0x008E, 0x0A84, 0x0800, 0x008C, 0x1683, 0x150C, 0x3055, 0x008D, 0x30AA,
0x008D, 0x148C, 0x0000, 0x0000, 0x0183, 0x1683, 0x1703, 0x1B8C, 0x2FC3, 0x1283,
0x1303, 0x0064, 0x1E0D, 0x2FA2, 0x120D, 0x1683, 0x1703, 0x110C, 0x140C, 0x0000,
0x0000, 0x1283, 0x0384, 0x0800, 0x060E, 0x1D03, 0x2FB7, 0x0A84, 0x0800, 0x060C,
0x1903, 0x2FBB, 0x0183, 0x0BF4, 0x2F5C, 0x3400, 0x1283, 0x1303, 0x3002, 0x07FB,
0x0AF7, 0x1903, 0x0AF8, 0x2F5A, 0x1283, 0x1303, 0x120D, 0x1683, 0x1703, 0x110C,
0x1283, 0x1703, 0x080D, 0x3903, 0x3C03, 0x1D03, 0x2FBB, 0x3003, 0x028D, 0x1283,
0x1303, 0x3004, 0x00FC, 0x3007, 0x0284, 0x0000, 0x1683, 0x1703, 0x140C, 0x0000, 
0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0800, 0x1283, 0x1703, 0x060E, 0x1D03,
0x2FED, 0x0A84, 0x0800, 0x060C, 0x1903, 0x2FF4, 0x1283, 0x1303, 0x30FC, 0x05F7,
0x3006, 0x02FB, 0x2FB7, 0x1283, 0x1703, 0x0A8D, 0x0A84, 0x1283, 0x1303, 0x0BFC,
0x2FD8, 0x2FBB],]


#-- Palabra de configuracion a utilizar por defecto
DEFAULT_CONFIG = 0x3F3A

#-- Diccionario para asignar al firmware una cadena identificativa
Firmware_DICT = {
  'LEDP1'  : libIris.Pic16_Firmware.ledp1,
  'LEDP2'  : libIris.Pic16_Firmware.ledp2,
  'BOOT'   : bootloader,
}


#--------------------------------------------------------------------
#-- Obtener la palara de configuracion de un fichero .hex parseado
#-- Esta funcion deberia estar en la libIris
#-- DEVUELVE:
#--  * El valor de palabra de configuracion (si existe)
#--  * -1 si no existe
#--------------------------------------------------------------------
def get_config(mem):
  for dir,(vh,vl) in mem:
    if dir==0x2007:
      return vh*256 + vl
      
  return -1

#-----------------------
#-- Mostrar la ayuda 
#-----------------------
def help():
  print """
Uso: pyburn <programa> <port> [<config>]

 -Programa: Puede ser un fichero .hex o el nombre del firmware a cargar:
    -ledp1: Programa de prueba 1. Led parpadeante
    -ledp2: Programa de prueba 2. Led parpadeante a mas velocidad
    -boot : BOOTLOADER
 -Port: Nombre del dispositivo serie a utilizar   
 -config: (opcional) Valor de la palabra de configuracion, en hexadecimal
 
 Ejemplos:
    
   1) pyburn boot /dev/ttyUSB0
       Grabar el Bootloader
        
   2) pyburn test.hex /dev/ttyUSB0 3f32
        Grabar el programa test.hex usando la palabra de config. indicada
"""

#--------------------------------------
#-- Sugerir como descargar el picp
#--------------------------------------
def tip():
  print ""
  print "Firmware de grabacion no detectado. Se descarga con el comando:"
  print ""
  print "pydownloader picp %s" % sys.argv[2]



#----------------------
#   MAIN
#----------------------
if __name__ == '__main__':

  #-----------------------------------------------------------------------
  #- Leer los argumentos: nombre fichero, puerto serie y palabra config
  #-----------------------------------------------------------------------
  
  #-- Nombre del fichero .hex
  try:
    file = sys.argv[1]
  except IndexError:
    print "-->Nombre de programa no indicado"
    help()
    sys.exit(-1)
  
  #-- Puerto serie
  try:
    serialName = sys.argv[2]
  except IndexError:
    print "-->Puerto serie no especificado"
    help()
    sys.exit(-1)
    
  #-- Palabra de configuracion (opcional)
  config_user=-1;
  if len(sys.argv)>=4:
    
    #-- Comprobar si la palabra es correcta
    
    #-- Comprobacion 1: solo se permite 4 caracteres hex como maximo
    if len(sys.argv[3])>4:
      print "-->Palabra de configuracion incorrecta"
      help()
      sys.exit(-1)
    
    #-- Comprobacion 2: debe ser un numero en hexa
    try:
      #-- Convertir a un numero hexadecimal
      config_user = int (sys.argv[3], 16);
      
    except ValueError:
      print "-->Palabra de configuracion incorrecta"
      help()
      sys.exit(-1)

  #---------------------------------------------------------------------
  #- Obtener el programa a descargar. Bien leyendolo del fichero .hex
  #- o bien detectando que es un firmware
  #- El programa listo para descargar se devuelve en program
  #---------------------------------------------------------------------
  try:
    #-- Obtener el firmware
    program = Firmware_DICT[file.upper()]
    print "Firmware: %s" % file
    config_file=-1
  
  #-- No es un firmare conocido. Comprobar si es un fichero  
  except KeyError:

    #-- Realizar el parseo del fichero 
    try:
      hr = libIris.IntelHex.HexReader (file)
    except libIris.IntelHex.ReaderError,msg:
      print msg
      sys.exit(-1)
  
    #-- Obtener el programa en el formato correcto
    program = hr.dataBlocks16()
    
    #-- Leer la palabra de configuracion del fichero .hex (si la tiene)
    config_file = get_config(hr.memory())
  
    print 'Fichero: "%s"' % file


  
  #-------------------------------------------------
  #- Determinar la palabra de configuracion a usar
  #- Tiene prioridad la especificada por el usuario
  #-------------------------------------------------
  
  #-- Si el usuario a especificado una, se usa esa
  if config_user!=-1:
    config=config_user
    
  #-- Si en el fichero hay una, se usa esa  
  elif config_file!=-1: 
    config=config_file
    
  #-- Sino se usa la especificada por defecto  
  else:
    config = DEFAULT_CONFIG
 
  #-- Debug  
  print "Palabra config: %04X" % config
  
  #----------------------------------------
  #-- Abrir puerto serie 
  #----------------------------------------
  try:
    picp = libStargate.Picp.Open (serialName)
  except:
    print "Error al abrir puerto serie"
    sys.exit (-1)
    
  #---------------------------------------------
  #-- Comprobar la conexioon con la grabadora   
  #---------------------------------------------
  
  #--- Comprobar si hay conexion
  ok_conexion=picp.check_connection();
  if (not ok_conexion):
    tip()
    sys.exit(-1);
  
  #-- Comprobar si el servidor al que se accede es el correcto (PICP)
  ok_server=picp.check_server_type();
  if (not ok_server):
    tip()
    sys.exit(-1);
    
  #--------------------------------------------  
  #-- Detectar el PIC destino  
  #--------------------------------------------
  try:
    id,conf = picp.readConfig()
  except libStargate.Picp.Error,msg: 
    print "%s" % msg

  if id==0x3FFF:
    print "PIC DESTINO no detectado."
    sys.exit(-1);
  
  print "PIC DETECTADO. Id: %04X" % (id)
  print ""
  
  
  #-------------------------------------
  #-- TODO OK. Realizar la grabacion
  #-------------------------------------
  grabadas = 0;

  try:
    picp.writeProgram (program)
  except libStargate.Picp.Error,msg:
    print "\n %s" % msg
    sys.exit(-1)
    
  print "Grabando palabra de configuracion: %04X" % config
  try:
    picp.writeConfig(config)
  except:
    print 'Error de escritura de la configuracion'

  print "OK"
