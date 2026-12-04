import wx
import os
import glob

#--- Modulos de LibIris
import libIris.Pic16_Bootloader

#-- Timeout para la deteccion del bootloader (en segundos)
#-- Usado para la descarga del Monitor (servidor generico)
TIMEOUT = 800




#---------------------------------------------------------
#-- Funcion para obtener  la lista de puerto serie
#-- Esto depende de la plataforma en la que se ejecute
#---------------------------------------------------------
def getSerialPorts():

  #-- Windows
  if os.name == 'nt':
    
    #-- Se usan los cinco primeros puertos serie
    return ["","COM1","COM2","COM3","COM4","COM5"]
    
  #-- Linux  
  elif os.name == 'posix':
    s1 = glob.glob('/dev/ttyS*')
    s1.sort()
    s2 = glob.glob('/dev/ttyUSB*')
    s2.sort()
    return s2+s1

  else:
    return []


#-----------------------------------
#-- Gestion de descargas        
#-----------------------------------

class Iris_wx:

  #-------------------------------------------------------------------------
  #-- CONSTRUCTOR
  #--
  #-- FUNCIONES:
  #--   -update: Funcion que actualiza el interfaz grafico
  #--
  #-- WIDGETS:
  #--   -progressbar: Barra de progreso (wx.Gauge)
  #--   -statusbar: Barra de Status
  #--   -button_cancel:  Boton de cancelar la transferencia (wx.wx.Button)
  #-------------------------------------------------------------------------
  def __init__(self,update,progressbar,statusbar,button_cancel):
    
    #--------------------
    #-- Propiedades
    #--------------------
    self.progressbar=progressbar
    self.statusbar=statusbar
    self.update = update
    self.button_cancel=button_cancel
    
    #-- flag de cancelacion
    self.cancelar=False
    
    #-- Establecer retrollamada del boton de cancelar
    button_cancel.Bind(wx.EVT_BUTTON,self.button_cancel_clicked)


  #---------------------------------------
  #-- Metodo principal de descarga
  #-- ENTRADAS:
  #--   -Nombre del dispositivo serie
  #--   -Prog: Firmware a descargar
  #--------------------------------------
  def download(self,serialName,prog):
 
    #-- Poner la barra de progreso a 0
    self.progressbar.SetValue(0)
    self.update()

    #-- Desactivar flag de cancelacion
    self.cancelar=False
    
    #--------------------------------------------------------------------
    #-- Crear un objeto IRIS para la descarga de firmware. 
    #--------------------------------------------------------------------
    try:
      self.iris = libIris.Pic16_Bootloader.Iris(serialName,logCallback=None)
    except libIris.Pic16_Bootloader.IrisError,msg:
    
      #-- Si hay error indicarlo en la barra de estado y abortar
      self.statusbar.SetStatusText("%s" % msg,0);
      return
      
    #-- Hay que esperar a que detecte el Bootloader
    self.statusbar.SetStatusText("Pulse Reset en la skypic",0);
      
    #-- DESCARGAR EL FIRMWARE
    try:
      self.iris.download(prog,stateCallback=self.state)
    except libIris.Pic16_Bootloader.IrisError,msg:
      
      #-- NOTA para Windows: Idem. Es necesario cerrar el puerto serie
      self.iris.close()
      
      self.statusbar.SetStatusText("%s" % msg,0);
      return
      
    #-- NOTA para Windows: Idem. Es necesario cerrar el puerto serie
    self.iris.close()
    
    self.statusbar.SetStatusText("Descarga completada",0); 
    
    
  #------------------------
  #-- Boton de cancelacion
  #------------------------ 
  def button_cancel_clicked(self, event): 
    #-- Poner el flag de cancelar a True y deshabilitar el boton
    self.cancelar=True
    self.button_cancel.Disable()    
      
  #------------------------------------------------------------------------
  #-- Funcion de retrollamada de libIris. Segun el estado de la descarga
  #-- Se hace una cosa u otra
  #------------------------------------------------------------------------  
  def state(self,op,inc,total):
    
    #-----------------------------
    #-- Comienzo de descarga
    #-----------------------------
    if op==libIris.Pic16_Bootloader.WRITING_START:

      #-- Barra de progreso a cero
      self.progressbar.SetValue(0)

      #-- Actualizar barra de status
      self.statusbar.SetStatusText("Descargando firmware...",0);
      self.update()      
      return True
      
    #------------------------------
    #-- Incremento en la descarga  
    #------------------------------    
    elif op==libIris.Pic16_Bootloader.WRITING_INC:  
      self.progressbar.SetValue(100*inc/total)      
      self.update()
      
      #-- Comprobar si se ha apretado boton de Cancelar
      if self.cancelar:
        return False
        
      return True

    #-------------------------------
    #-- Fin de la descarga
    #-------------------------------
    elif op==libIris.Pic16_Bootloader.WRITING_END: 
      self.progressbar.SetValue(100)
      self.statusbar.SetStatusText("Completado",0);
      self.update()
      return True
      
    #---------------------------------------------------
    #-- Comienzo de la identificacion del bootloader    
    #---------------------------------------------------    
    elif op==libIris.Pic16_Bootloader.IDENT_START:
      #-- Hay que esperar a que detecte el Bootloader
      self.statusbar.SetStatusText("Pulse Reset en la skypic", 0)
      self.update()
      return True
      
      
    #-----------------------------------------------------------------
    #-- Respuesta no recibida del bootloader tras un mini-timeout    
    #-----------------------------------------------------------------
    elif op==libIris.Pic16_Bootloader.IDENT_NACK:
    
      #-- Mientras que el tiempo total acumulado sea menor que el 
      #-- TIMEOUT indicado, continuar esperando
      self.update()
      
      #-- Si apretado boton de cancelar abortar...
      if self.cancelar:
        return False
      
      if total<=TIMEOUT:
       return True
      else :
        return False
