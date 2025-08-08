#include <Arduino.h>

const int charge_button = 14;  // Active LOW push button
const int kick_button = 12;    // New: Kick button pin
const int chip_button = 13;    // New: Chip button pin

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

void loop() {

  if (!charged){

    if (digitalRead(done_pin) == LOW){
      digitalWrite(charge_pin, HIGH);
      Serial.println("charging");
    } else {
      digitalWrite(charge_pin, LOW);
      Serial.println("done charging");
    }

  } else {
    digitalWrite(charge_pin, LOW);
    Serial.println("done charging");
  }

  if (digitalRead(done_pin) == HIGH){
    charged = true;
    Serial.println("DONNNEEEE");
  }


}