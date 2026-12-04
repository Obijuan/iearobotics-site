#include "Arduino.h"
#include "Sensor.h"

// Infrared sensor

void sensor::setIdentifier(char id[15]){
	for (int i=0; i < sizeof(this->identifier); i++){
		this->identifier[i] = id[i];
	}
}

void IRsensor::setMuxConnections(int cpin, int bpin, int apin, int xpin, int ypin){
	this->pinC = cpin; 
	this->pinB = bpin; 
	this->pinA = apin; 
	this->pinX = xpin; 
	this->pinY = ypin;
}

void IRsensor::setSelect(bool bitC, bool bitB, bool bitA, bool selectedChannel){
	this->C = bitC; 
	this->B = bitB; 
	this->A = bitA; 
	this->channel = selectedChannel;
}

void IRsensor::readSensor(){
	digitalWrite(this->pinA, this->A);
	digitalWrite(this->pinB, this->B);
	digitalWrite(this->pinC, this->C);
        
	if (this->channel)
		this->rawMeasure = analogRead(this->pinX);
	else
		this->rawMeasure = analogRead(this->pinY);

	this->measure = this->rawMeasure*5000/1024; 
  	this->measure = this->alpha*pow(this->measure,-this->beta);
}

void IRsensor::sendData(){
  	Serial.print(this->identifier);
  	Serial.print("\t");
	delay(100);   
  	//Serial.print(this->measure);
  	//Serial.print("\t");
  	Serial.print(this->x);
  	Serial.print("\t");
	delay(100);
  	Serial.print(this->y);
  	Serial.print("\t");
	delay(100);  	
	Serial.print(this->theta);
  	Serial.print("\t");
	delay(100);  	
	Serial.print(this->minimumRange);
  	Serial.print("\t");
	delay(100);  	
	Serial.print(this->maximumRange);
  	Serial.print("\t");
	delay(100);
  	Serial.println(this->FOV); 
}

// Ultrasonic sensor


	
