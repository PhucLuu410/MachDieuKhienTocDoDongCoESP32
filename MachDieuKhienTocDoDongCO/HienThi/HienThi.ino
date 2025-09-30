  #include <Wire.h>
  #include <Adafruit_GFX.h>
  #include <Adafruit_SSD1306.h>

// Kích thước màn hình
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Tạo object màn hình với I2C addr 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);

  // Khởi động màn hình
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Không tìm thấy OLED!"));
    while(1);
  }

  // Xóa màn hình
  display.clearDisplay();
  
  // Chỉnh font chữ
  display.setTextSize(1);      
  display.setTextColor(SSD1306_WHITE);  
  display.setCursor(0, 0);     

  // Hiện thông tin lên màn hình
  display.println("ESP32 OLED Test");
  display.display();
  delay(2000);
}

void loop() {
  // Xóa màn
  display.clearDisplay();

  // Set vị trí chữ
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("Hello from ESP32!");

  // Hiện giá trị millis()
  display.setCursor(0, 20);
  display.print("Millis: ");
  display.println(millis());

  // Hiện dữ liệu lên màn
  display.display();
  
  delay(500);
}
