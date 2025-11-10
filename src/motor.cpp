#include <Arduino.h>
#include "motor.h"


void forward (Motor *motor, int rate)
{
  digitalWrite(motor->EN, LOW);
  digitalWrite(motor->MC1, HIGH);
  digitalWrite(motor->MC2, LOW);
  analogWrite(motor->EN, rate);
}

//Motor goes backward at given rate (from 0-255)
void reverse (Motor *motor, int rate)
{
  digitalWrite(motor->EN, LOW);
  digitalWrite(motor->MC1, LOW);
  digitalWrite(motor->MC2, HIGH);
  analogWrite(motor->EN, rate);
}

//Stops motor
void brake (Motor *motor)
{
  digitalWrite(motor->EN, LOW);
  digitalWrite(motor->MC1, LOW);
  digitalWrite(motor->MC2, LOW);
  digitalWrite(motor->EN, HIGH);
}

void setupMotor(Motor *motor){
  pinMode(motor->EN, OUTPUT);
  pinMode(motor->MC1, OUTPUT);
  pinMode(motor->MC2, OUTPUT);
}