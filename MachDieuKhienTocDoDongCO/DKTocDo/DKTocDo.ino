#include <Arduino.h>
#define ENCODER_PIN_A 25
#define MOTOR_IN1 26
#define MOTOR_IN2 27
#define MOTOR_PWM 14
#define POT_PIN 34

volatile long pulseCount = 0;

void IRAM_ATTR encoderISR() {
  pulseCount++;
}

void setup() {
  Serial.begin(115200);

  pinMode(ENCODER_PIN_A, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN_A), encoderISR, RISING);

  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_PWM, OUTPUT);

  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);

  pinMode(POT_PIN, INPUT);
}

void loop() {
  static long lastCount = 0;
  static unsigned long lastTime = 0;
  unsigned long currentTime = millis();
  int potValue = analogRead(POT_PIN);
  analogWrite(MOTOR_PWM , potValue);
  if (currentTime - lastTime >= 500) {
    long count = pulseCount - lastCount;
    float rpm = (count / 20.0) * (60000.0 / (currentTime - lastTime));

      Serial.print(" ADC |  ");
  Serial.println(potValue);
    Serial.print("Pulse in 500ms: ");
    Serial.print(count);
    Serial.print(" | RPM: ");
    Serial.println(rpm);
    lastCount = pulseCount;
    lastTime = currentTime;
  }
  delay(50);
}
