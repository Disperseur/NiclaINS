#include "Arduino_BHY2.h"
#include "TRIAD.h"

real_T phi, the, psi;
real_T ax, ay, az, mx, my, mz;

SensorXYZ accel(SENSOR_ID_ACC);
SensorXYZ gyro(SENSOR_ID_GYRO);
SensorXYZ magnetometer(SENSOR_ID_MAG);

void setVector3(real_T dst[3], real_T x, real_T y, real_T z);


void setup() {
  BHY2.begin();
  accel.begin();
  gyro.begin();
  magnetometer.begin();

  accel.setRange(4); // +-4g
  gyro.setRange(1000); // 1000dps

  TRIAD_initialize();

  // reference vectors in navigation frame
  setVector3(rtU.n1, (real_T)(0.0), (real_T)(0.0), (real_T)(1.0)); //gravitational field
  setVector3(rtU.n2, (real_T)(219.0), (real_T)(-167.0),  (real_T)(-725.0)); // mag field

  Serial.begin(115200);
}

void loop() {
  BHY2.update();

  // update TRIADs inputs
  ax = (real_T)(accel.x());
  ay = (real_T)(accel.y());
  az = (real_T)(accel.z());

  mx = (real_T)(magnetometer.x());
  my = (real_T)(magnetometer.y());
  mz = (real_T)(magnetometer.z());

  setVector3(rtU.b1, ax, ay, az);
  setVector3(rtU.b2, mx, my, mz);

  // compute triad 
  TRIAD_step();

  // read and output attitude
  phi = rtY.PhiThePsi[0];
  the = rtY.PhiThePsi[1];
  psi = rtY.PhiThePsi[2];

  Serial.print(phi);
  Serial.print(", ");
  Serial.print(the);
  Serial.print(", ");
  Serial.println(psi);

  delay(10); // Sampling time set in the matlab file
}



void setVector3(real_T dst[3], real_T x, real_T y, real_T z)
{
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}