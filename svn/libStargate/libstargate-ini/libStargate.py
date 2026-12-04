#!/usr/bin/env python
# -*- coding: iso-8859-15 -*-



# Description: libStargate is a library for comunication to stargates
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

import serial, libIris

#-----------------------------------
#------ Cabeceras de la trama 
#-----------------------------------
TRAMA_PING_CAB   = 'P'
TRAMA_ID_CAB     = 'I'
TRAMA_RID_CAB    = 'I'
TRAMA_PONG_CAB   = 'O'
TRAMA_LOAD_CAB   = 'L'
TRAMA_RLOAD_CAB  = 'L'
TRAMA_STORE_CAB  = 'S'
TRAMA_RSTORE_CAB = 'S'
TRAMA_ENA_CAB    = 'E'
TRAMA_POS_CAB    = 'W'

TRAMA_RESET_CAB  = 'T'
TRAMA_RRESET_CAB = 'T'
TRAMA_CONF_CAB   = 'C'
TRAMA_RCONF_CAB  = 'C'
TRAMA_DATA_CAB   = 'D'
TRAMA_RDATA_CAB  = 'D'
TRAMA_RD_CAB     = 'R'
TRAMA_RRD_CAB    = 'R'
TRAMA_INC_CAB     = 'A'
TRAMA_RINC_CAB    = 'A'
TRAMA_BEG_CAB     = 'B'
TRAMA_RBEG_CAB    = 'B'
TRAMA_JUMP_CAB    = 'J'
TRAMA_RJUMP_CAB   = 'J'

#-----------------------------------------
#---- Identificacion de los servidores
#-----------------------------------------
SERVIDOR = {0x00: "XXXX",
            0x10: "NULL", 
            0x20: "GENERIC",
            0x30: "SERVOS8",
            0x40: "PICP",
           }


#------------------------------------------------
#--- Identificacion de los microcontroladores
#------------------------------------------------
MICRO = {0x00: "XXXX",
         0x10: "68HC11E2",
         0x20: "68HC08",
         0x30: "PIC16F876",
        }

#--------------------------------------
#-- Identificacion de las placas
#--------------------------------------
PLACA = {0x00 : "USER",
         0x101: "CT6811",
         0x201: "GPBOT",
         0x300: "USER",
         0X301: "SKYPIC",
        } 

#----------------------------------------------------------------------
#-- Valores de los extremos de los servos para diferentes servidores  
#----------------------------------------------------------------------
EXTREMOS = {'USER':   (0, 0xE6),  # Valores por defecto si no se indica nada
            'SKYPIC': (0, 0x99),  # Skypic a 20Mhz
            # 'SKYPIC': (0, 0x8C),  # Skypic a 20Mhz
            'CT6811': (0, 0xE6),  # CT6811
           }

VERSION = 1.0

#------------------------------------------------------------------------
#-- Constantes usadas con el metodo writeProgram del PICP para indicar
#-- lo que va ocurriendo con la grabacion 
#------------------------------------------------------------------------
WRITING_START=1      #-- Comienzo de la escritura
WRITING_INC=2        #-- Escritura de una palabra
WRITING_END=3        #-- Fin de la escritura
VERIFYING_START=4    #-- Comienzo de la verificacion
VERIFYING_INC=5      #-- Verificacion de una palabra
VERIFYING_END=6      #-- Fin de la verificacion


#--------------------------------------------------
# CLASS STARGATEERROR (general exception raising)
#--------------------------------------------------
class StargateError (Exception):
  pass

#--------------------------------------------------
# CLASS COMERROR (comunication exception raising)
#--------------------------------------------------
class ComError (Exception):
  pass

#--------------------------------------------------
# CLASS STARGATE
#--------------------------------------------------
class Stargate: 

  def __init__ (self, firmware, port = 0, logCallback = None, stateCallback = None):
   
    #-- Port to open
    self.__port = port
    self.serial = None
    self.log = logCallback
    self.state = stateCallback
    
    try:
      self.serial = serial.Serial (self.__port, 9600)
    
    except serial.SerialException:
      #-- Error: Unable to open serial port
      raise StargateError, 'Unable to open serial port %s' % str (self.__port)

    #-- Timeout: 0.5 seg
    self.serial.timeout = 0.5;
      
    #-- Empty buffers
    self.serial.flushInput ()
    self.serial.flushOutput ()

    #-- Update firmware if needed
    if firmware:
      if self.__checkServerType (firmware, True):
        if self.log:
          self.log ('Correct firmware.')
      else:
        raise StargateError, 'Invalid firmware.'
  
  #------------------
  #- PING service
  #------------------
  def ping (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Send PING
    self.serial.write (TRAMA_PING_CAB);
    
    #-- Wait reply
    pong = self.serial.read (1);

    #-- Timeout o incorrect reply
    if not len (pong) or pong != TRAMA_PONG_CAB: 
    
      #-- Empty buffers
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to ping'
    
  #-----------------------------------------------------
  #- IDENT service.
  #- return identify tuple:
  #-     is : service identifier
  #-     im : microprocessor identifier
  #-     id : card identifier
  #-     iv : version identifier
  #-  Todos son valores enteros
  #-----------------------------------------------------
  def ident (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'

    #-- Send IDENTIFICATION
    self.serial.write (TRAMA_ID_CAB);
    
    #-- Wait reply
    id = self.serial.read (4);
    
    #-- Timeout o incorrect reply
    if not len (id) or id [0] != TRAMA_RID_CAB: 
    
      #-- Empty buffers
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to identify'

    iserv, im, id = ord (id [1]), ord (id [2]), ord (id [3])
    
    #-- Reply ok
    return (SERVIDOR [iserv], MICRO [im], PLACA [im << 4 | id >> 4], str (id & 0x0F))
                               
  #---------------------------------------------------------------------------
  #-- Check server connection. 
  #-- Three pings are made. If no reply at third, return False, in other case
  #-- print server type and return True
  #
  #  INPUT: 
  #    -Optional parameter verbose:
  #       True : print all the information
  #       False: don'f print the information
  #
  #  Return:
  #     False : No hay conexion con el servidor
  #     True  : Conexion establecida
  #
  #----------------------------------------------------------------------------
# TODO: Traducido hasta aqui (ya me he cansado :P)
  def checkConnection (self, verbose = True):
    
    #-- En modo verbose se muestra el numero del puerto y el nombre del
    #-- dispositivo
    if verbose and self.log:
      self.log ('')
      
      #-- If not open, exception
      if not self.serial:
        raise StargateError, 'Serial port not open'
      else:
        if self.log:
          self.log ("Port (%s) : %s." % (str (self.__port), self.serial.portstr))
    
    #-- Realizar tres iteraciones
    for i in xrange (3):
    
      #-- En modo verboso se imprime informacion de lo que se va haciendo
      if verbose and self.log:
        self.log ("Conection...")
        
      #-- Hacer ping
      try:
        self.ping ()
      except ComError:
        if verbose and self.log:
          self.log ('TIMEOUT.')
      else:
        if verbose and self.log:
          self.log ('OK.')
        break
    # else executes if not make break call in the loop
    else:
      #-- No hay conexion
      if verbose and self.log:
        self.log ("Conexion NO establecida.")

      return False
    
    #-- Todo ok
    if verbose and self.log:
      self.log ("Servidor: SG-%s-%s-%s-%s." % self.ident ())
      self.log ("Conexion establecida.")
        
    return True

  #-------------------------------------------------------------------
  #- Comprobar el tipo de servidor para saber si es el 
  #- esperado o no y descargar el adecuado si se solicita
  #- ENTRADAS:
  #-    -tipo: Cadena identificaiva del servidor. Definidas en el 
  #            diccionario SERVIDOR
  #     -verbose (opcional): Indica si se imprimen mensajes o no
  #------------------------------------------------------------------
  def __checkServerType (self, type, replace = False, verbose = True):
  
    #-- Solo se imprimen mensajes en modo verbose
    if verbose and self.log:
      self.log ('Needed firmware: sg-%s.' % type)
      
    #-- Solicitar servicio de identificacion
    try:
      (server, microprocessor, card, version) = self.ident ();
    except ComError: #-- No se identifica el bootloader
      (server, microprocessor, card, version) = ['unknown'] * 4
    
    if verbose and self.log:
      self.log ('Installed firmware: sg-%s.' % server)
    
    if (type.upper () == server):
      return True
 
    else:
      if replace:
        try:
          iris = libIris.Iris (self.__port, serial = self.serial, logCallback = self.log, stateCallback = self.state)
        except NameError:
          return False
        try:
          iris.download ('sg-%s' % type.lower ())
        except libIris.IrisError:
          if self.log:
            self.log ('Error: Unable to download correct firmware.')
          return False
        else:
          if self.log:
            self.log ('Firmware updated!')
          return True
      else:
        return False
  
#---------------------------------------------------------------------
#  CLASE STARGATE GENERICO
#---------------------------------------------------------------------
class Generic (Stargate):

  #-- Inicializar la clase
  def __init__ (self, port = 0, logCallback = None, stateCallback = None):
    Stargate.__init__ (self, 'GENERIC', port, logCallback, stateCallback)
    
  #-----------------------------------
  #-- Servicio LOAD
  #-- Devuelve el valor leido
  #-----------------------------------
  def load (self, dir):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama
    self.serial.write (TRAMA_LOAD_CAB)
    self.serial.write (chr (dir & 0xFF))
    self.serial.write (chr ((dir >> 8) & 0xFF))
    
    #-- Esperar respuesta
    load = self.serial.read (2);
    
    #-- Timeout o dato incorrecto
    if not len (load) or load[0] != TRAMA_RLOAD_CAB: 
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to load'
    
    #-- load ok
    return ord (load [1])
    
  #-------------------
  #-- Servicio STORE
  #-------------------
  def store (self, dir, valor):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_STORE_CAB)
    self.serial.write (chr (dir & 0xFF))
    self.serial.write (chr ((dir >> 8) & 0xFF))
    self.serial.write (chr (valor & 0xFF))
    
    #-- Esperar respuesta
    store = self.serial.read (1);
    
    #-- Timeout o dato incorrecto
    if not len (store) or store != TRAMA_RSTORE_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to store'
 
#---------------------------------------------------------------------
#  CLASE STARGATE SERVOS8
#---------------------------------------------------------------------
class Servos8 (Stargate):

  #-- Inicializar la clase
  def __init__(self, port = 0, logCallback = None, stateCallback = None):
    Stargate.__init__(self, 'SERVOS8', port, logCallback, stateCallback)

    #-- Inicializar los limites superiores e inferiores por defecto
    server, microprocessor, card, version = self.ident ()
    self.__li, self.__ls = EXTREMOS [card]
    self.__zero = 0.5 * (self.__ls + self.__li)
    self.__range = 1.0 * (self.__ls - self.__li)

  #-------------------
  #-- Servicio ENABLE
  #-------------------
  def enable (self, mask):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_ENA_CAB)
    self.serial.write (chr (mask & 0xFF))
    
  #------------------------------------------------------------------
  #-- Servicio POS
  #-- Se especifica el angulo del servo en grados, entre -90 y 90
  #------------------------------------------------------------------
  def position (self, servo, pos):
    
    #-- Convertir de grados al rango del servo
    #-- Esta conversion depende de los valores limites (superior e inferior)
    #-- implementados en el servidor
    pos = self.__zero + self.__range * pos / 180
    
    #-- Invocar el servicio de posicionamiento de bajo nivel
    self.__posRaw (servo, pos)
  
  #--------------------------------------------------------------------
  #-- Servicio POS de bajo nivel. Se especifica la posicion como un 
  #-- byte entre 0 y 255. Dependiendo del servidor, el servo se 
  #-- situara en un angulo u otro
  #--------------------------------------------------------------------
  def __posRaw (self, servo, pos):

    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'

    #-- Enviar trama 
    self.serial.write (TRAMA_POS_CAB)
    self.serial.write (chr (servo & 0xFF))
    self.serial.write (chr (int (pos) & 0xFF))

#---------------------------------------------------------------------
#  CLASS STARGATE PICP
#---------------------------------------------------------------------
class PicP (Stargate):

  #-- Inicializar la clase
  def __init__(self, port = 0, logCallback = None, stateCallback = None):
    Stargate.__init__(self, 'PICP', port, logCallback, stateCallback)
    self.__pc = 0 # Program counter

  #-------------------
  #-- Service RESET
  #-------------------
  def reset (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_RESET_CAB)
    
    #-- Esperar respuesta
    reset = self.serial.read (1);
    
    #-- Timeout o dato incorrecto
    if not len (reset) or reset != TRAMA_RRESET_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to reset'

    self.__pc = 0x0

  #----------------------
  #-- Service LOAD CONFIG
  #----------------------
  def loadConfig (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_CONF_CAB)
    
    #-- Esperar respuesta
    reset = self.serial.read (1);
    
    #-- Timeout o dato incorrecto
    if not len (reset) or reset != TRAMA_RCONF_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to load configuration'

    self.__pc = 0x2000

  #--------------------
  #-- Service LOAD DATA (PROGRAM MEMORY)
  #--------------------
  def loadDataPM (self, data):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_DATA_CAB)
    self.serial.write (chr(data & 0xFF))
    self.serial.write (chr(data >> 8 & 0xFF))
    
    #-- Esperar respuesta
    data = self.serial.read (1);
    
    #-- Timeout o dato incorrecto
    if not len (data) or data != TRAMA_RDATA_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to store'
      
  #------------------------------------------
  #-- Servicio JUMP
  #------------------------------------------  
  def jump(self,data):
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Si el salto es '0' no se hace nada
    if data==0: return
    
    #-- Enviar trama 
    self.serial.write (TRAMA_JUMP_CAB)
    self.serial.write (chr(data & 0xFF))
    self.serial.write (chr(data >> 8 & 0xFF))
    
    self.__pc += data

    #-- Esperar respuesta
    data = self.serial.read (1);

    #-- Timeout o dato incorrecto
    if not len (data) or data != TRAMA_RJUMP_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to store'

  #--------------------
  #-- Service READ DATA (PROGRAM MEMORY)
  #--------------------
  def readDataPM (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_RD_CAB)
    
    #-- Esperar respuesta
    data = self.serial.read (3);
    
    #-- Timeout o dato incorrecto
    if not len (data) or data [0] != TRAMA_RRD_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to store'
    
    return ((ord(data [2]) & 0x3F) << 8) + ord(data [1])

  #---------------------
  #-- Service INC ADDR
  #---------------------
  def incAddr (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_INC_CAB)
    
    #-- Esperar respuesta
    data = self.serial.read (1);
    
    #-- Timeout o dato incorrecto
    if not len (data) or data != TRAMA_RINC_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to store'

    self.__pc += 1

  #----------------------
  #-- Service BEGIN CYCLE
  #----------------------
  def beginCycle (self):
  
    #-- If not open, exception
    if not self.serial:
      raise StargateError, 'Serial port not open'
    
    #-- Enviar trama 
    self.serial.write (TRAMA_BEG_CAB)
    
    #-- Esperar respuesta
    data = self.serial.read (1);
    
    #-- Timeout o dato incorrecto
    if not len (data) or data != TRAMA_RBEG_CAB:
    
      #-- Vaciar los buffers de entrada y salida
      self.serial.flushInput ()
      self.serial.flushOutput ()
      raise ComError, 'Unable to store'
      
  #---------------------
  #-- Method READ CONFIG
  #---------------------
  def readConfig (self):
    self.reset()
    self.loadConfig()
    self.jump(6)
    id = self.readDataPM ()
    self.incAddr ()
    config = self.readDataPM ()
    return id, config
    
  #----------------------
  #-- Method WRITE CONFIG
  #----------------------
  def writeConfig (self, config):
    self.reset()
    self.loadConfig()
    self.jump(7)
    self.loadDataPM (config)
    self.beginCycle()  

  #--------------------
  #-- Method WRITE DATA
  #--------------------
  # Write a contiguos block of data 
  def writeData (self, data): # PIC16F87XA version
  
    #-- El bloque debe estar compuesto de sub-bloques de 8 palabras
    #-- Si no es asi se rellenan con ceros hasta completar
    rem = len (data) % 8
    if rem!=0:
      data.extend ((8 - rem) * [0])
    
    #--- Escribir los diferentes sub-bloques de 8 palabras
    i=0;
    for palabra in data:
    
      #-- Primero enviar el dato
      self.loadDataPM (palabra)
      i=i+1; 
      
      #-- Si es el ultimo byte del bloque realizar la grabacion
      if (i % 8 == 0):
        self.beginCycle()
        
      #-- Incrementar el PC  
      self.incAddr()
      
      #-- Llamar a la funcion de callback
      if self.state:
        self.state (WRITING_INC, 1, 0)
      
  #---------------------------
  #-- Method VERIFY DATA
  #---------------------------
  #-- Verificar un bloque contiguo de datos. Se comprueba que los datos
  #-- situados a partir del PC son iguales que los pasados en data
  def verifyData(self,data):
  
    #-- Repetir cada valor del bloque 
    for palabraok in data:
    
      #-- Leer dato de la posicion actual
      palabra=self.readDataPM()
      
      #-- Si lo leido es distinto de lo que hay en el bloque la verificacion
      #-- falla
      if palabra!=palabraok:
        return False
      
      #-- Incrementar contador de programa
      self.incAddr()
      
      #-- Llamar a la funcion de callback
      if self.state:
        self.state (VERIFYING_INC, 1, 0)
        
    return True
 
  #-----------------------
  #-- Method WRITE PROGRAM
  #-----------------------
  # Callback tiene 3 parámetros, el primero es la operación, el segundo el incremento y el tercero el total de puntos (pensando en una barra de progreso).
  def writeProgram (self, program):
    
    #-- Obtener la longitud del programa
    #-- Longitud, una vez en la escritura, otra en la verificación
    programLen = sum (len (block) - 1 for block in program)

    #------------------------------------------------------------------------
    #-- PARTE I: Grabacion de los bloques de codigo en el PIC
    #------------------------------------------------------------------------

    #-- Inicializar la visualización
    if self.state:
      self.state (WRITING_START, 0, programLen)

    #-- Hacer un reset. La direccion actual es la 0
    self.reset()
    
    #-- Repetir para cada bloque de codigo
    for i, block in enumerate (program):
    
      #-- Saltar a la direccion de comienzo del bloque
      self.jump (block [0] - self.__pc) 
      
      #-- Escribir el codigo en el PIC. Si son datos de configuracion no
      if block[0]<0x2000:
        self.writeData (block [1:])
    
    #-- Senalizar fin de grabacion    
    if self.state:
      self.state (WRITING_END,0,programLen)
      
    #------------------------------------------------------------------------
    #-- PARTE II: Verificacion de que se ha grabado bien
    #------------------------------------------------------------------------  
    
    #-- Inicializar la visualización
    if self.state:
      self.state (VERIFYING_START, 0, programLen)
    
    #-- Hacer un reset. La direccion actual es la 0
    self.reset ()
    a = 0x00

    status = True

    #-- Repetir para cada bloque de codigo
    for i, block in enumerate (program):
      #-- Saltar a la direccion de comienzo del bloque
      self.jump (block [0] - self.__pc)
      
      #-- Verificar el bloque
      if block[0]<0x2000:
        status&=self.verifyData (block [1:])
        a = block [0] + len (block [1:])

    #-- Fin de la verificacion  
    if self.state:
      self.state(VERIFYING_END,0,programLen)

    return status
