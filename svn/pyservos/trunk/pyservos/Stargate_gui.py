import wx
import os

import Iris_gui
import libStargate.Generic
import libStargate.Servos8
import libStargate.Picp

#-- Timeout para la realizacion del PING a la Skypic. En mili-segundos
PING_TIMEOUT = 500

LOAD_TIMEOUT = 100

#-------------------------------------------
#-- Estados para el control de la interfaz
#-------------------------------------------
#-- Inicial. El puerto serie esta cerrado
GUI_INICIAL     = 0

#-- Puerto serie abierto, pero no se sabe si hay conexion con el 
#-- servidor
GUI_OK_SERIAL   = 1

#-- Conexion con servidor establecida
GUI_OK_STARGATE = 2

#-- Descargando servidor en Skypic
GUI_PROGRESS     = 3


#--------------------------------------------------------------------------
#-- Determinar el directorio desde donde se esta ejecutando la aplicacion
#--------------------------------------------------------------------------
def determine_path():
    """Borrowed from wxglade.py"""
    try:
        root = __file__
        if os.path.islink (root):
            root = os.path.realpath (root)
        return os.path.dirname (os.path.abspath (root))
    except:
        print "I'm sorry, but something is wrong."
        print "There is no __file__ variable. Please contact the author."
        sys.exit ()

class Stargate_wx:

  #-------------------------------------------------------------------------
  #-- CONSTRUCTOR
  #-- 
  #-- tipo : Tipo de Stargate
  #-- FUNCIONES
  #--   -interfaz_estado: Establecer estado interfaz
  #--   -
  #--
  #-- WIDGETS:
  #--   -frame
  #--   -abrir_cerrar: Boton de abrir cerrar puerto serie (wx.button)
  #--   -entry_serial: Dispositivo serie (wx.ComboBox)
  #--   -statusbar:  Barra de estado
  #-------------------------------------------------------------------------
  def __init__(self,tipo,interfaz_estado,update,
               frame,progressbar,abrir_cerrar,button_cancel,button_stargate,
               entry_serial,
               statusbar,icono_conexion,label_conexion):
    print "Stargate_wx: Creado!!"

    #-- Propiedades
    self.estado=None
    
    #-- Stargate para la comunicacion con el skybot
    self.sg=None;
    
    #--------------------------------------------------------------------------
    #-- BUG: La libStargate hay que modificarla. Se tiene que permitir
    #-- crear un stargate sin abrise. Asi el stargate contiene la informacion
    #-- sobre el tipo, en vez de tener que usar el argumento adicional tipo
    #--------------------------------------------------------------------------
    #-- Tipo de stargate
    self.tipo=tipo;
    
    #-- Funcion para actualizar el interfaz al cambiar de estado
    self.interfaz_estado=interfaz_estado
    
    self.update=update;
    
    self.progressbar=progressbar
    
    #--- Boton para abrir/cerrar puerto serie
    self.abrir_cerrar=abrir_cerrar
    self.button_cancel=button_cancel
    self.button_stargate=button_stargate
    
    #-- Dispositivo serie
    self.entry_serial=entry_serial;
    
    #-- Barra de estado
    self.statusbar=statusbar
    
    #-- Icono de conexion
    self.icono_conexion=icono_conexion
    self.label_conexion=label_conexion
    
    #--  Crear el temporizador para ping
    self.timer = wx.Timer(frame, 999999)
    frame.Bind(wx.EVT_TIMER, self.skypic_check)
    
    #-- Establecer la retrollamada para el boton de abrir/cerrar
    self.abrir_cerrar.Bind(wx.EVT_BUTTON, self.abrir_cerrar_clicked)
    
    self.ok_stargate=None
    self.ping_stargate=None
    
    #-------------------------------------------
    #- Encontrar la ruta a los iconos .xpm
    #-------------------------------------------
    PIXMAP_name=os.sep+"pixmaps";
    EXEC_dir = determine_path()
    IMAGE_ON_DIR = EXEC_dir  + PIXMAP_name + os.sep + "on.xpm"
    IMAGE_OFF_DIR= EXEC_dir  + PIXMAP_name + os.sep + "off.xpm"
    
    #-- Cargar las imagenes del estado de la conexion
    self.imagen_on = wx.Bitmap(IMAGE_ON_DIR, wx.BITMAP_TYPE_XPM)
    self.imagen_off = wx.Bitmap(IMAGE_OFF_DIR, wx.BITMAP_TYPE_XPM)
    
    #-- Crear el iris para la descarga
    self.iris_gui = Iris_gui.Iris_wx(self.update,
                                     self.progressbar,
                                     self.statusbar,
                                     self.button_cancel)
    
    
    #-- Estado inicial del interfaz
    self.set_estado(GUI_INICIAL)
    
    
  #---------------------------------------------------------
  #-- Comprobacion periodica de la conexion con la Skypic  
  #-- La invoca el temporizador
  #---------------------------------------------------------
  def skypic_check(self,event):
    
    if self.sg:
      #-------------------------------------------------------
      #-- Estado OK_SERIAL: se comprueba mediante pings e IDS
      #-------------------------------------------------------
      if self.estado==GUI_OK_SERIAL:
      
        #-- Comprobar si hay conexion con el servidor y si
        #-- es del tipo correcto
        ok_server = self.sg.check_server_type()
        
        #-- Actualizar el interfaz en funcion de que se haya detectado o no
        if ok_server:
        
          self.set_estado(GUI_OK_STARGATE)
          
          #-- Invocar funcion retrollamada
          if self.ok_stargate:
            self.ok_stargate(self.sg)
          
        else:
          self.set_estado(GUI_OK_SERIAL)
          
      #------------------------------------------------
      #-- Estado OK_STARGATE: 
      #------------------------------------------------      
      elif self.estado==GUI_OK_STARGATE:
      
        if self.ping_stargate:
        
          #-- Si salta una excepcion, pasar a OK_SERIAL
          try:
            self.ping_stargate(self.sg)
          except:
            self.set_estado(GUI_OK_SERIAL)
               
  
  #--------------------------------------------------------------
  #- Metodo principal para descargar un programa en la skypic
  #--------------------------------------------------------------
  def download(self,prog):
     
    #-- Primero obtener el nombre del dispositivo serie
    serialName=self.entry_serial.GetValue()
    

    #-- NOTA para Windows: Hay que cerrar el puerto serie, ya que sino
    #-- al llamar al IRIS dara un error. En windows si un puerto serie ya
    #-- esta abierto, no se puede abrir ningun otro (ni siquiera el mismo)
    if self.sg:
      self.sg.close()
      
    
    #-- Pasar al interfaz de "PROGRESO"
    self.set_estado(GUI_PROGRESS)
    self.update();
    
    #--- Realizar la descarga
    self.iris_gui.download(serialName,prog)  
    
    #-- SERVIDOR PICP cargado
    #-- Nota para windows: El puerto se debe volver a abrir
    #-- ya que se cerro anteriormente
    #-- Re-abrir el puerto serie
    self.open_port()
  
  
  #--------------------------------------------
  #- Boton de Abrir/Cerrar el puerto serie
  #--------------------------------------------  
  def abrir_cerrar_clicked(self, event): 
    
    #-- Su funcionamiento depende del estado en el que esta el interfaz
    
    if self.estado==GUI_INICIAL:
      #-- En estado inicial la accion del boton es ABRIR  
      self.open_port()
      
    else:
      #-- En el resto de estados la accion es CERRAR
      
      #-- Cerrarlo! 
      if self.sg:
        self.sg.close()
        
      self.set_estado(GUI_INICIAL);

      #-- Actualizar barra de estado
      self.statusbar.SetStatusText("Puerto serie CERRADO",0); 
    

  #------------------------------------------------------------
  #-- Abrir el puerto serie leyendo el dispositivo del entry
  #-- DEVUELVE:
  #--   -True: Ok
  #--   -False: Error al abrir el puerto serie
  #------------------------------------------------------------
  def open_port(self):
    #-- Primero obtener el nombre del dispositivo serie
    serialName=self.entry_serial.GetValue()
    
    #-- Si habia un "Stargate" abierto, cerrarlo primero
    if self.sg:
      self.sg.close()
    
    #-- Abrir el puerto y crear el stargate
    try:
      if self.tipo=="GENERIC":
        self.sg = libStargate.Generic.Open(serialName, logCallback=None)
      elif self.tipo=="SERVOS8":
        self.sg = libStargate.Servos8.Open(serialName, logCallback=None)
      elif self.tipo=="PICP":
        self.sg = libStargate.Picp.Open(serialName, logCallback=None)
      else:
        print "ERROR!!!!! Stargate incorrecto!!"
        
      self.statusbar.SetStatusText("OK. Puerto serie Abierto",0);
      
      #-- Cambiar el estado de la GUI
      self.set_estado(GUI_OK_SERIAL);
      return True
      
    except libStargate.Main.Error, msg:
      self.sg = None
      
      #-- Si hay error indicarlo en la barra de estado y abortar
      self.statusbar.SetStatusText("%s" % msg, 0)
      
      #-- Cambiar estado del interfaz
      self.set_estado(GUI_INICIAL);
      return False    


  #-------------------------------------------
  #-- Establecer nuevo estado del interfaz
  #-------------------------------------------
  def set_estado(self,estado,force=False):
  
    #-- Por razones de eficiencia, el interfaz solo se actualiza si
    #-- el nuevo estado es diferente del actual.
    #-- Si el Flag force esta activado se actualiza el interfaz sin
    #-- tener en cuenta esto
    if self.estado==estado and force==False:
      return;
  
    self.estado=estado
  
    #-----------------------------
    #-- ESTADO INICIAL
    #-----------------------------
    if estado==GUI_INICIAL:
    
      #-- Debug
      print "GUI Estado: INICIAL"

      #-- Actualizar interfaz
      #--- Activar combo del puerto serie
      self.entry_serial.Enable();
      
      #-- El boton de Abrir es de Abrir
      self.abrir_cerrar.SetLabel("  Abrir  ")
      self.abrir_cerrar.Enable()
      
      #-- El temporizador en este estado debe estar parado
      if self.timer.IsRunning():
        print "STOP!"
        self.timer.Stop()
      
      #-- no Hay conexion con Monitor
      self.label_conexion.SetLabel("SIN CONEXION")
      self.icono_conexion.SetBitmap(self.imagen_off)
      self.label_conexion.SetForegroundColour(wx.Colour(255, 0, 0))
      
      #-- STARGATE
      self.button_stargate.Disable()
      
      #-- OTROS
      self.button_cancel.Disable()
      
      self.statusbar.SetStatusText("Seleccionar puerto serie y pulsar en ABRIR",0);
      
      #-- Retrollamada  
      self.interfaz_estado(GUI_INICIAL)  
      
    #----------------------------
    #-- ESTADO OK_SERIAL
    #----------------------------    
    elif estado==GUI_OK_SERIAL:
    
      #-- Debug
      print "GUI Estado: GUI_OK_SERIAL"
      
      #-- Desactivar combo del puerto serie
      self.entry_serial.Disable();
      
      #-- El boton de Abrir es ahora de Cerrar
      self.abrir_cerrar.SetLabel("Cerrar")
      self.abrir_cerrar.Enable()
     
      #-- El temporizador se Activa, para comprobar la conexion con 
      #-- la Skypic
      self.timer.Start(PING_TIMEOUT,wx.TIMER_CONTINUOUS)
      
      #-- no Hay conexion con Monitor
      self.label_conexion.SetLabel("SIN CONEXION")
      self.icono_conexion.SetBitmap(self.imagen_off)
      self.label_conexion.SetForegroundColour(wx.Colour(255, 0, 0))
      
      #-- Se permite descargar el stargate
      self.button_stargate.Enable()
      
      #-- OTROS
      self.button_cancel.Disable()
      
      #-- Retrollamada  
      self.interfaz_estado(GUI_OK_SERIAL)  
     
    #------------------------------------
    #-- ESTADO OK_STARGATE
    #------------------------------------    
    elif estado==GUI_OK_STARGATE:
      print "GUI Estado: GUI_OK_STARGATE"
      
      #-- Desactivar combo del puerto serie
      self.entry_serial.Disable();
      
      #-- El boton de Abrir es ahora de Cerrar
      self.abrir_cerrar.SetLabel("Cerrar")
      self.abrir_cerrar.Enable()
      
      #-- STARGATE
      self.button_stargate.Disable()
      
      #-- OTROS
      self.button_cancel.Disable()
      
      #-- El temporizador se Activa, para comprobar la conexion con 
      #-- la Skypic
      self.timer.Start(LOAD_TIMEOUT,wx.TIMER_CONTINUOUS)

      #-- Hay conexion con el monitor: Indicarlo
      self.label_conexion.SetLabel("ESTABLECIDA")
      self.icono_conexion.SetBitmap(self.imagen_on)
      self.label_conexion.SetForegroundColour(wx.Colour(35, 142, 35))

      #-- Retrollamada  
      self.interfaz_estado(GUI_OK_STARGATE)
    
    #----------------------------
    #-- ESTADO: PROGRESS
    #----------------------------        
    elif estado==GUI_PROGRESS:
      #-- El temporizador en este estado debe estar parado
      if self.timer.IsRunning():
        self.timer.Stop()
        
      #-- Boton de cancelacion activa
      self.button_cancel.Enable() 

      #-- Boton de descarga deshabilitado
      self.button_stargate.Disable()
      
      #--- Desactivar combo del puerto serie
      self.entry_serial.Disable()
      
      #-- Desactivar boton de abrir/cerrar
      self.abrir_cerrar.Disable()
      
      #-- Retrollamada  
      self.interfaz_estado(GUI_PROGRESS)
