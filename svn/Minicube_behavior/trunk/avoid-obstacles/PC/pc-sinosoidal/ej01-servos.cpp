/******************************************************************************/
/* ej01-servos.cpp   Juan Gonzalez Gomez. July 2010                           */
/*----------------------------------------------------------------------------*/
/* Example of seting the angle of a servo through the serial port             */
/*----------------------------------------------------------------------------*/
/* GPL LICENSE                                                                */
/*----------------------------------------------------------------------------*/
/******************************************************************************/

#include <iostream>
#include <SerialPort.h>

using namespace std;

int main(int argc, char **argv)
{

  //-- Check if the serial device name is given
  if (argc<2) {
    cerr << "No serial device name is given" << endl;
    return 1;
  }

  cout << "Serial port: " << argv[1] << endl;
  cout << "Opening..." << endl;

  //-- Open the serial port
  //-- Serial port configuration: 9600 baud, 8N1
  SerialPort serial_port(argv[1]);
  try {
    serial_port.Open(SerialPort::BAUD_9600,
                     SerialPort::CHAR_SIZE_8,
                     SerialPort::PARITY_NONE,
                     SerialPort::STOP_BITS_1,
                     SerialPort::FLOW_CONTROL_NONE);
  }
  catch (SerialPort::OpenFailed E) {
    cerr << "Error opening the serial port" << endl;
    return 1;
  }

  //-- Enable all the servos
  serial_port.WriteByte(0x45);
  serial_port.WriteByte(0xFF);

  while(1) {
    int pos;
    int servo;
    cout << "Servo(1-8) Angle(-90,90): ";
    cin >> servo;
    cin >> pos;

    //-- Translate from degrees to servo pulse-width (time)
    unsigned char pos_time;
    pos_time = (pos + 90)*0x45/90;

    //-- Set the servo angle
    serial_port.WriteByte(0x57);
    serial_port.WriteByte(servo);
    serial_port.WriteByte(pos_time);
  }


  serial_port.Close();
  return 0;
}
