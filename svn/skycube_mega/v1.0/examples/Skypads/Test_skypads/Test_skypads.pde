//----------------------------------------------------------------
//-- Skypads example
//-- The buttons of the skypad board are read and sent to the PC
//-- though the serial port
//--------------------------------------------------------------
//-- (c) Juan Gonzalez-Gomez (Obijuan), Dec 2011
//-- GPL license
//---------------------------------------------------------------

//-- Mapping between the skypads and skymega pins
const int UP_1    = 2;
const int LEFT_1  = 3;
const int DOWN_1  = 4;
const int RIGHT_1 = 5;

const int UP_2   = 6;
const int LEFT_2 = 7;
const int DOWN_2 = A0;
const int RIGHT_2= A1;

//-- Array of buttons. This allows reading the button 
//-- state by reading the array
const int skypads[]={UP_1, DOWN_1, LEFT_1, RIGHT_1,
                     UP_2, DOWN_2, LEFT_2, RIGHT_2};

void setup()
{
  //-- Configure the serial port
  Serial.begin(9600);
  
  //-- Configure all the skypads button as inputs
  //-- No internal pull-up should be activated
  //-- (the skypads already have pull-ups resistors)
  for (int i=0; i<8; i++)
    pinMode(skypads[i],INPUT);
}

//-- Variable for reading the skypads buttons
int button;

void loop() 
{
  //-- Read all the buttons and send their state (0,1) to
  //-- the serial port
  for (int i=0; i<8; i++) {
    button = digitalRead(skypads[i]);
    Serial.print(button,DEC);
  }
  Serial.println(); 
}
