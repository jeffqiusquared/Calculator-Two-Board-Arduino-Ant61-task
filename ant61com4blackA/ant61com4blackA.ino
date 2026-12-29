#include <SoftwareSerial.h>


SoftwareSerial TwoBoards(10, 11);
//10  is RX, 11 is TX


void setup() {
 Serial.begin(9600);
 TwoBoards.begin(9600);
}


void loop() {
 //push inputted expression to Board B, RX
 if (Serial.available()) TwoBoards.write(Serial.read());

 //push the answer to the serial monitor
 if (TwoBoards.available()) Serial.write(TwoBoards.read());
}
