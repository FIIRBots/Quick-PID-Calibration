#include "MotorShield.h"
#include "DRI0040_Motor.h"
#include "QTRSensors.h"
#include "WebServerControl.h"

//Flags
#define DEBUG_FLAG false
#define CALIBRATION_FLAG false

bool robot_state = false;

#define MAXSPEED 90
int MAX_OUTPUT = 40;
#define SensorCount 8

//Motor Config
#define M1DIR  20
#define M1PWM  19
#define M2DIR  32
#define M2PWM  33
MotorShield motors(M1DIR, M1PWM, M2DIR, M2PWM);

//Sensor Config
QTRSensors qtr;
const uint8_t sensorPins[SensorCount] = {5, 8, 25, 26, 15, 12, 14, 13};
uint16_t sensorValues[SensorCount];

//PID values
double KP = 0.015;
double KD = 0.425;
double KI = 0.00005;

//Edge-Cases Values
int edge_case_1 = 20;
int edge_case_2 = 30;

unsigned long startTime = 0;
unsigned long accelerationTime = 2000; 

int baseSpeed = 0, setBaseSpeed = 40;
double line_position = 0;
double lastError = 0;
double integral = 0;
double error = 0, error1 = 0, error2 = 0, error3 = 0, error4 = 0, error5 = 0, error6 = 0;

double calculateError() {
  line_position = qtr.readLineBlack(sensorValues); // 0 (left) -> 7000 (right)
  error = 4000 - line_position;
  error6 = error5;
  error5 = error4;
  error4 = error3;
  error3 = error2;
  error2 = error1;
  error1 = error;
  return error;
}

//PID Function
double PID(int error) {
  integral = error6 + error5 + error4 + error3 + error2 + error1 + error;
  double derivative = error - lastError;
  lastError = error;
  double output = KP * error + KD * derivative + KI * integral;
  return output;
}

//Calibration Function
void calibrate() {
  Serial.println("-----Calibration has started-----");
  delay(1000);

  for (uint16_t i = 0; i < 400; i++) {
    qtr.calibrate();
    delay(10);
  }

  Serial.println("-----Calibration Completed-----");

  for (uint8_t i = 0; i < SensorCount; i++) {
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(": min=");
    Serial.print(qtr.calibrationOn.minimum[i]);
    Serial.print(" max=");
    Serial.println(qtr.calibrationOn.maximum[i]);
  }
  delay(1000);
}

//Debug Function
void debug() {
  while (true) {
    uint16_t position = qtr.readLineBlack(sensorValues);

    for (uint8_t i = 0; i < SensorCount; i++) {
      Serial.print(sensorValues[i]);
      Serial.print("\t");
    }

    Serial.print("Pos: ");
    Serial.println(position);
    delay(400);
  }
}

void setup() {
  Serial.begin(115200);
  
  setupWebServer();

  qtr.setTypeRC();
  qtr.setSensorPins(sensorPins, SensorCount);
  delay(500);

  motors.begin();

  for (int i = 0; i < SensorCount; i++) {
    pinMode(sensorPins[i], INPUT);
  }

  Serial.println("Robot ON");

  if (CALIBRATION_FLAG && Serial) {
    calibrate(); 
  } else {
    calibrate();
  }

  if (DEBUG_FLAG) {
    debug();
  }
}

void loop() {
  handleWebServer();

  if (startTime == 0 && robot_state) {
    startTime = millis();
  }

  unsigned long elapsedTime = millis() - startTime;

  if (elapsedTime <= accelerationTime) {
    baseSpeed = map(elapsedTime, 0, accelerationTime, 0, setBaseSpeed);
  }

  error = calculateError();
  
  if ((line_position > 1000 && line_position <= 2000) || (line_position >= 5000 && line_position < 6000)) {
    baseSpeed = 0.85 * setBaseSpeed;
  } else {
    baseSpeed = setBaseSpeed;
  }

  double correction = constrain(PID(error), -MAX_OUTPUT, MAX_OUTPUT);

  double left = baseSpeed - correction;
  double right = baseSpeed + correction;

  left = constrain(left, 0, MAXSPEED);
  right = constrain(right, 0, MAXSPEED);

  if (robot_state) {
    /*
    // Sharp left turn - progressive intensity
    if (line_position <= 1000) {
        // As line_position goes 1000→0, turn gets more aggressive
        int turnPower = map(line_position, 1000, 0, 40, 80); (40 = minpower 80 = maxpower)
        left = -turnPower;
        right = turnPower;
    } 
    // Sharp right turn - progressive intensity
    else if (line_position >= 6000) {
        // As line_position goes 6000→7000, turn gets more aggressive
        int turnPower = map(line_position, 6000, 7000, 40, 80);
        left = turnPower;
        right = -turnPower;
    }*/
    if (line_position <= 1000) { //1500 if robot reacts to late, 800 or smaller if robot reacts to early (left tight turn) (preferable for the motors values to be simetrical)
      left = -edge_case_1;
      right = edge_case_2;
    } 
    else if (line_position >= 6000) { //5500 if robot reacts to late, 6200 or higher if robot reacts to early (right tight turn) (preferable for the motors values to be simetrical)
      left = edge_case_2;
      right = -edge_case_1;
    }

    motors.setM1speed(left);
    motors.setM2speed(right);

    if (Serial) {
      Serial.print("Error: "); Serial.print(error);
      Serial.print("\tCorrection: "); Serial.print(correction);
      Serial.print("\tL: "); Serial.print(left);
      Serial.print("\tR: "); Serial.println(right);
    }    
    
  } else {

    motors.setM1speed(0);
    motors.setM2speed(0);
    startTime = 0;

  }

  delay(5);
}
