#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

void setup(){
  Serial.begin(600);
  Wire.begin();
  mpu.initialize();

  if (mpu.testConnection()){
    Serial.println("MPU6050 connected successfully");
  }
  else{
    Serial.println("MPU6050 connected successfully");
    while(1);
  }
}

void loop(){
  int16_t ax, ay, az, gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);


  float ax_g = ax / 16384.0;
  float ay_g = ay / 16384.0;
  float az_g = az / 16384.0;

  float gx_dps = gx / 131.0;
  float gy_dps = gy / 131.0;
  float gz_dps = gz / 131.0;


  float pitch = atan2(ax_g, sqrt(ay_g * ay_g + az_g * az_g)) * 180 / PI;
  float roll = atan2(ay_g, sqrt(ax_g * ax_g + az_g * az_g)) * 180 / PI;


  Serial.print("ax = "); Serial.print(ax_g); Serial.print(",");
  Serial.print("ay = "); Serial.print(ay_g); Serial.print(",");
  Serial.print("az = "); Serial.print(az_g); Serial.println(",");


  Serial.print("Accel (g): X="); Serial.print(ax_g, 2);
  Serial.print(" Y="); Serial.print(ay_g, 2);
  Serial.print(" Z="); Serial.print(az_g, 2);

  Serial.print(" | Gyro (/s): X="); Serial.print(gx_dps, 2);
  Serial.print(" Y="); Serial.print(gy_dps, 2);
  Serial.print(" Z="); Serial.print(az_g, 2);

  Serial.print(" | Pitch: "); Serial.print(pitch, 2);
  Serial.print(" | Roll: "); Serial.println(roll, 2);

  delay(1000);
}
