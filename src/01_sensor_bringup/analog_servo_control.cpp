// DESCRIPTION
/*
This program is designed to build upon the analog angle read program.

It is designed to control a servo according to the output angle value.

It will read a value from an analog pin.

It will then print this value to the serial monitor.

The value will also be converted into a digital PWM signal to control the position of a servo.

This program is intended to be used with a potentiometer or a voltage divider setup for a flex sensor (using a min. 10k resistor).

The purpose is to demonstrate servo control using flex sensors.
*/


// INPUT
// analog value


// PROCESS
/*
1. Assign analog pin to be read.
2. Read value from analog pin.
3. Map analog value to degree range.
4. Print value to serial monitor.
5. Transmit value to attached servo using digital PWM signal.
6. Run until test ends.
*/


// OUTPUT
// degree value


//**************** TEST START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>
#include <Servo.h>

// GLOBAL SETUP
// N/A

// SERVO INITIALIZATION
Servo servo;

// CONSTANT INITIALIZATION
const int ANALOG_PIN = A0;
const int DIGITAL_PWM_PIN = 3;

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

    // SETUP AND ATTACH SERVO PINS
    servo.attach(DIGITAL_PWM_PIN);


	// INPUT
    // N/A

}

// LOOP FUNCTION INITIALIZATION
void loop() {


	// PROCESS

    // Value conversions.
    pinValue = map(analogRead(ANALOG_PIN), 0, 1023, 0, 180);
    pinValue = map(pinValue, 45, 90, 0, 180);

    // Write servo positions.
    servo.write(pinValue);

	// OUTPUT
    sprintf(outputBuffer, "%d", pinValue);
    Serial.println(outputBuffer);

}

//**************** TEST END ****************


// PRIMARY CONCEPTS
/*
1. Only analog pins are to be used for reading.

2. Variable voltage divider: Potentiometers are three-terminal components that can be used to control different parts of a circuit via analog input.
A good example is the volume knob on most audio devices. The purpose of using a flex sensor + resistor is conceptually the same as a potentiometer,
but its design conforms to better translate the dexterity and mechanical movement of fingers.  

3. Calibration: An analog signal on an Arduino Uno is registered from 0-1023 due to the microcontroller being 8-bit.
While it may be clear which position corresponds to which value on a potentiometer, it may not be as clear for a flex sensor.
Testing to see which values are output according to the orientation of the finger is important to ensure accuracy.

An additional map function has been used to calibrate the flex sensor outputs to the full 180 degree range of motion of the servo.
Not doing this has the effect of only moving the servo partially, making it appear limited or weak.

Based on current testing, it appears that a fully upright flex sensor has a max angle value of about ~100. Going over this number
will cause the potentiometer to read 0 or 1 (it may be the result of a loose electrical connection).

An almost fully bent flex sensor has an angle value of about ~45.

These values appear to be consistent with the previous tests from the original analog_read program.

4. Orientation: The flex sensor appears to be designed to bend in a concave manner with the resistance strips facing outwards.

5. Resistor location: The position of the resistor within the circuit will determine how the values of the analog input will
be interpreted. Having it on the GND portion of the circuit is intuitive to the bend of the flex sensor, whereas putting it on the 
VCC side will invert the values. While it will still work, it may be confusing and/or unintuitive.

6. Separate power supply: Servos use exponentially more power than most other Arduino components, therefore typically requiring
the use of a separate and external power supply from what the board provides (be sure to check specifications of the servos being used!).  
However, if this is the case, it is highly recommended that the ground is shared between all components.
Not doing so (typically in the case of the microcontroller not being attached to the ground circuit) will introduce odd behavior.

7. Digital PWM pin: The only digital pins compatible with servos on the Arduino Uno, and most other Arduino boards, are marked with a special
'~' icon. This is due to the pulse width modulation (PWM) feature of these pins. Not using these pins for servos will cause issues. Additionally,
the values that can be read from these pins have a resolution between 0-255 since the PWM signal is configured with an 8-bit timer.
*/