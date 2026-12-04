#ifndef _SENSORLIB_H_
#define _SENSORLIB_H_

#include <Arduino.h>

class sensor {
protected:
	char identifier[15]; 	//! Identificador del sensor.
	float x, y, theta;	//! Posición relativa del sensor respecto del sistema de referencia del robot		
	
public:
	void setIdentifier(char id[15]);	//! Establece un identificador al sensor
	void printId(){Serial.println(this->identifier);} // Función de debug 	

	void setPosition(float posX, float posY, float angleTheta){this->x = posX; this->y = posY; this->theta = angleTheta;}	//! Establece la posición relativa del sensor

	virtual void read() = 0;	//! Almacena la medida que esta leyendo el sensor (en formato Arduino)
	virtual void sendData() = 0;	//! Envia toda la información al cliente
};

class IRsensor : public sensor {
private:
	int rawMeasure;		//! Última medida leida 
	float measure;		//! Última medida leida (en mV)

	float alpha, beta;	//! Coeficientes de la función que ajustan el comportamiento real de cada sensor a su fórmula matemática

	const static float minimumRange = 0.1;	//! Medida mínima que es capaz de leer el sensor
	const static float maximumRange = 0.8;	//! Medida máxima que es capaz de leer el sensor
	const static int FOV = 8;		//! Vilches sabrá xD


	
	// Multiplexer
	// Este código no describe realmente a la clase sensor, pero es necesario para poder trabajar con el multiplexer 
	
	bool A, B, C, channel;	//! Dirección física del sensor en la entrada-salida del MUX
	int pinA, pinB, pinC, pinX, pinY;   //! Pines del Arduino a los que esta conectado cada pin del MUX

public:
	IRsensor(){}									//! Constructor por defecto
	void setCoeffs(float alph, float bet){this->alpha=alph; this->beta=bet;}	//! Establece los coeficientes de ajuste de la función	
	void printCoeffs(){Serial.println(this->alpha); Serial.println(this->beta);}// Función de debug 	
	void setMuxConnections(int cpin, int bpin, int apin, int xpin, int ypin);	//! Establece las conexiones físicas del multiplexer con el Arduino
	void setSelect(bool bitC, bool bitB, bool bitA, bool selectedChannel);		//! Establece los valores de los selectores para este sensor
	
	void readSensor();								//! Almacena la última medida leida
	void printMeasure(){Serial.println(this->measure);}
	void sendData();								//! Mejorar la abstraccion del sensor + multiplexer
};

/*
class USsensor : public sensor {
private:
	int triggerPin;
public:
	USsensor(int readerPin, int triggerPin);
	void read();
	void trig();
}*/

#endif
