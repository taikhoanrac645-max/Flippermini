#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// FLIPPER MINI ESP32-S3 N16R8
// TFT 1.8 - 128x160
// UI VERSION 1.1 (Anti-Flicker Optimized)

#define TFT_SCK  12
#define TFT_MOSI 11
#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8

#define KEY_UP    4
#define KEY_DOWN  5
#define KEY_OK    6
#define KEY_BACK  7

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

#define BLACK  0x0000
#define WHITE  0xFFFF
#define GREEN  0x07E0
#define CYAN   0x07FF
#define GRAY   0x8410
#define ORANGE 0xFD20
#define YELLOW 0xFFE0

const char* menu[] = {
  "WiFi",
  "Bluetooth",
  "Infrared",
  "NFC",
  "RFID",
  "GPIO",
  "MicroSD",
  "Settings",
  "About"
};

const int menuCount = 9;

int selected = 0;
int currentPage = 0;

// Hàm chống dội phím (Debounce)
bool buttonPressed(int pin) {
  if (digitalRead(pin) == LOW) {
    delay(30);
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW) {
        delay(1);
      }
      return true;
    }
  }
  return false;
}

// Vẽ thanh tiêu đề trên cùng
void header() {
  tft.fillRect(0, 0, 128, 23, BLACK);

  tft.setTextSize(1);
  tft.setTextColor(GREEN);
  tft.setCursor(4, 7);
  tft.print("FLIPPER MINI");

  tft.setTextColor(WHITE);
  tft.setCursor(103, 7);
  tft.print("S3");

  tft.drawFastHLine(0, 22, 128, GREEN);
}

// Hàm vẽ riêng lẻ 1 mục menu (giúp chống chớp màn hình)
void drawMenuItem(int index, bool isSelected) {
  int y = 43 + index * 12;

  if (isSelected) {
    tft.fillRoundRect(3, y, 122, 12, 2, GREEN);
    tft.setTextColor(BLACK);
    tft.setCursor(8, y + 2);
    tft.print("> ");
  } else {
    tft.fillRoundRect(3, y, 122, 12, 2, BLACK);
    tft.setTextColor(WHITE);
    tft.setCursor(8, y + 2);
    tft.print("  ");
  }

  tft.print(menu[index]);
}

// Vẽ toàn bộ màn hình Menu chính
void drawMenu() {
  tft.fillScreen(BLACK);
  header();

  tft.setTextColor(CYAN);
  tft.setCursor(5, 29);
  tft.print("APPLICATIONS");

  for (int i = 0; i < menuCount; i++) {
    drawMenuItem(i, i == selected);
  }

  tft.drawFastHLine(0, 153, 128, GREEN);
  tft.setTextColor(GRAY);
  tft.setCursor(4, 155);
  tft.print("UP/DOWN  OK");
}

// Vẽ màn hình chi tiết của từng mục
void drawPage() {
  tft.fillScreen(BLACK);
  header();

  tft.setTextColor(ORANGE);
  tft.setTextSize(1);
  tft.setCursor(5, 35);
  tft.print(menu[selected]);

  tft.drawRoundRect(4, 53, 120, 57, 4, GREEN);

  tft.setTextColor(WHITE);
  tft.setCursor(12, 65);
  tft.print("FLIPPER MINI");

  tft.setTextColor(YELLOW);
  tft.setCursor(12, 82);
  tft.print("MODULE STATUS");

  tft.setTextColor(GRAY);
  tft.setCursor(12, 96);
  tft.print("NOT CONFIGURED");

  tft.setCursor(5, 130);
  tft.setTextColor(CYAN);
  tft.print("DEMO INTERFACE");

  tft.drawFastHLine(0, 150, 128, GREEN);
  tft.setCursor(5, 153);
  tft.setTextColor(WHITE);
  tft.print("BACK: RETURN");
}

void setup() {
  Serial.begin(115200);

  pinMode(KEY_UP, INPUT_PULLUP);
  pinMode(KEY_DOWN, INPUT_PULLUP);
  pinMode(KEY_OK, INPUT_PULLUP);
  pinMode(KEY_BACK, INPUT_PULLUP);

  SPI.begin(TFT_SCK, -1, TFT_MOSI, TFT_CS);

  // Nếu màu bị sai (xanh thành đỏ), đổi INITR_BLACKTAB thành INITR_GREENTAB hoặc INITR_REDTAB
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(0);
  tft.fillScreen(BLACK);

  drawMenu();
}

void loop() {
  if (currentPage == 0) {
    if (buttonPressed(KEY_UP)) {
      int prev = selected;
      selected = (selected - 1 + menuCount) % menuCount;
      drawMenuItem(prev, false);
      drawMenuItem(selected, true);
    }

    if (buttonPressed(KEY_DOWN)) {
      int prev = selected;
      selected = (selected + 1) % menuCount;
      drawMenuItem(prev, false);
      drawMenuItem(selected, true);
    }

    if (buttonPressed(KEY_OK)) {
      currentPage = 1;
      drawPage();
    }
  } else {
    if (buttonPressed(KEY_BACK)) {
      currentPage = 0;
      drawMenu();
    }
  }

  delay(5);
}
