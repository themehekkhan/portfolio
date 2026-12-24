
// NOTE: Most of the code was written by me, but some debugging was done with help 


// ULTRASONIC VARS ======================

// pins 
int trig = 9;   //sends pulses
int echo = 10;  //receives 

float normal_duration = 100.0; //TODO: FIND ms NEEDED TO TRAVEL ACROSS AND BACK FOR TRASH CAN 

unsigned long something_is_there = 0.0;
//ULTRASONIC VARS END ======================


//MOTOR VARS ========================

int pulse_pin = 2;
int dir_pin = 3;
int alarm_pin = 4;

const float GEAR_RATIO = 2.0;  //TODO: FIND ACTUAL GEAR RATIO

float rotations = 0.0;    //rotations of the gear attached to the screw, not of the motor
float length_left = 680.0; //in mm

//MOTOR VARS END =====================


String mode = "wait";



void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(pulse_pin, OUTPUT);
  pinMode(dir_pin, OUTPUT);
  pinMode(alarm_pin, INPUT);
}

void loop() {
  if (mode == "wait") 
  {
      long duration;

      send_trigger();

      //get distance in measurement of ms, timeout if nothing recieved in two seconds
      duration = pulseIn(echo, HIGH, 2000);

      if (duration == 0) {                                                      //timeout, shouldn't happen ever
        Serial.println("Something is wrong...I'm not detecting a thing!");
      }
      else if (duration < normal_duration - 10.0  && something_is_there == 0.0) {   //if the sensor detects something, mark now as when the sensor starting sensing something
        something_is_there = millis();
      }
      else if (duration > normal_duration - 10.0) {
        something_is_there = 0.0 ;
      }

      if (millis() - something_is_there > 5000) {
        mode = "crush";
        something_is_there = 0.0;
      }
  }

  else if (mode == "crush") 
  {
    digitalWrite(dir_pin, HIGH); // move mode to retract if motors turning the wrong way
    int pulses_per_burst = 2;

    for (int i=0; i < pulses_per_burst; i++) { //trigger rotation
      digitalWrite(pulse_pin, HIGH); 
      delay(10);
      digitalWrite(pulse_pin, LOW);
      delay(10);
    }

    rotations += .005 * pulses_per_burst * gear_ratio;
    length_left = 680.0 - (rotations * 4); // the lead of the screw is 4mm, so it moves 4mm for every rotation

    if (digitalRead(alarm_pin) == 1 || length_left <= 0) { // if done
      rotations = 0.0;
      length_left = 680.0 - length_left;
      mode = "retract";
    }

  }

  else if (mode == "retract") 
  {
    digitalWrite(dir_pin, LOW); // move to crush if motors turning the wrong way
    int pulses_per_burst = 2;

    for (int i=0; i < pulses_per_burst; i++) { //trigger rotation
      digitalWrite(pulse_pin, HIGH); 
      delay(10);
      digitalWrite(pulse_pin, LOW);
      delay(10);
    }


    float loop_rotated_amount = .005 * pulses_per_burst * gear_ratio;
    rotations += loop_rotated_amount;
    length_left -= loop_rotated_amount * 2;  // 2 is mm traveled vertically per rotation

    if (digitalRead(alarm_pin) == 1 || length_left <= 0) { // if done
      rotations = 0.0;
      length_left = 680.0;
      mode = "wait";
    }


  }

}




void send_trigger() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
}


