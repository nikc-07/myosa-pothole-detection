#include <myosa.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

MYOSA myosa;           // The Platform (OLED, BLE, Buzzer)
Adafruit_MPU6050 mpu;  

float prevZ = 0.0;
const float POTHOLE_THRESHOLD = 3.0; // m/s²
const int SAMPLE_DELAY = 25;         // 50 Hz

void setup() {
  Serial.begin(115200);

  if (!myosa.begin()) {
    Serial.println("MYOSA Init Failed");
    while (1);
  }

 Serial.println("Initializing MPU6050...");
  if (!mpu.begin(0x69)) { 
    if (!mpu.begin(0x68)) { // Try alternate address if 0x69 fails
       Serial.println(" MPU6050 not found");
       while (1);
    }
  }
  Serial.println(" MPU6050 connected");

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
 myosa.display.clearDisplay();
  myosa.display.setTextSize(1);
  myosa.display.setTextColor(1); // WHITE
  myosa.display.setCursor(0, 20);
  myosa.display.println("System Starting...");
  myosa.display.display();
  
  // Initialize prevZ
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);
  prevZ = accel.acceleration.z;
  
  delay(1000);
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  float z = accel.acceleration.z;
  float dz = z - prevZ;

  if (abs(dz) > POTHOLE_THRESHOLD) 
  {
    Serial.println("POTHOLE DETECTED");

    // A. BUZZER ON
myosa.turnOnRelay();
    myosa.turnOnBuzzer(0); 

    myosa.display.clearDisplay();
    myosa.display.setTextSize(2); // Large text
    myosa.display.setCursor(10, 20);
    myosa.display.println("WARNING");
    myosa.display.setCursor(10, 45);
    myosa.display.println("POTHOLE");
    myosa.display.display();


    myosa.sendBleData();

 
    delay(500); 

    
    myosa.turnOffBuzzer(0);
    myosa.turnOffRelay();
  } 
  else 
  {

    myosa.display.clearDisplay();
    myosa.display.setTextSize(2);
    myosa.display.setCursor(10, 25);
    myosa.display.println("Road Okay");
    myosa.display.display(); myosa.sendBleData(); 
  }

  prevZ = z;
  delay(SAMPLE_DELAY);
}