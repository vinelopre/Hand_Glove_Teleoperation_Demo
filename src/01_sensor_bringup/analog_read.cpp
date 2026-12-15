// DESCRIPTION
/*
This program is designed to test for the output on an analog pin to see if there is electrical noise.

It will read a value from an analog pin.

It will then print this value to the serial monitor.

This program is intended to be used with a potentiometer or a voltage divider setup for a flex sensor (using a min. 10k resistor).
*/


// INPUT
// analog pin


// PROCESS
/*
1. Assign analog pin to be read.
2. Read value from analog pin.
3. Print value from analog pin to serial monitor.
4. Run until test ends.
*/


// OUTPUT
// pin value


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
    pinValue = analogRead(ANALOG_PIN);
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

3. Analog-to-Digital Conversion: The Arduino Uno, despite being an 8-bit microcontroller, has analog-to-digital conversion (ADC) capability with a 10-bit resolution. Therefore, analog values have a range from 0-1023.

Thhe microcontroller (ATmega328P) on the Arduino Uno is 8-bit, meaning its CPU processes 8 bits of data at a time. This relates to the width of its data paths, registers, and ALU (Arithmetic Logic Unit).

The Analog-to-Digital Converter (ADC) is a separate peripheral within the microcontroller. It converts an analog voltage (0 to 5V) to a digital value. 
The bit depth of the ADC is independent of the microcontroller's architecture. An 8-bit microcontroller can include peripherals (like ADCs) that operate at different bit resolutions.

The ADC on the Arduino Uno is 10-bit, meaning it can produce 2^10 = 1024 different values, ranging from 0 to 1023.
This is NOT the same as the digital I/O pins on the Arduino, which are strictly designed to interface with digital components (binary, or HIGH/LOW or 1/0 values).

When you use an analog pin to read a voltage, the ADC samples this voltage and converts it into a digital value between 0 and 1023. The 10-bit resolution allows for finer voltage measurements, providing more precise readings.

4. Calibration: While it may be clear which position corresponds to which value on a potentiometer, it may not be as clear for a flex sensor.
Testing to see which values are output according to the orientation of the finger is important to ensure accuracy.

Based on current testing, it appears that a fully upright flex sensor has a value of about ~500.

An almost fully bent flex sensor has a value of about ~250.

If the circuit is inverted, a fully bent flex sensor has a value of about 750-800. This is not what you should be seeing.

If a reading of ~1023 is constantly being read, then the either there is a short circuit or there may be a misplacement of the analog wire/resistor.
Remember, the analog input must be read from between the flex sensor and the resistor from the GND side.

If a reading of 0 is constantly being read, there is no current and/or a disconnected circuit. It may be that the wires were loosely spliced together, a clean break in the conductive ink of the flex sensor, or
the power was not turned on.
*/