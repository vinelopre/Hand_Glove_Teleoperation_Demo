// DESCRIPTION
/*
This program is designed to read values from an MPU6050 gyroscope.

It will initialize an MPU6050 and then read values on an x, y, and z axis.

It will then output these values to the serial monitor.
*/


// INPUT
// spatial position


// PROCESS
/*
1. Initialize gyroscope.
2. Initialize accelerometer range.
3. Initialize gyroscope range.
4. Set filter bandwidth.
5. Read x, y, and z accelerations.
6. Output values to display.
*/


// OUTPUT
// x-axis acceleration, y-axis accleration, z-axis acceleration


//**************** PROGRAM START ****************


// HEADER FILE/PREPROCESSOR LIBRARY INITIALIZATION
#include <Arduino.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

// GYROSCOPE INITIALIZATION
Adafruit_MPU6050 mpu;

// GLOBAL CONSTANTS INITIALIZATION
// N/A

// GLOBAL DECLARATIONS
// N/A

// SETUP FUNCTION INITIALIZATION
void setup() {

	// MONITOR BOOT DELAY
	delay(2000);

	// MONITOR SPEED
	Serial.begin(115200);

	// GYROSCOPE INITIALIZATION CHECK
	if (!mpu.begin())
	{
		Serial.println("ERROR: NO MPU6050 FOUND. FREEZING PROGRAM...");
		bool gyroInitError = 1;
		while (gyroInitError){}
	}

	// LOCAL CONSTANTS INITIALIZATION
	// N/A

	// LOCAL DECLARATIONS
	// N/A

	// GYROSCOPE SETUP
	mpu.setHighPassFilter(MPU6050_HIGHPASS_0_63_HZ);
	mpu.setMotionDetectionThreshold(1);
	mpu.setMotionDetectionDuration(20);
	mpu.setInterruptPinLatch(true);
	mpu.setInterruptPinPolarity(true);
	mpu.setMotionInterrupt(true);

	// INPUT
	// N/A

}

// LOOP FUNCTION INITIALIZATION
void loop() {


	// PROCESS
	sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

	Serial.print("AccelX:");
	Serial.print(a.acceleration.x);
	Serial.print(",");
	Serial.print("AccelY:");
	Serial.print(a.acceleration.y);
	Serial.print(",");
	Serial.print("AccelZ:");
	Serial.print(a.acceleration.z);
	Serial.print(", ");
	Serial.print("GyroX:");
	Serial.print(g.gyro.x);
	Serial.print(",");
	Serial.print("GyroY:");
	Serial.print(g.gyro.y);
	Serial.print(",");
	Serial.print("GyroZ:");
	Serial.print(g.gyro.z);
	Serial.println("");

	// OUTPUT
	// N/A


}

//**************** PROGRAM END ****************


// PRIMARY CONCEPTS
/*
1. This is not the same thing as yaw, pitch, and roll. Calculating these values requires an additional step.
What this program is doing is printing raw gyroscope data to the serial monitor.
*/