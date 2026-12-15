// DESCRIPTION
/*
TRANSMITTER (TX) VERSION

This program is the integration between the flex sensor control program with the wireless transmission program over the Enhanced Shockburst Protocol (ESB) on the nRF24L01+.

It will first configure a number of servo assemblies.

It will then establish a connection between two nRF transceivers.

It will then collect analog input from flex sensors setup in a voltage divider configuration.

This input will be converted from analog to digital PWM signals in a degree range of 0-180.

The degree value for each signal will then be sent across the wireless connection to the receiver module.

The receiver module will then write the position of each servo corresponding with its angle value.
*/


// INPUT
// assembly count, analog values


// PROCESS
/*
1. Configure flex sensors as voltage dividers to control analog input.
2. Map analog input values to a degree range from 0 to 180.
3. Transmit converted degree values to servos as digital PWM signals over wireless connection.
4. Write values as servo positions.
*/


// OUTPUT
// digital PWM values (wireless), servo position


//**************** PROGRAM START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>
#include <Servo.h>
#include <RF24.h>
#include <SPI.h>
#include <printf.h>

// GLOBAL CONSTANTS INITIALIZATION

// nRF24L01+ PINS (UNO)
const int CE_PIN = 7;
const int CSN_PIN = 8;
const int SCK_PIN = 13;
const int MOSI_PIN = 11;
const int MISO_PIN = 12;

const int MAX_TRANSMIT_SIZE = 32 + 1;

// SERVO DIGITAL PWM/ANALOG PINS (UNO)
const int ANALOG_PIN_COUNT_UNO = 6;
const int PWM_PIN_COUNT_UNO = 6;

const int ANALOG_PINS_UNO[ANALOG_PIN_COUNT_UNO] = { A0, A1, A2, A3, A4, A5 };
const int PWM_PINS_UNO[PWM_PIN_COUNT_UNO] = { 3, 5, 6, 9, 10, 11 };

// ABSTRACTIONS
const int NODE1 = 0;
const int NODE2 = 1;

const int RECEIVE = 0;
const int TRANSMIT = 1;

// MEMORY ADDRESS SETUP
const uint8_t MEMORY_INDEX[][6] = {"NODE1" , "NODE2"};

// RADIO INITIALIZATION
RF24 radio(CE_PIN, CSN_PIN);

// PROGRAM SETTINGS
int radioIdentifier = NODE2;    // 1 for TX, 0 for RX
int transmitMode = TRANSMIT;       // Ditto

const int ASSEMBLY_COUNT = 3;

Servo servo1;
Servo servo2;
Servo servo3;

Servo servoArray[ASSEMBLY_COUNT] = { servo1, servo2, servo3 };

// GLOBAL DECLARATIONS
int analogInput[ASSEMBLY_COUNT] = {};

const int BUFFER_SIZE = 100;
char outputBuffer[BUFFER_SIZE] = {};

const int FILTER_READ_COUNT = 5;
int filterReadings[ASSEMBLY_COUNT][FILTER_READ_COUNT];
int filterTotal[ASSEMBLY_COUNT] = {};
int filterAverage[ASSEMBLY_COUNT] = {};
int filterIndex[ASSEMBLY_COUNT] = {};

// FUNCTION PROTOTYPES
void attachPins();
void writeServos();

// SETUP FUNCTION INITIALIZATION
void setup() {

	// MONITOR BOOT DELAY
	delay(2000);

	// MONITOR SPEED
	Serial.begin(115200);

    // RADIO FUNCTION CHECK
    if (!radio.begin())
	{
		Serial.println("ERROR: RADIO HARDWARE NOT RESPONDING! FREEZING PROGRAM...");
		bool RADIO_ERROR = 1;
		while(RADIO_ERROR){};
	}

    // RADIO SETUP

	// POWER MODERATION SETTING (FOR TRANSCEIVERS IN CLOSE PROXIMITY)
	radio.setPALevel(RF24_PA_LOW);

	// TRANSMISSION SIZE OPTIMIZATION
	radio.setPayloadSize(sizeof(analogInput[0]));

	// TX AND RX PIPE SETUP
	radio.openWritingPipe(MEMORY_INDEX[radioIdentifier]);
	radio.openReadingPipe(1, MEMORY_INDEX[!radioIdentifier]);

	// TX OR RX RADIO CONFIGURATION
	if (transmitMode)
		radio.stopListening();
	else
		radio.startListening();

	// DEBUGGING INFORMATION (COMMENTED OUT BY DEFAULT)
	printf_begin();
	radio.printDetails();
	radio.printPrettyDetails();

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

    if (transmitMode)
    {
        for (int index = 0; index < ASSEMBLY_COUNT; index++)
        {
            analogInput[index] = map(analogRead(ANALOG_PINS_UNO[index]), 0, 1023, 0, 180);
            analogInput[index] = map(analogInput[index], 45, 90, 0, 180);

            unsigned long startTimer = micros();
            bool transmission = radio.write(&analogInput[index], sizeof(analogInput[index]));
            unsigned long endTimer = micros();
		    unsigned long timeElapsed = endTimer - startTimer; 
            
            if (transmission)
            {
			sprintf(outputBuffer, "Time to transmit: %lu milliseconds. Sent: ASSEMBLY %d, ANALOG PIN %d, DIGITAL PIN %d, ANGLE %d", timeElapsed, index, ANALOG_PINS_UNO[index], PWM_PINS_UNO[index], analogInput[index]);
			Serial.println(outputBuffer);
            }
            else
			Serial.println("Transmission failed or timed out.");
        }
    }
    else
    {
        for (int index = 0; index < ASSEMBLY_COUNT; index++)
        {
            uint8_t pipe;

            if (radio.available(&pipe))
            {
                uint8_t payloadSize = radio.getPayloadSize();           

                radio.read(&analogInput[index], payloadSize);

				analogInput[index] = map(analogRead(ANALOG_PINS_UNO[index]), 0, 1023, 0, 180);
            	analogInput[index] = map(analogInput[index], 45, 90, 0, 180);

                filterTotal[index] -= filterReadings[index][filterIndex[index]];
                filterReadings[index][filterIndex[index]] = analogInput[index];
                filterTotal[index] += filterReadings[index][filterIndex[index]];

                filterIndex[index]++;

                if (filterIndex[index] >= FILTER_READ_COUNT)
                    filterIndex[index] = 0;

                filterAverage[index] = filterTotal[index] / FILTER_READ_COUNT;

                servoArray[index].write(filterAverage[index]);

                sprintf(outputBuffer, "Received %d bytes on pipe %d. Received: ASSEMBLY %d, ANALOG PIN %d, DIGITAL PIN %d, ANGLE %d, WROTE %d", payloadSize, pipe, index, ANALOG_PINS_UNO[index], PWM_PINS_UNO[index], analogInput[index], filterAverage[index]);
                Serial.println(outputBuffer);
            }
			else
			{
				Serial.println("No transmitter found. Waiting...");
			}
        }       
    }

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

4. Smoothing: Jumpy or erratic sensors can be the cause of jittery servos. One way to compensate for this is to create a simple running average
for whatever data is being communicated. This will prevent servos from spazzing out as values jump by plus or minus 1 or so. Additionally, when
calculating these types of values it is important to structure it in a way to prevent lag/computational overhead.

Due to the number of assemblies being used, a running average must be calculated for each one. In this case, the use of multidimensional arrays
is necessitated (to allow for a variable size in the number of assemblies). 

Note that the higher the number of readings used to calculate a simple running average, the higher the latency. While the servos may move more smoothly,
they will do so at the expense of real-time feedback speed.

5. Size transmissions: Ensure that the size matches. Overflow or miscommunication errors can result from transmitting things such as an entire set of data
in one transmission versus a single entry.

6. Reception timing: Note that two separate loops for both a transmitter and a receiver over a shared data set may cause issues.
If an index of a multi-data set like an array is called without any shared reference point, then it is possible that the receiver 
will interpet an index entry as a different point than the transmitter, because the programs were run at separate times.

While this nRF24L01+ driver library accounts for matching data sets based on memory indexing, it does not do so for an object like array indices.
Therefore an array index on a transmitter may correspond to a different index of the same array on the receiver.

In this case, each analog pin/flex sensor will end up controlling the wrong servo.

In order to fix this, a larger loop to encapsulate both the transmitter and receiver code is used for each index.
*/