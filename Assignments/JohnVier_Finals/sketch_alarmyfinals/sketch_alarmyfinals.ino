
const int doorPin = 4;
const int piezoPin = 5;
const int ledPin = 6;
const int buttonPin = 7;

bool armed = false;
bool doorOpen = false;
bool alarmOn = false;

bool sirenHigh = false;
bool ledOn = false;
bool lastButtonState = HIGH;

unsigned long sirenTimer = 0;
unsigned long ledTimer = 0;


void setup() {

  Serial.begin(115200);

  pinMode(doorPin, INPUT_PULLUP);
  pinMode(piezoPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  digitalWrite(ledPin, LOW);

  doorOpen = digitalRead(doorPin) == HIGH;

  sendStatus();

}


void loop() {

  // Receive commands from P5
  if (Serial.available() > 0) {

    char command = Serial.read();

    // ARM
    if (command == 'A') {

      if (doorOpen == false) {

        armed = true;

        playArmSound();

      }

      sendStatus();

    }

    // DISARM
    else if (command == 'D') {

      armed = false;
      alarmOn = false;

      noTone(piezoPin);

      playDisarmSound();

      sendStatus();

    }

    // Request status
    else if (command == 'S') {

      sendStatus();

    }

  }


  checkDoor();

  updateSiren();

  updateLED();

  checkButton();

}


// CHECK THE DOOR
void checkDoor() {

  bool newDoorOpen = digitalRead(doorPin) == HIGH;

  if (newDoorOpen != doorOpen) {

    delay(25);

    newDoorOpen = digitalRead(doorPin) == HIGH;

    if (newDoorOpen != doorOpen) {

      doorOpen = newDoorOpen;

      // Door opened
      if (doorOpen == true && armed == true) {

        alarmOn = true;

        sirenHigh = false;

        tone(piezoPin, 3500);

        sirenTimer = millis();

        ledOn = true;

        digitalWrite(ledPin, HIGH);

        ledTimer = millis();

      }

      // Door closed
      else if (doorOpen == false) {

        alarmOn = false;

        noTone(piezoPin);

      }

      sendStatus();

    }

  }

}


// MAKE THE SIREN
void updateSiren() {

  if (alarmOn == true) {

    if (millis() - sirenTimer >= 250) {

      sirenTimer = millis();

      if (sirenHigh == false) {

        tone(piezoPin, 4500);

        sirenHigh = true;

      }

      else {

        tone(piezoPin, 3500);

        sirenHigh = false;

      }

    }

  }

}


void checkButton() {

  bool buttonState = digitalRead(buttonPin);

  // Detect a new button press
  if (buttonState == LOW && lastButtonState == HIGH) {

    delay(25);

    if (digitalRead(buttonPin) == LOW) {

      // If already armed, disarm
      if (armed == true) {

        armed = false;
        alarmOn = false;

        noTone(piezoPin);

        playDisarmSound();

      }

      // If disarmed, arm
      else if (doorOpen == false) {

        armed = true;

        playArmSound();

      }

      // Update P5 display
      sendStatus();

    }

  }

  lastButtonState = buttonState;

}


// CONTROL THE LED
void updateLED() {

  // Disarmed: LED off
  if (armed == false) {

    digitalWrite(ledPin, LOW);

    ledOn = false;

  }

  // Armed: LED stays on
  else if (alarmOn == false) {

    digitalWrite(ledPin, HIGH);

    ledOn = true;

  }

  // Alarm triggered: LED flashes
  else {

    if (millis() - ledTimer >= 150) {

      ledTimer = millis();

      ledOn = !ledOn;

      digitalWrite(ledPin, ledOn);

    }

  }

}


// ARMING SOUND
void playArmSound() {

  tone(piezoPin, 3500);

  delay(100);

  noTone(piezoPin);

  delay(60);

  tone(piezoPin, 4500);

  delay(140);

  noTone(piezoPin);

}


// DISARMING SOUND
void playDisarmSound() {

  tone(piezoPin, 4500);

  delay(140);

  noTone(piezoPin);

  delay(60);

  tone(piezoPin, 3500);

  delay(100);

  noTone(piezoPin);

}


// SEND STATUS TO P5
void sendStatus() {

  if (alarmOn == true) {

    Serial.print("TRIGGERED");

  }

  else if (armed == true) {

    Serial.print("ARMED");

  }

  else {

    Serial.print("DISARMED");

  }

  Serial.print(",");

  if (doorOpen == true) {

    Serial.println("OPEN");

  }

  else {

    Serial.println("CLOSED");

  }

}
