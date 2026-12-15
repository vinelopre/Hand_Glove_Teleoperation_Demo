// DESCRIPTION
/*
This program is a variation of the basic servo shield demonstration program.

It now incorporates the usage of flex sensors (variable voltage dividers) to control servo output.

It will initialize the servo shield driver.

Then it will take analog input from flex sensors and convert it to digital input/output signals.

The signals will then be routed between the microcontroller and each servo to control movement.
*/


// INPUT
// flex sensor analog input


// PROCESS
/*
1. Initialize servo driver.
2. Receive analog input from flex sensors.
3. Convert analog values to digital PWM signals.
4. Write PWM signal values 
*/


// OUTPUT
// servo movement


//**************** PROGRAM START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// GLOBAL CONSTANTS INITIALIZATION

// PIN SETTINGS
const int OUTPUT_BUFFER_SIZE = 100;

const int ANALOG_PIN_COUNT_UNO = 6;
const int PWM_PIN_COUNT_UNO = 6;

const int ANALOG_PINS_UNO[ANALOG_PIN_COUNT_UNO] = { A0, A1, A2, A3, A4, A5 };
const int PWM_PINS_UNO[PWM_PIN_COUNT_UNO] = { 3, 5, 6, 9, 10, 11 };

// SERVO DRIVER SETTINGS
const int MG996R_PWM_MIN = 102;
const int MG996R_PWM_MAX = 512;

const int MG996R_MICROS_MIN = 500;
const int MG996R_MICROS_MAX = 2500;

const int MG996R_PWM_PERIOD = 50;

// PROGRAM SETTINGS
const int ASSEMBLY_COUNT = 1;

const int BUFFER_SIZE = 100;

// GLOBAL DECLARATIONS
int analogInput[ASSEMBLY_COUNT] = {};

char outputBuffer[BUFFER_SIZE] = {};

// SERVO DRIVER INITIALIZATION
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// SETUP FUNCTION INITIALIZATION
void setup() {

	// MONITOR BOOT DELAY
	delay(2000);

	// MONITOR SPEED
	Serial.begin(115200);

    // SERVO DRIVER SETUP
    pwm.begin();
    
    // SERVO DRIVER FREQUENCY
    pwm.setOscillatorFrequency(27000000);
    pwm.setPWMFreq(MG996R_PWM_PERIOD);

	// LOCAL CONSTANTS INITIALIZATION
	// N/A

	// LOCAL DECLARATIONS
    // N/A

	// INPUT

}

// LOOP FUNCTION INITIALIZATION
void loop() {


	// PROCESS
    for (int index = 0; index < ASSEMBLY_COUNT; index++)
    {
        analogInput[index] = analogRead(ANALOG_PINS_UNO[index]); 

        int convertedMicros = map(analogInput[index], 0, 1023, MG996R_MICROS_MIN, MG996R_MICROS_MAX);
        convertedMicros = map(convertedMicros, 900, 1300, MG996R_MICROS_MIN, MG996R_MICROS_MAX); 

        if (convertedMicros >= MG996R_MICROS_MAX)
            convertedMicros = MG996R_MICROS_MAX;
        else if (convertedMicros <= MG996R_MICROS_MIN)
            convertedMicros = MG996R_MICROS_MIN;  

        sprintf(outputBuffer, "%d", convertedMicros);
        Serial.println(outputBuffer);
        
        pwm.writeMicroseconds(index, convertedMicros);
    }

	// OUTPUT
    // N/A

}

//**************** PROGRAM END ****************


// PRIMARY CONCEPTS
/*
Inspiration for this program can be found at https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library/blob/master/examples/servo/servo.ino

1. Inter-Integrated Circuit (I2C): This is a serial communication protocol used between multiple devices over just two wires: the Serial Data Line (SDA) and the Serial Clock Line (SCL). 
This protocol allows multiple devices to communicate with each other using unique addresses, making it efficient for connecting various components to an Arduino board.

The Serial Data Line (SDA) is used for transferring data between the devices connected on an I2C bus. It is a bidirectional line, meaning that data can flow in both directions (from master to slave and from slave to master).

Serial Clock Line (SCL): This line is used to synchronize the data transfer between devices. The master device generates clock signals on this line to coordinate when data is sent and read on the SDA line.

2. Driver units: This driver does not use angle measurements such as the one in the standard Arduino servo library. Instead, it either uses
microseconds through the writeMicroseconds() function (more convenient but less precise), or pulse length counts through the setPWM() function.

3. Calibration: A calculation is necessary to determine the minimum and maximum pulse length counts (and therefore millisecond ranges). It is possible
to derive these values from the datasheet of whatever servo component is being used (in this case, an MG996R servo with a PWM duty cycle of 20ms or 50hz).

The MG996R servo typically operates with a pulse width range of about 500 to 2500 microseconds to cover its full range of motion.

The PCA9685 is a 12-bit PWM driver, which means it has 4096 discrete steps per PWM cycle. The PWM frequency is typically set to 50 Hz for controlling servos, corresponding to a period of 20 milliseconds (20000 microseconds).

4. Speed control: The speed of the servo can be controlled by how large the increment or decrement of values are being performed on steps.
The higher the value, the faster the servo will change position (up to its maximum rotation speed).
*/
