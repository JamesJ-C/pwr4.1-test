#include <Arduino.h>

const int charge_pin = 25;     // Connected to LT3750 CHARGE
const int done_pin = 26;       // Connected to LT3750 DONE (open-drain with pull-up)

const int kick_pin = 32;      
const int chip_pin = 33;


void setup() {
  Serial.begin(9600);

  pinMode(kick_pin, OUTPUT);             // Control pin for kick
  pinMode(chip_pin, OUTPUT);             // Control pin for chip

  pinMode(charge_pin, OUTPUT);           // Control pin for LT3750
  pinMode(done_pin, INPUT);              // Use external pull-up on DONE

  delay(5000);
}

bool charged = false;
bool charging = false;

bool kick_active = false;
bool chip_active = false;

void loop() {

  /** Comment everything else out after this as a sanity check **/
  //digitalWrite(charge_pin, HIGH);


  if(digitalRead(done_pin) == LOW && !charging) {
    digitalWrite(charge_pin, HIGH);
    Serial.println("Charging started");
    charging = true;
  }
  else if(digitalRead(done_pin) == HIGH && charging) {
    digitalWrite(charge_pin, LOW);
    Serial.println("Charging stopped");
    charging = false;
  }

  chicker();

}

void chicker(){

  if (kick_active && !charging){
    kick(100);
  }
  if (chip_active && !charging){
    chip(100);
  }
}

void kick(int duration) {

  charged = false;
  digitalWrite(kick_pin, HIGH);
  delay(duration);
  digitalWrite(kick_pin, LOW);

}

void chip(int duration) {

  charged = false;
  digitalWrite(chip_pin, HIGH);
  delay(duration);
  digitalWrite(chip_pin, LOW);

}