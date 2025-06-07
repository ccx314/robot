#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

#define I2C_SCL 12
#define I2C_SDA 13

#define SERVOMIN 100  // Minimum pulse length count
#define SERVOMID 306
#define SERVOMAX 512  // Maximum pulse length count
#define SERVO_FREQ 50 // Analog servos run at ~50 Hz
 
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

int a1 = 0;
int a2 = 1;
int a3 = 2;
int a4 = 3;
int a5 = 4;

int b2 = 3;
int b3 = 9;
int b4 = 18;
int b5 = 11;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Wire.begin(I2C_SDA, I2C_SCL);

  pwm.begin();
  pwm.setPWMFreq(SERVO_FREQ);
  pwm.setPWM(a1,0,SERVOMID);
  pwm.setPWM(a2,0,SERVOMID);
  pwm.setPWM(a3,0,SERVOMAX);
  pwm.setPWM(a4,0,SERVOMIN);
  pwm.setPWM(a5,0,SERVOMID);
}

void moveMotor(int controlIn, int motorOut)
{
  int pulse_wide, pulse_width, potVal;
  
  potVal = analogRead(controlIn);                                                   //Read value of Potentiometer
  
  if(motorOut == a2)
    pulse_wide = map(potVal, 3250, 600, SERVOMIN, SERVOMAX);
  if(motorOut == a3)
    pulse_wide = map(potVal, 600, 3250, SERVOMIN, SERVOMAX);
  if(motorOut == a4)
    pulse_wide = map(potVal, 700, 3250, SERVOMIN, SERVOMAX);
  if(motorOut == a5)
    pulse_wide = map(potVal, 600, 3250, SERVOMIN, SERVOMAX) - 6;

  if(pulse_wide > SERVOMAX) pulse_wide = SERVOMAX;
  if(pulse_wide < SERVOMIN) pulse_wide = SERVOMIN;
  pwm.setPWM(motorOut,0,pulse_wide);
  printf("the no.%d is %d and %d\n",motorOut+1,potVal,pulse_wide);
 
}

void loop() {
  // Sweep the servo back and forth
  moveMotor(b2,a2);
  moveMotor(b3,a3);
  moveMotor(b4,a4);
  //moveMotor(b5,a5);
  //delay(500);
}
