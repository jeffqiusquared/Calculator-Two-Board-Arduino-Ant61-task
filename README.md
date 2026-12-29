ANT61 Embedded Systems Task
I used two Arduino UNO R3 boards to communicate with each other. Board A sends a math expression, Board B works it out and sends the answer back.

It can do +,-,*,/, sqrt() and brackets.


Wiring
Breadboard in the middle.
Board A pin 10 to Board B pin 11
Board A pin 11 to Board B pin 10
GND to GND

How to run it
Upload 'ant61com3blueB' to Board B and 'ant61com4blackA' to Board A.
Open the Serial Monitor for Board A.
Make sure it is set to 9600 baud and Newline
Type in a math expression that is within the specified mathematical operations, and send it.

Limitations
Spaces are ignored, so inputs like 1 2 are read as 12.
Board A is the designated set asker (TX) and Board B is the designated set answer (RX).
Limited to the established mathematical operations, so cannot compute cube roots, squares, letters, etc.

LLM usage
Claude was used particularly in positions where I got stuck, and to debug the code, checking for errors and suggesting fixes and addons.
