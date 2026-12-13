// 3H Robot - In-Pipe Inspection Robot (Arduino Mega, on the robot)
// Drives 4 mecanum-wheel motors from an analog joystick via two L298N drivers,
// reads 4 HC-SR04 ultrasonic sensors and sends the distances to the Arduino Uno.
#include <SoftwareSerial.h>
SoftwareSerial serialUno(10, 11); // RX, TX
#define trig1 22
#define echo1 23
#define trig2 24
#define echo2 25
#define trig3 26
#define echo3 27
#define trig4 28
#define echo4 29
#define enA 6
#define in1 14
#define in2 15
#define enB 7
#define in3 16
#define in4 17
#define enAl 8
#define in1l 18
#define in2l 19
#define enBl 9
#define in3l 20
#define in4l 21
int motorSpeedA = 0;
int motorSpeedB = 0;
int motorSpeedAl = 0;
int motorSpeedBl = 0;
void setup() {
Serial.begin(9600);
serialUno.begin(9600);
pinMode(trig1, OUTPUT);
pinMode(echo1, INPUT);
pinMode(trig2, OUTPUT);
pinMode(echo2, INPUT);
pinMode(trig3, OUTPUT);
pinMode(echo3, INPUT);
pinMode(trig4, OUTPUT);
pinMode(echo4, INPUT);
pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enAl, OUTPUT);
  pinMode(enBl, OUTPUT);
  pinMode(in1l, OUTPUT);
  pinMode(in2l, OUTPUT);
  pinMode(in3l, OUTPUT);
  pinMode(in4l, OUTPUT);
}
void loop(){
  int xAxis = analogRead(A4); // Read Joysticks X-axis
  int yAxis = analogRead(A5); // Read Joysticks Y-axis
  // Y-axis used for forward and backward control
  if (yAxis < 470) {
    // Set Motor A backward
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    // Set Motor B backward
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    // Set Motor A backward
    digitalWrite(in1l, HIGH);
    digitalWrite(in2l, LOW);
    // Set Motor B backward
    digitalWrite(in3l, LOW);
    digitalWrite(in4l, HIGH);
    // Convert the declining Y-axis readings for going backward from 470 to 0 into 0 to 255 value for the PWM signal for increasing the motor speed
    motorSpeedA = map(yAxis, 470, 0, 0, 255);
    motorSpeedB = map(yAxis, 470, 0, 0, 255);
    motorSpeedAl = map(yAxis, 470, 0, 0, 255);
    motorSpeedBl = map(yAxis, 470, 0, 0, 255);
  }
  else if (yAxis > 550) {
    // Set Motor A forward
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    // Set Motor B forward
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    // Set Motor A forward
    digitalWrite(in1l, LOW);
    digitalWrite(in2l, HIGH);
    // Set Motor B forward
    digitalWrite(in3l, HIGH);
    digitalWrite(in4l, LOW);
    // Convert the increasing Y-axis readings for going forward from 550 to 1023 into 0 to 255 value for the PWM signal for increasing the motor speed
    motorSpeedA = map(yAxis, 550, 1023, 0, 255);
    motorSpeedB = map(yAxis, 550, 1023, 0, 255);
     motorSpeedAl = map(yAxis, 550, 1023, 0, 255);
    motorSpeedBl = map(yAxis, 550, 1023, 0, 255);
  }
  else {
    // Joystick centred: stop all four motors
    motorSpeedA = 0;
    motorSpeedB = 0;
    motorSpeedAl = 0;
    motorSpeedBl = 0;
  }
   analogWrite(enA, motorSpeedA); // Send PWM signal to motor A
  analogWrite(enB, motorSpeedB); // Send PWM signal to motor B
  analogWrite(enAl, motorSpeedAl); // Send PWM signal to motor A
  analogWrite(enBl, motorSpeedBl); // Send PWM signal to motor B
long duration1, duration2, duration3, duration4, distance1, distance2, distance3, distance4;
digitalWrite(trig1, LOW);
delayMicroseconds(2);
digitalWrite(trig1, HIGH);
delayMicroseconds(10);
digitalWrite(trig1, LOW);
duration1 = pulseIn(echo1, HIGH);
distance1 = duration1 / 58;
digitalWrite(trig2, LOW);
delayMicroseconds(2);
digitalWrite(trig2, HIGH);
delayMicroseconds(10);
digitalWrite(trig2, LOW);
duration2 = pulseIn(echo2, HIGH);
distance2 = duration2 / 58;
digitalWrite(trig3, LOW);
delayMicroseconds(2);
digitalWrite(trig3, HIGH);
delayMicroseconds(10);
digitalWrite(trig3, LOW);
duration3 = pulseIn(echo3, HIGH);
distance3 = duration3 / 58;
digitalWrite(trig4, LOW);
delayMicroseconds(2);
digitalWrite(trig4, HIGH);
delayMicroseconds(10);
digitalWrite(trig4, LOW);
duration4 = pulseIn(echo4, HIGH);
distance4 = duration4 / 58;
serialUno.print(distance1);
serialUno.print(",");
serialUno.print(distance2);
serialUno.print(",");
serialUno.print(distance3);
serialUno.print(",");
serialUno.println(distance4);
delay(100);
}
