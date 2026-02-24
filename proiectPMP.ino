#define PIR_PIN 2
#define BUZZER_PIN 3
#define LED_RED 4
#define LED_GREEN 5
#define LED_BLUE 6
#define RELAY_PIN 7

#define ALARM_TIME 60000
#define WARNING_TIME 30000
#define ALARM_ENABLED true

bool doorLocked = true;
bool alarmActive = false;
bool alarmEnabled = ALARM_ENABLED;
unsigned long motionStartTime = 0;
bool motionDetected = false;
String command = "";
unsigned long lastBlinkTime = 0;
bool blinkState = false;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("SMART DOOR LOCK");
  Serial.println("Comenzi:  LOCK, UNLOCK, STATUS, ALARM_ON, ALARM_OFF, STOP");
  Serial.println("Calibrare senzor PIR (30 sec)...");
  
  // MOV - calibrare
  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_BLUE, HIGH);
  delay(30000);
  
  lockDoor();
  Serial.println("Sistem GATA!");
}

void loop() {
  readBluetoothCommand();
  
    if (alarmEnabled && !alarmActive && doorLocked) {
    checkPIRSensor();
  }
  
  if (!doorLocked) {
    motionDetected = false;
  }
  
  updateLED();
  
  if (alarmActive) {
    soundAlarm();
  }
}

void updateLED() {
  unsigned long currentTime = millis();
  
  if (alarmActive) {
    if (currentTime - lastBlinkTime >= 150) {
      lastBlinkTime = currentTime;
      blinkState = !blinkState;
      if (blinkState) {
        digitalWrite(LED_RED, HIGH);
        digitalWrite(LED_GREEN, LOW);
        digitalWrite(LED_BLUE, LOW);
      } else {
        digitalWrite(LED_RED, LOW);
        digitalWrite(LED_GREEN, LOW);
        digitalWrite(LED_BLUE, LOW);
      }
    }
    return;
  }
  
  if (motionDetected && doorLocked) {
    unsigned long elapsed = currentTime - motionStartTime;
    
    if (elapsed >= WARNING_TIME) {
      if (currentTime - lastBlinkTime >= 300) {
        lastBlinkTime = currentTime;
        blinkState = !blinkState;
        if (blinkState) {
          digitalWrite(LED_RED, HIGH);
          digitalWrite(LED_GREEN, HIGH);
          digitalWrite(LED_BLUE, LOW);
        } else {
          digitalWrite(LED_RED, LOW);
          digitalWrite(LED_GREEN, LOW);
          digitalWrite(LED_BLUE, LOW);
        }
      }
    }
    else {
      if (currentTime - lastBlinkTime >= 500) {
        lastBlinkTime = currentTime;
        blinkState = !blinkState;
        if (blinkState) {
          digitalWrite(LED_RED, LOW);
          digitalWrite(LED_GREEN, LOW);
          digitalWrite(LED_BLUE, HIGH);
        } else {
          digitalWrite(LED_RED, HIGH);
          digitalWrite(LED_GREEN, LOW);
          digitalWrite(LED_BLUE, LOW);
        }
      }
    }
    return;
  }
  
  if (doorLocked) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_BLUE, LOW);
  } else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_BLUE, LOW);
  }
}

void readBluetoothCommand() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (command.length() > 0) {
        processCommand(command);
        command = "";
      }
    } else {
      command += c;
    }
  }
}

void processCommand(String cmd) {
  cmd.toUpperCase();
  cmd.trim();
  if (cmd == "LOCK") {
    lockDoor();
    Serial.println("Usa BLOCATA!  Senzor PIR ACTIV.");
  } else if (cmd == "UNLOCK") {
    unlockDoor();
    Serial.println("Usa DEBLOCATA! Senzor PIR INACTIV.");
  } else if (cmd == "STATUS") {
    sendStatus();
  } else if (cmd == "ALARM_ON") {
    alarmEnabled = true;
    Serial.println("Alarma PIR ACTIVATA!");
  } else if (cmd == "ALARM_OFF") {
    alarmEnabled = false;
    alarmActive = false;
    motionDetected = false;
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("Alarma PIR DEZACTIVATA!");
  } else if (cmd == "STOP") {
    stopAlarm();
    Serial.println("Alarma OPRITA!");
  } else {
    Serial.println("Comanda necunoscuta:  " + cmd);
  }
}

void lockDoor() {
  doorLocked = true;
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(LED_RED, HIGH);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_BLUE, LOW);
}

void unlockDoor() {
  doorLocked = false;
  motionDetected = false;
  alarmActive = false;
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_BLUE, LOW);
}

void checkPIRSensor() {
  int pirState = digitalRead(PIR_PIN);
  if (pirState == HIGH) {
    if (!motionDetected) {
      motionDetected = true;
      motionStartTime = millis();
      Serial.println("Miscare detectata!");
    } else {
      if (millis() - motionStartTime >= ALARM_TIME) {
        if (! alarmActive) {
          alarmActive = true;
          Serial.println("ALARMA ACTIVATA!");
        }
      }
    }
  } else {
    if (motionDetected) {
      motionDetected = false;
      Serial.println("Miscare oprita - timer resetat");
    }
  }
}

void soundAlarm() {
  static unsigned long lastBuzzTime = 0;
  static bool buzzState = false;
  if (millis() - lastBuzzTime >= 200) {
    lastBuzzTime = millis();
    buzzState = !buzzState;
    digitalWrite(BUZZER_PIN, buzzState ?  HIGH : LOW);
  }
}

void stopAlarm() {
  alarmActive = false;
  motionDetected = false;
  digitalWrite(BUZZER_PIN, LOW);
}

void sendStatus() {
  Serial.println("=== STATUS ===");
  Serial.print("Usa:  ");
  Serial.println(doorLocked ? "BLOCATA" : "DEBLOCATA");
  Serial.print("PIR: ");
  if (! doorLocked) {
    Serial.println("INACTIV (usa deblocata)");
  } else {
    Serial.println(alarmEnabled ? "ACTIV" : "DEZACTIVAT");
  }
  Serial.print("Alarma: ");
  Serial.println(alarmActive ? "DA" : "NU");
  Serial.println("==============");
}