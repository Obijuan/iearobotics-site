#include <Sensor.h>

IRsensor* lista;

int a = 2;
int b = 3;
int c = 4;

int x = A0;
int y = A1;

void setup(){
  Serial.begin(9600);
  Serial.flush();
  
  lista = (IRsensor*) malloc(2*sizeof(IRsensor));
  
  lista[0].setIdentifier("IR_L0");
  lista[1].setIdentifier("IR_L1");
  
  lista[0].setCoeffs(5,1);
  lista[1].setCoeffs(4,2);
  
  lista[0].setPosition(1,2,3);
  lista[1].setPosition(4,5,6);
  
  lista[0].setMuxConnections(c, b, a, x, y);
  lista[1].setMuxConnections(c, b, a, x, y);
  
  lista[0].setSelect(false, true, true, true);
  lista[1].setSelect(false, true, true, false);
  
  lista[0].printId();
  lista[1].printId();
  
  lista[0].printCoeffs();
  lista[1].printCoeffs();
  
  delay(100);
  
  Serial.println("Estoy en 1"); 
  delay(100);
  Serial.flush();
}

void loop(){
  Serial.println("Estoy en bucle!");
  delay(100);
  Serial.flush();
  for (int i=0; i<2; i++){
    lista[i].readSensor();
    lista[i].printMeasure();
    delay(100);
  }
  Serial.flush();
  delay(1000);
}

