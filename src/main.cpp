#include <Arduino.h>
#include "motor.h"


int ENCODER = 9;
const int BUTTON_PIN = 16;

Motor left_motor = {13,14,15};

int start_time = millis();
int encoder_count = 0;

//bool started = true;
bool previous_encoder_reading;
bool current_encoder_reading;
int revolution_times[1000];
int revolution_times_index = 0;

void reset(){
  start_time = millis();
  encoder_count = 0;
  previous_encoder_reading = digitalRead(ENCODER);
  current_encoder_reading = false;
  for (int i =0;i<sizeof(revolution_times)/sizeof(int);i++){
    revolution_times[i] = 0;
  }
  revolution_times_index = 0;
}

float wheel_diameter_metres = 0.2042035;

int NOT_STARTED = 3;
int RUNNING = 0;
int LOGGING = 1;
int DONE = 2;
int STATE = NOT_STARTED;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(2000);
  Serial.println("This is my first arduino program");
  setupMotor(&left_motor);
  pinMode(BUTTON_PIN,INPUT_PULLDOWN);
  pinMode(ENCODER,INPUT);
  brake(&left_motor); //Initialize with motor stopped
  analogWriteRange(100);
  //previous_encoder_reading = digitalRead(ENCODER);
  //forward(50);
  
}

float distance_travelled(){
  return ((float)encoder_count/31.0)*wheel_diameter_metres;
}

void transition_running_to_logging(){
   if (distance_travelled()>2.0){
        STATE = LOGGING;
        brake(&left_motor);
    }
}

void handle_encoder_change(){
  previous_encoder_reading = digitalRead(ENCODER);
        if(current_encoder_reading){
          encoder_count++;
          if (encoder_count%31 ==0){
            revolution_times[revolution_times_index]=millis();
            revolution_times_index++;
          }
        }
}

void update_encoder(){
  current_encoder_reading = digitalRead(ENCODER);
  if (current_encoder_reading!=previous_encoder_reading){
    handle_encoder_change();
  }
}

int previous_interval = millis();
void print_on_interval(){
  if(millis()-previous_interval>=500){
    previous_interval = millis();
    Serial.println(encoder_count);
  }
}

bool button_edge = false;
bool button_state = false;
int  debounce_start_time;
bool debouncing = false;

void debounce(){
  const bool button_value = digitalRead(BUTTON_PIN);
  if(!debouncing){
    if(button_value!=button_state){
      debounce_start_time = millis();
      debouncing = true;
    }
  }
  else if(millis()-debounce_start_time>5){
    if(button_value != button_state){
      button_state = !button_state;
      button_edge = true;

    }
    debouncing = false;
  }
}


void loop() {
  debounce();
  if(STATE == NOT_STARTED){
    if(button_edge && button_state==0){
      reset();
      button_edge = false;
      forward(&left_motor,50);
      STATE = RUNNING;
    }
  }
  if(STATE == RUNNING){
    transition_running_to_logging();
    update_encoder();
    //print_on_interval();
  }
  else if (STATE == LOGGING) {
    for (int i =1;i<sizeof(revolution_times)/sizeof(int);i++){
      if(!revolution_times[i]){
        break;
      }
      float seconds_between_revolutions = ((float)revolution_times[i]-(float)revolution_times[i-1])/1000.0;
      float speed = wheel_diameter_metres/seconds_between_revolutions;  //metres per second
      Serial.println(speed,6);
    }
    Serial.println(distance_travelled());
    STATE = NOT_STARTED;
  }
    

  
}


// #include <Arduino.h>

// const int EN=13;   //Half Bridge 1 Enable
// const int MC1=14;  //Motor Control 1
// const int MC2=15;  //Motor Control 2
// int ENCODER = 9;
// const int BUTTON_PIN = 16;

// void forward (int rate)
// {
//   digitalWrite(EN, LOW);
//   digitalWrite(MC1, HIGH);
//   digitalWrite(MC2, LOW);
//   analogWrite(EN, rate);
// }

// //Motor goes backward at given rate (from 0-255)
// void reverse (int rate)
// {
//   digitalWrite(EN, LOW);
//   digitalWrite(MC1, LOW);
//   digitalWrite(MC2, HIGH);
//   analogWrite(EN, rate);
// }

// //Stops motor
// void brake ()
// {
//   digitalWrite(EN, LOW);
//   digitalWrite(MC1, LOW);
//   digitalWrite(MC2, LOW);
//   digitalWrite(EN, HIGH);
// }

// int start_time = millis();
// int encoder_count = 0;

// //bool started = true;
// bool previous_encoder_reading;
// bool current_encoder_reading;
// int revolution_times[1000];
// int revolution_times_index = 0;

// void reset(){
//   start_time = millis();
//   encoder_count = 0;
//   previous_encoder_reading = digitalRead(ENCODER);
//   current_encoder_reading = false;
//   for (int i =0;i<sizeof(revolution_times)/sizeof(int);i++){
//     revolution_times[i] = 0;
//   }
//   revolution_times_index = 0;
// }

// float wheel_diameter_metres = 0.2042035;

// int NOT_STARTED = 3;
// int RUNNING = 0;
// int LOGGING = 1;
// int DONE = 2;
// int STATE = NOT_STARTED;

// void setup() {
//   // put your setup code here, to run once:
//   Serial.begin(115200);
//   delay(2000);
//   Serial.println("This is my first arduino program");
//   pinMode(EN, OUTPUT);
//   pinMode(MC1, OUTPUT);
//   pinMode(MC2, OUTPUT);
//   pinMode(BUTTON_PIN,INPUT_PULLDOWN);
//   pinMode(ENCODER,INPUT);
//   brake(); //Initialize with motor stopped
//   analogWriteRange(100);
//   //previous_encoder_reading = digitalRead(ENCODER);
//   //forward(50);
  
// }

// float distance_travelled(){
//   return ((float)encoder_count/31.0)*wheel_diameter_metres;
// }

// void transition_running_to_logging(){
//    if (distance_travelled()>2.0){
//         STATE = LOGGING;
//         brake();
//     }
// }

// void handle_encoder_change(){
//   previous_encoder_reading = digitalRead(ENCODER);
//         if(current_encoder_reading){
//           encoder_count++;
//           if (encoder_count%31 ==0){
//             revolution_times[revolution_times_index]=millis();
//             revolution_times_index++;
//           }
//         }
// }

// void update_encoder(){
//   current_encoder_reading = digitalRead(ENCODER);
//   if (current_encoder_reading!=previous_encoder_reading){
//     handle_encoder_change();
//   }
// }

// int previous_interval = millis();
// void print_on_interval(){
//   if(millis()-previous_interval>=500){
//     previous_interval = millis();
//     Serial.println(encoder_count);
//   }
// }

// bool button_edge = false;
// bool button_state = false;
// int  debounce_start_time;
// bool debouncing = false;

// void debounce(){
//   const bool button_value = digitalRead(BUTTON_PIN);
//   if(!debouncing){
//     if(button_value!=button_state){
//       debounce_start_time = millis();
//       debouncing = true;
//     }
//   }
//   else if(millis()-debounce_start_time>5){
//     if(button_value != button_state){
//       button_state = !button_state;
//       button_edge = true;

//     }
//     debouncing = false;
//   }
// }


// void loop() {
//   debounce();
//   if(STATE == NOT_STARTED){
//     if(button_edge && button_state==0){
//       reset();
//       button_edge = false;
//       forward(50);
//       STATE = RUNNING;
//     }
//   }
//   if(STATE == RUNNING){
//     transition_running_to_logging();
//     update_encoder();
//     //print_on_interval();
//   }
//   else if (STATE == LOGGING) {
//     for (int i =1;i<sizeof(revolution_times)/sizeof(int);i++){
//       if(!revolution_times[i]){
//         break;
//       }
//       float seconds_between_revolutions = ((float)revolution_times[i]-(float)revolution_times[i-1])/1000.0;
//       float speed = wheel_diameter_metres/seconds_between_revolutions;  //metres per second
//       Serial.println(speed,6);
//     }
//     Serial.println(distance_travelled());
//     STATE = NOT_STARTED;
//   }
    

  
// }