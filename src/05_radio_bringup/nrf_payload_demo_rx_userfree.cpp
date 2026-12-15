// DESCRIPTION
/*
USER-FREE (NO PROMPT) VERSION, FIXED SETTINGS, RECEIVER CODE

This program is designed to demonstrate basic radio communications between two nRF24L01+ wireless transceivers.

It will establish a connection between a transmitter module and a receiver module, and then transmit a set of data across the connection.

The data will then be output to display using the receiving module's connected microcontroller serial monitor.
*/


// INPUT
// data set


// PROCESS
/*
1. Establish connection between transmitter and receiver.
2. Communicate the string "Connection Established!" across the connection.
3. Output the string using the receiving module's host serial monitor.
*/


// OUTPUT
// data set


//**************** PROGRAM START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>
#include <RF24.h>
#include <SPI.h>
#include <printf.h>

// PIN SETUP
const int CE_PIN = 7;
const int CSN_PIN = 8;

// MEMORY ADDRESS SETUP
const byte MEMORY_INDEX[][6] = {"NODE1" , "NODE2"};

// RADIO INITIALIZATION
RF24 radio(CE_PIN, CSN_PIN);

// GLOBAL DECLARATION
int radioIdentifier = 0;
int transmitMode = 0;

const int BUFFER_SIZE = 32;
char outputBuffer[BUFFER_SIZE] = {};
char payloadMessage[BUFFER_SIZE] = "Connection Established!";

// SETUP FUNCTION INITIALIZATION
void setup() {

	// MONITOR DELAY
	delay(2000);

	// MONITOR SPEED
	Serial.begin(115200);

	// CONSTANT INITIALIZATION
	// N/A

	// DECLARATION
	// N/A


	// INPUT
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
	radio.setPayloadSize(sizeof(payloadMessage));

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

}

// LOOP FUNCTION INITIALIZATION
void loop() {


	// PROCESS

	// TX NODE PROGRAM
	if (transmitMode)
	{
		unsigned long startTimer = micros();
		bool report = radio.write(&payloadMessage, sizeof(payloadMessage));
		unsigned long endTimer = micros();
		unsigned long timeElapsed = endTimer - startTimer; 

		if (report)
		{
			sprintf(outputBuffer, "Time to transmit: %lu milliseconds.", timeElapsed);
			Serial.print(outputBuffer);
			Serial.print(" Sent: ");
			Serial.println(payloadMessage);
		}
		else
			Serial.println("Transmission failed or timed out.");
	}

	// RX NODE PROGRAM
	else
	{
		uint8_t pipe;

		if (radio.available(&pipe))
		{
			uint8_t payloadSize = radio.getPayloadSize();
			radio.read(&payloadMessage, payloadSize);

			sprintf(outputBuffer, "Received %d bytes on pipe %d: ", payloadSize, pipe);
			Serial.print(outputBuffer);
			Serial.println(payloadMessage);
		}
	}

	delay(2000);

	// OUTPUT
	// N/A

}

//**************** PROGRAM END ****************


// PRIMARY CONCEPTS
/*
This program is using an optimized fork of the nRF24L01+ driver. Further details can be found here:
https://nrf24.github.io/RF24/index.html

1. Memory address indexing: note the additional empty brackets before the array size in the memory address setup.
Also note the use of a string to represent the memory address. The memory address may be represented in a number of ways,
to include hexadecimal. This program represents it using a string based on a tutorial for the nRF24L01+ at 
https://nrf24.github.io/RF24/examples_2GettingStarted_2GettingStarted_8ino-example.html.

The byte length must correspond to the size of the data.

nRF24L01+ supports a byte size of 3-5. Therefore, the array size should be between 4-6, to account for the maximum
memory address length plus its null terminator. 

Also note the usage of the uint8_t data type. This corresponds to the requirements of the nRF24L01+, which communicates on a byte level.
It sends and receives data as bytes (8 bits). uint8_t represents an 8-bit unsigned integer, making it perfect for the nRF's memory 
allocations. An int, which has a size of 4 bytes (16 bits) in C++, may cause unexpected issues and/or improperly transmitted data.

2. Basic knowledge of pointers and memory addresses is required. A standard array is used for the data set/string transmission
instead of a constant array to accommodate the required parameters of radio.read().

3. User input of the serial monitor: This program is using user input through the serial monitor to control settings.
BE CAREFUL OF NEWLINE BEHAVIOR! If the serial buffer is not flushed when reading values from it (note the usage of Serial.read()) you will
encounter unexpected errors. Note that input which is sent on enter (which can be configured in PlatformIO) will add a newline character.

4. Transmission times may differ occasionally. This may be a result of power issues. 
A capacitor or voltage regulator is likely needed when constructing any circuit with an nRF24L01+ component. Also be wary of random characters or
miscellaneous data being communicated on the hardware, as it may be the result of an electrical issue.

5. The user input version of this program expects the serial port to be present while running. Cutting off power, even temporarily, will cause the code to reset.
Since this code does not expect user input for settings, it will function if reconnected to power even without a terminal interface to reapply the settings.

6. Communications Ports (COM Ports): This program, and end-to-end transmissions in general, makes heavy use of serial ports (note the usage of Serial Port Interface, or SPI)
that transfer information in or out one bit at a time. Ensure that you are configuring the program according to its corresponding COM port. The command `pio device list` will
give you a list of all currently connected devices and their COM ports (and in this case the name of each microcontroller) on a computer.

7. This program requires the use of at least two microcontrollers.
*/
