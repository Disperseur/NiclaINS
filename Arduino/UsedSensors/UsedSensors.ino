/*
 * This example shows how to use the access the IMU data and plot it in real time.
 * 
 * Every 50 milliseconds, this sketch will send the x,y and z accelerometer (SensorID 4) and
 * gyroscope (SensorID 22) values over serial from the BHI260AP six axis IMU.
 * These six values are visually displayed with the Serial Plotter in the Arduino IDE. 
 * 
 * Instructions:
 * 1. Upload this sketch to your Nicla Sense ME board.
 * 2. Open the Serial Plotter at a baud rate of 115200.
 * 3. The three axis values for both the accelerometer and gyroscope will be printed to the Serial Plotter.
 * 4. Optionally, you can change the visibility of each data by clicking on the legend.
 * 
 * Initial author: @mcmchris
 */

#include "Arduino_BHY2.h"
#include "math.h"


SensorXYZ accel(SENSOR_ID_ACC);
SensorXYZ gyro(SENSOR_ID_GYRO);
SensorXYZ magnetometer(SENSOR_ID_MAG);
Sensor pressure(SENSOR_ID_BARO);

float heading = 0;


void setup() {
  Serial.begin(115200);

  BHY2.begin();
  accel.begin();
  gyro.begin();
  magnetometer.begin();
  pressure.begin();


  accel.setRange(4); // +-4g
  gyro.setRange(1000); // 1000dps
}

void loop() {
  static auto printTime = millis();

  // Update function should be continuously polled
  BHY2.update();

  if (millis() - printTime >= 50) {
    printTime = millis();


    float accelX = ((float)accel.x() / 32768.0) *4;
    float accelY = ((float)accel.y() / 32768.0) *4;
    float accelZ = ((float)accel.z() / 32768.0) *4;

    // Accelerometer values
    Serial.print("acc: ");
    Serial.print(accelX);
    Serial.print(", ");
    Serial.print(accelY);
    Serial.print(", ");
    Serial.println(accelZ);

    // Gyroscope values
    Serial.print("gyro: ");
    Serial.print(gyro.x());
    Serial.print(", ");
    Serial.print(gyro.y());
    Serial.print(", ");
    Serial.println(gyro.z());

    // Magnetometer values
    // heading = round(atan2(magnetometer.x(), magnetometer.y()) * 180.0 / PI);
    // Serial.println("hdg: " + String(heading) + "º");
    Serial.print("Mag: ");
    Serial.print(magnetometer.x());
    Serial.print(", ");
    Serial.print(magnetometer.y());
    Serial.print(", ");
    Serial.println(magnetometer.z());


    // Pressure values
    Serial.println("P: " + String(pressure.value()) + " hPa");
  }
}