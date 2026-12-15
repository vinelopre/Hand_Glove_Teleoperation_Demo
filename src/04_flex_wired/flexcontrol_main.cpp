// DESCRIPTION
/*
This program is a modified version of the potcontrol program intended to be used with flex sensors in a voltage divider configuration.

Note that it does not contain any test programs unlike the potcontrol program.

It will configure a number of servos and then write positions to them based on input from analog pins wired to a number of flex sensors.

It will check to make sure that the number of assemblies (servos and flex sensor count) match prior to executing the program.

It will take the input range from corresponding analog pins and then map them to a degree range from 0 to 180.

This degree will then be sent to the servos to control their rotation position.

This process will repeat for as long as the setup conditions and program are active.
*/


// INPUT
// assembly count, analog values


// PROCESS
/*
1. Configure flex sensors as voltage dividers to control analog input.
2. Map analog input values to a degree range from 0 to 180.
3. Transmit converted degree values to servos as digital PWM signals.
4. Write values as servo positions.
*/


// OUTPUT
// digital PWM values, servo position


//**************** PROGRAM START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>
#include <Servo.h>

// GLOBAL CONSTANTS INITIALIZATION
const int OUTPUT_BUFFER_SIZE = 100;

const int ANALOG_PIN_COUNT_UNO = 6;
const int PWM_PIN_COUNT_UNO = 6;

const int ANALOG_PINS_UNO[ANALOG_PIN_COUNT_UNO] = { A0, A1, A2, A3, A4, A5 };
const int PWM_PINS_UNO[PWM_PIN_COUNT_UNO] = { 3, 5, 6, 9, 10, 11 };

// PROGRAM SETTINGS
const int ASSEMBLY_COUNT = 3;

Servo servo1;
Servo servo2;
Servo servo3;

Servo servoArray[ASSEMBLY_COUNT] = { servo1, servo2, servo3 };

// GLOBAL DECLARATIONS
int analogInput[ASSEMBLY_COUNT] = {};

// FUNCTION PROTOTYPES
void attachPins();
void writeServos();

// SETUP FUNCTION INITIALIZATION
void setup() {

	// MONITOR BOOT DELAY
	delay(2000);

	// MONITOR SPEED
	Serial.begin(115200);

	// LOCAL CONSTANTS INITIALIZATION
	// N/A

	// LOCAL DECLARATIONS
	// N/A

    // PIN SETUP
    attachPins();

	// INPUT
    // N/A
	

}

// LOOP FUNCTION INITIALIZATION
void loop() {


	// PROCESS
    writeServos();

	// OUTPUT
    // N/A

}

//**************** PROGRAM END ****************

// FUNCTION DEFINITIONS

// Sets up pins.
void attachPins()
{
	// OUTPUT PIN SETUP
	for (int index = 0; index < ASSEMBLY_COUNT; index++)
		pinMode(PWM_PINS_UNO[index], OUTPUT);

	// INITIAL INPUT AND POSITION SETUP
	for (int index = 0; index < ASSEMBLY_COUNT; index++)
	{
		analogInput[index] = analogRead(ANALOG_PINS_UNO[index]);
		servoArray[index].attach(PWM_PINS_UNO[index]);
	}
}

// Writes servo positions. Modified to accommodate for flex sensors.
void writeServos()
{
	for (int index = 0; index < ASSEMBLY_COUNT; index++)
	{
        // Note the additional map function.
		analogInput[index] = map(analogRead(ANALOG_PINS_UNO[index]), 0, 1023, 0, 180);
        analogInput[index] = map(analogInput[index], 45, 90, 0, 180);
		servoArray[index].write(analogInput[index]);
	}
}


// PRIMARY CONCEPTS
/*
1. Redundancy of code: Note that all values of analog/digital PWM pins are listed. This helps if additional assemblies are to be added for 
configuration without having to rewrite large parts of the program. If there is additional code that may be using these pins (such as for wireless modules) 
it may cause interference.

2. Max assembly count: The Arduino Uno is only able to support a maximum of 6 servos due to the pin layout. Any additional
assemblies will require the usage of a servo shield or breakout board of some kind. A larger microcontroller, such as the 
Arduino Mega, is also appropriate. A combination of the two will likely yield the most possible options.

3. Digital PWM pin: The only digital pins compatible with servos on the Arduino Uno, and most other Arduino boards, are marked with a special
'~' icon. This is due to the pulse width modulation (PWM) feature of these pins. Not using these pins for servos will cause issues. Additionally,
the values that can be read from these pins have a resolution between 0-255 since the PWM signal is configured with an 8-bit timer.
*/