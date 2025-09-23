#include <Servo.h>

//define servos
Servo frontServo;
Servo rearServo;

//define pins
//tachometer signal
const byte dataPin = 2;  //Digital pin 2
//PWM pins
const int frontServoPin = 10;  //Digital pin 10
const int rearServoPin = 11;   //Digital pin 11

//init servo position
//s5 front is clockwise rear is anti-clockwise, s4 is opposite
int fPos = 68; //s5 closed
int rPos = 112; //s5 closed

//define engine parameters
const int number_Of_Cylinders = 4;  //2 rotor wankel engines fire like a 4 cylinder.
const int fires_Per_Rev = (number_Of_Cylinders / 2);

//RPM range and time intervals.
//minimum rpm interval. any "pulse" slower (greater, more time) than the interval is ignored.
const int min_Rpm = 250;                                                                           //120000 is 120ms or 250 RPM
const unsigned long minRpmInterval = (1 / (0.0166667 * min_Rpm * fires_Per_Rev)) * 1000 * 1000;
//open rpm
const int open_Rpm = 3750;                                                                         //8000 is 8ms or 3750 RPM
const unsigned long openRpmInterval = (1 / (0.0166667 * open_Rpm * fires_Per_Rev)) * 1000 * 1000;
//debounce variables, any "pulse" quicker (smaller, less time) than the debounce is ignored.
const int debounce_Rpm = 8000;                                                                     //3750 is 3.75ms or 8000 RPM
const unsigned long debounce = (1 / (0.0166667 * debounce_Rpm * fires_Per_Rev)) * 1000 * 1000;

//in milliseconds; how quick the loop updates the RPM triggers. 120ms is 250rpm; 60ms/500rpm; 42ms/700rpm
const unsigned int update_Interval = minRpmInterval / 1000;

volatile unsigned long rpm = 0;
volatile bool newPulse = false;
volatile unsigned long now;
volatile unsigned long pulseInterval = 0;
volatile unsigned long lastPulseTime;
volatile unsigned long currentRpm = 0;
volatile unsigned long lastRpm = 0;
volatile unsigned long hertz;


//functions
void rpmtrigger() {
  now = micros();
  pulseInterval = now - lastPulseTime;
  lastPulseTime = now;

  hertz = (1000000 / pulseInterval);
  newPulse = true;
}

void setup() {
  Serial.begin(9600);
  //Setup tachometer input pin
  pinMode(dataPin, INPUT_PULLUP);
  //when the signal is FALLING on the dataPin run the rpmtrigger function.
  attachInterrupt(digitalPinToInterrupt(dataPin), rpmtrigger, FALLING);

  //Setup Servos pin
  frontServo.attach(frontServoPin);
  rearServo.attach(rearServoPin);
  //set initial position
  frontServo.write(fPos); //start closed
  rearServo.write(rPos); //start closed
}

void loop() {
  if (newPulse) {
    newPulse = false;
    //Again, the intervals between pulses are smaller the higher the RPM so the logic here seems counter.
    //filter noise
    if (pulseInterval > debounce) {
      //if in rpm range do this...
      if (pulseInterval < minRpmInterval) {
        rpm = (hertz * 60) / fires_Per_Rev;
        //if above openRpmInterval open the ports...
        if (pulseInterval < openRpmInterval) {
          //front and rear rotate opposite directions
          if (fPos <= 180) {
            frontServo.write(fPos);  //
            fPos++;
          }
          if (rPos >= 0) {
            rearServo.write(rPos);
            rPos--;
          }
        }
        // ...else close the ports.
        else {
          if (fPos >= 90) {
            frontServo.write(fPos);
            fPos--;
          }
          if (rPos <= 90) {
            rearServo.write(rPos);
            rPos++;
          }
        }
      }
      //...else do that.
      else {
        rpm = 0;
      }

      //Serial outputs for troubleshooting
      Serial.print("RPM = ");
      Serial.print(rpm);
      Serial.print(" Hz = ");
      Serial.print(hertz);
      Serial.print(" Time = ");
      Serial.print(lastPulseTime);
      Serial.print(" Front Servo Position = ");
      Serial.print(fPos);
      Serial.print(" Rear Servo Position = ");
      Serial.print(rPos);
      Serial.println();
    }
  }
}