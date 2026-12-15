// DESCRIPTION
/*
This program is designed to build upon the analog read program.

It is designed to execute almost the same exact program but with the analog values mapped to a degree range.

It will read a value from an analog pin.

It will then print this value to the serial monitor.

This program is intended to be used with a potentiometer or a voltage divider setup for a flex sensor (using a min. 10k resistor).

The purpose is to see how a flex sensor may be used with the values corresponding to degree ranges used for servo control.
*/


// INPUT
// analog value


// PROCESS
/*
1. Assign analog pin to be read.
2. Read value from analog pin.
3. Map analog value to degree range.
4. Print value to serial monitor.
5. Run until test ends.
*/


// OUTPUT
// degree value


//**************** TEST START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>

// GLOBAL SETUP
// N/A

// CONSTANT INITIALIZATION
const int ANALOG_PIN = A0;

const int BUFFER_SIZE = 100;

// DECLARATION
int pinValue;

char outputBuffer[BUFFER_SIZE] = {};

// SETUP FUNCTION INITIALIZATION
void setup() {

    // START DELAY
    delay(2000);

	// MONITOR SPEED
	Serial.begin(115200);

	// INPUT
    // N/A

}

// LOOP FUNCTION INITIALIZATION
void loop() {


	// PROCESS
    pinValue = map(analogRead(ANALOG_PIN), 0, 1023, 0, 180);
    sprintf(outputBuffer, "%d", pinValue);

	// OUTPUT
    Serial.println(outputBuffer);

	delay(250);

}

//**************** TEST END ****************


// PRIMARY CONCEPTS
/*
1. Only analog pins are to be used for reading.

2. Variable voltage divider: Potentiometers are three-terminal components that can be used to control different parts of a circuit via analog input.
A good example is the volume knob on most audio devices. The purpose of using a flex sensor + resistor is conceptually the same as a potentiometer,
but its design conforms to better translate the dexterity and mechanical movement of fingers.  

3. Calibration: An analog signal on an Arduino Uno is registered from 0-1023 due to the analog pins having 10-bit architecture.
While it may be clear which position corresponds to which value on a potentiometer, it may not be as clear for a flex sensor.
Testing to see which values are output according to the orientation of the finger is important to ensure accuracy.

Based on current testing, it appears that a fully upright flex sensor has a max angle value of about ~90. Going over this number
will cause the potentiometer to read 0 or 1 (although it may be the result of a loose electrical connection).

An almost fully bent flex sensor has an angle value of about ~45.

These values appear to be consistent with the previous tests from the original analog_read program.

4. Orientation: The flex sensor appears to be designed to bend in a concave manner with the resistance strips facing outwards.

5. Resistor location: The position of the resistor within the circuit will determine how the values of the analog input will
be interpreted. Having it on the GND portion of the circuit is intuitive to the bend of the flex sensor, whereas putting it on the 
VCC side will invert the values. While it will still work, it may be confusing and/or unintuitive.
*/