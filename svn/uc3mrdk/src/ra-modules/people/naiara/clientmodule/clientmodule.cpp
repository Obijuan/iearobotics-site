// Modulo que obtiene del repositorio los valores de los servos ('v' y 'w' calculados
// del modulo de control) y los envia a la placa y recibe de esta los valores del acelerometro

#define MODULE_NAME "ClientModule"

#include "clientmodule.h"
#include "clientmodule_names.h"
#include <SerialStream.h>

#include <rdkcore/robot/robotmodule.h>
#include <rdkcore/logging/logging.h>
#include <rdkcore/ns.h>
#define LOGGING_MODULE MODULE_NAME

using namespace LibSerial;
using namespace std;

namespace RDK2 { namespace RAgent {

bool ClientModule::initConfigurationProperties()
{
	SESSION_TRY_START(session)

		Common::createDefaultProperties(session, true);
		
		session->createInt(PROPERTY_SERVO_SPEED, "Speed of Servo", 0);
		session->setVolatile(PROPERTY_SERVO_SPEED);
		session->createInt(PROPERTY_SERVO_ANGLE, "Pose of Servo", 0);
		session->setVolatile(PROPERTY_SERVO_ANGLE);
		
		session->createDouble(PROPERTY_ACELEROMETER_X, "Value of axis X", RDouble::M_SEC,0);
		session->setVolatile(PROPERTY_ACELEROMETER_X);
		session->createDouble(PROPERTY_ACELEROMETER_Y, "Value of axis Y", RDouble::M_SEC,0);
		session->setVolatile(PROPERTY_ACELEROMETER_Y);
		session->createDouble(PROPERTY_ACELEROMETER_Z, "Value of axis Z", RDouble::M_SEC,0);
		session->setVolatile(PROPERTY_ACELEROMETER_Z);
		
		session->createString(PROPERTY_DEVICE, "SkyMega device", "/dev/rfcomm0");  // ATENCION:/dev/ttyUSB0 /dev/rfcomm0 -> Bluetooth

	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

bool ClientModule::init()
{
	SESSION_TRY_START(session)
		
		clientCreator(session->getString(PROPERTY_DEVICE));
		session->listenToTimer(100.);
		session->listen(PROPERTY_SERVO_SPEED); //Enable Interruptions
		session->listen(PROPERTY_SERVO_ANGLE);
		session->registerPropertyUpdateEventHandler(SESSION_EVENT(trajectoryRefresh), "in/servo");
		
	SESSION_END(session)
	return true;
	SESSION_CATCH_TERMINATE(session)
	return false;
}

void ClientModule::exec()
{
	while (session->wait(), !exiting) {
		SESSION_TRY_START(session)
		
			session->processEvents(); // Listen to events
			
			// Codigo para probar conexion clienteOpenRDK - Robot (QUITAR)////////////////////////
			setServoSpeed(5);		// Parado, solo gira, trayectoria recta, trayectoria curva
			setServoAngle(5);					
			sendData();
			sleep(5);
			setServoSpeed(0);		
			setServoAngle(90);					
			sendData();
			sleep(5);
			setServoSpeed(30);		
			setServoAngle(0);					
			sendData();
			sleep(5);
			setServoSpeed(30);		
			setServoAngle(45);					
			sendData();
			sleep(5);
			//////////////////////////////////////////////////////////////////////////////////////
			// ANTES DE RECIBIR, QUITAR EN EL CODIGO DE ARDUINO TODOS LOS SERIAL.PRINT
			//receiveData(); //lee por puerto serie las coordenadas del acelerometro y las guarda en el repositorio
			session->setDouble(PROPERTY_ACELEROMETER_X, axis[0]); 
			session->setDouble(PROPERTY_ACELEROMETER_Y, axis[1]); //las coord tienen q ser de tipo Double
			session->setDouble(PROPERTY_ACELEROMETER_Z, axis[2]);
			
		SESSION_END_CATCH_TERMINATE(session)
	}
}

void ClientModule::clientCreator(string device)
{
	for(int i=0;i<3;i++){
		servo[i]=0; 
	}
	for(int i=0;i<3;i++){
		axis[i]=0;
	}            		RDK_ERROR_PRINTF("Cliente creado");
	openPort(device);	
}

void ClientModule::openPort(string device)
{
	if (port != NULL ){
		closePort();
	}
	port.Open("/dev/rfcomm0");
		if (port == NULL){
		RDK_ERROR_PRINTF("The port is closed");
	}
	port.SetBaudRate( SerialStreamBuf::BAUD_9600);
	port.SetCharSize( SerialStreamBuf::CHAR_SIZE_8);
	port.SetParity( SerialStreamBuf::PARITY_NONE);
	port.SetNumOfStopBits(1); 
	port.SetFlowControl( SerialStreamBuf::FLOW_CONTROL_NONE);
	sleep(4);
			RDK_ERROR_PRINTF("Puerto abierto");
}

void ClientModule::closePort()
{
	if (port!=NULL){
		port.Close();
	}
}

void ClientModule::setServoSpeed(int speed) 
{
	servo[1] = speed;
}

void ClientModule::setServoAngle(int ang) 
{
	servo[2] = ang;
}

int ClientModule::getServoData(int num_servo) // Servo 1(speed) y 2(pose)
{
	return servo[num_servo]; 
}

void ClientModule::sendData()
{
	if (port == NULL){
		RDK_ERROR_PRINTF("The port is closed - Send");
		return;
	}
	
/*	servo[0] = 121;	// Utilizado para sincronizar el envio de datos. /////////////////////////////////////
	for(int i=0;i<3;i++){
		//port << servo[i]; //servo[1]= v, servo[2]= p
		//port << '$';
			RDK_ERROR_PRINTF("Datos enviados: %i , %i , %i",servo[0],servo[1],servo[2]);
	}*/
		port << 121;
		sleep(1);
		port << 90;
		sleep(1);
		port << 90;
}

void ClientModule::receiveData() 
{
	if (port == NULL){
		RDK_ERROR_PRINTF("The port is closed");
		return;
	}
	
	for(int i=0;i<3;i++){		
		port >> axis[i];
	} 
			RDK_ERROR_PRINTF("Datos recibidos: %f , %f , %f",axis[0],axis[1],axis[2]);
}

bool ClientModule::trajectoryRefresh(const Event* e) // Interrupcion: los valores de 'speed' o 'angle' han cambiado ACTIVAR!!!!
{
	//setServoSpeed(session->getInt(PROPERTY_SERVO_SPEED)); // Actualiza la velocidad del servo		
	//setServoAngle(session->getInt(PROPERTY_SERVO_ANGLE));					
	//sendData(); // Envia por puerto serie al robot los valores de velocidad y posicion leidos en el repositorio
}

MODULE_FACTORY(ClientModule);

}} // namespace
