/*
  LED_BUILTIN is set to the LED pin
  based on an example project from the IDE
  https://docs.arduino.cc/built-in-examples/basics/Blink/

  this program implements a concept I created called a standard morse increment
  it defines 1000ms as the length of time allowed for one morse 'mbit' to be communicated
  the light will be on for a short or long portion of that time and off for the rest
  morse letters are communicated through a sequence of mbits
  each letter is followed by a full standard morse increment of time with the LED off
  the entire message is terminated with three increments of time with the LED off
  
  SOS: ... --- ...
*/

// the setup function runs once when you press reset or power the board
void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
}

// Transmit morse code message S.O.S
void loop() {
  transmit_S();   // S
  transmit_O();   // O
  transmit_S();   // S
  transmit_eom(); // ...
}

void transmit_S() {
  transmit_short();
  transmit_short();
  transmit_short();
  transmit_eol();
}

void transmit_O() {
  transmit_long();
  transmit_long();
  transmit_long();
  transmit_eol();
}

void transmit_short() {
  // assumed invariant: voltage level is LOW and LED is off
  digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
  delay(200);                       // wait for a short while
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW
  delay(800);                       // wait for the rest of the standard morse increment
}

void transmit_long() {
  // assumed invariant: voltage level is LOW and LED is off
  digitalWrite(LED_BUILTIN, HIGH);  // turn the LED on (HIGH is the voltage level)
  delay(800);                       // wait for a long while
  digitalWrite(LED_BUILTIN, LOW);   // turn the LED off by making the voltage LOW
  delay(200);                       // wait for the rest of the standard morse increment
}

// eol: end of letter
void transmit_eol() {
  // assumed invariant: voltage level is low following transmition of an mbit
  delay(1000);                       // wait for a full standard morse increment
}

// eom: end of message
void transmit_eom() {
  delay(3000);                       // wait for three full standard morse increments
}