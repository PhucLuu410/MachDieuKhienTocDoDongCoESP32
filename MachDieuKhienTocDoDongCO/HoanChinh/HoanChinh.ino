#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h> // Khai bao thu vien

#define ENC_PIN_A    25
#define POT_PIN      34
#define MOTOR_IN1    26
#define MOTOR_IN2    27
#define MOTOR_PWM    14


#define BTN_STOP     32
#define BTN_FORWARD  33
#define BTN_REVERSE  35
#define BTN_CRUISE    4  //khai bao chan vi dieu khien

// OLED
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT   64 // Khai bao screen cua con Mna hinh
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // Khoi tao OLED

volatile unsigned long pulseCount = 0;
unsigned long currentTime = 0;
unsigned long lastTime = 0;
float speed = 0;

static const unsigned char forward_bmp[] PROGMEM = {
  0x00,0x10,0x00,0x18,0x00,0x1C,0x00,0x1E,
  0xFF,0xFF,0x00,0x1E,0x00,0x1C,0x00,0x18,
  0x00,0x10,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

static const unsigned char reverse_bmp[] PROGMEM = {
  0x00,0x00,0x00,0x10,0x00,0x18,0x00,0x1C,
  0xFF,0xFF,0x00,0x1C,0x00,0x18,0x00,0x10,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00
};

static const unsigned char stop_bmp[] PROGMEM = {
  0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xC0,0x03,
  0xC0,0x03,0xC0,0x03,0xC0,0x03,0xC0,0x03,
  0xC0,0x03,0xC0,0x03,0xC0,0x03,0xFF,0xFF,
  0xFF,0xFF,0x00,0x00,0x00,0x00,0x00,0x00
};

enum MotorState { STOPPED, FORWARD, REVERSE };
MotorState motorState = STOPPED;

bool cruiseEnabled = false;
float targetSpeed = 0.7;
int pwmValue = 0;

void IRAM_ATTR encoderISR() {
  pulseCount++;
}

void KhoiTaoManHinhHeThong() {
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed");
    while (1) delay(100);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Dieu Khien Dong Co");
  display.display();
  delay(1000);
  display.clearDisplay();
  display.display();
}

void KhoiTaoChanDieuKhien() {
  pinMode(ENC_PIN_A, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_PIN_A), encoderISR, RISING);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);
  pinMode(MOTOR_PWM, OUTPUT);
  pinMode(BTN_STOP,    INPUT_PULLUP);
  pinMode(BTN_FORWARD, INPUT_PULLUP);
  pinMode(BTN_REVERSE, INPUT_PULLUP);
  pinMode(BTN_CRUISE,  INPUT_PULLUP);
}

void setMotor(MotorState s, int pwm) {
  switch(s) {
    case FORWARD:
      digitalWrite(MOTOR_IN1, HIGH);
      digitalWrite(MOTOR_IN2, LOW);
      analogWrite(MOTOR_PWM, pwm);
      break;
    case REVERSE:
      digitalWrite(MOTOR_IN1, LOW);
      digitalWrite(MOTOR_IN2, HIGH);
      analogWrite(MOTOR_PWM, pwm);
      break;
    default:
      digitalWrite(MOTOR_IN1, LOW);
      digitalWrite(MOTOR_IN2, LOW);
      analogWrite(MOTOR_PWM, 0);
      break;
  }
}

void drawStateIcon(MotorState s, float value) {
  display.clearDisplay();
  int16_t x = (SCREEN_WIDTH - 16) / 2;
  int16_t y = 10;
  const unsigned char* bmp = nullptr;
  switch(s) {
    case FORWARD: bmp = forward_bmp; break;
    case REVERSE: bmp = reverse_bmp; break;
    case STOPPED: bmp = stop_bmp;    break;
  }
  display.drawBitmap(x, y, bmp, 16, 16, SSD1306_WHITE);
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.printf("Cruise: %s", cruiseEnabled ? "ON" : "OFF");
  display.setCursor(0, 35);
  display.printf("State: %s", s==FORWARD?"FWD": s==REVERSE?"REV":"STOP");
  display.setCursor(0, 50);
  display.printf("Speed: %.2f", value);
  display.setCursor(70, 50);
  display.printf("KM/H");
  display.display();
}

void setup() {
  Serial.begin(115200);
  KhoiTaoManHinhHeThong();
  KhoiTaoChanDieuKhien();
}

void loop() {
  if (digitalRead(BTN_STOP) == LOW) {
    motorState = STOPPED;
  } else if (digitalRead(BTN_FORWARD) == LOW) {
    motorState = FORWARD;
  } else if (digitalRead(BTN_REVERSE) == LOW) {
    motorState = REVERSE;
  }

  if (digitalRead(BTN_CRUISE) == LOW) {
    while(digitalRead(BTN_CRUISE) == LOW);
    cruiseEnabled = !cruiseEnabled;
  }

  currentTime = millis();
  
  if(currentTime - lastTime >= 1000) {
    speed = ((pulseCount * 0.2) / 20) * 3.6;
    pulseCount = 0;
    lastTime = currentTime;
  }
  if (cruiseEnabled && motorState != STOPPED) {
    float error = targetSpeed - speed;
    pwmValue += error * 6;
    pwmValue = constrain(pwmValue, 0, 255);
  } else {
    pwmValue = analogRead(POT_PIN) * 0.062;
  }

  setMotor(motorState, pwmValue);
  drawStateIcon(motorState , speed);

  delay(10);
}
