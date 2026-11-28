#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_SDA 8
#define OLED_SCL 9
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C
#define OLED_RESET -1

Adafruit_SSD1306 display(
SCREEN_WIDTH,
SCREEN_HEIGHT,
&Wire,
OLED_RESET
);

enum FaceMode {
NORMAL, BLINK, SLOW_BLINK, SLEEP, WAKE,
LOOK_LEFT, LOOK_RIGHT, SURPRISE, HAPPY, SAD,
SCAN, DOUBLE_BLINK, WANDER, TIRED, FUNNY, SECRET
};

FaceMode mode = NORMAL;

unsigned long modeStarted = 0;
unsigned long modeLength = 2500;
unsigned long nextModeAt = 0;
unsigned long lastDrawAt = 0;

int lastMode = -1;
int gazeX = 0;
int gazeY = 0;

float clamp01(float x) {
if (x < 0.0f) return 0.0f;
if (x > 1.0f) return 1.0f;
return x;
}

float easeInOut(float x) {
x = clamp01(x);
return x * x * (3.0f - 2.0f * x);
}

void drawMouth(uint8_t kind) {
int cx = 64;
int y = 54;

switch (kind) {
case 1:
display.drawLine(55, y - 1, 59, y + 3, SSD1306_WHITE);
display.drawLine(59, y + 3, 64, y + 5, SSD1306_WHITE);
display.drawLine(64, y + 5, 69, y + 3, SSD1306_WHITE);
display.drawLine(69, y + 3, 73, y - 1, SSD1306_WHITE);
break;

case 2:  
  display.drawLine(56, y + 3, 60, y, SSD1306_WHITE);  
  display.drawLine(60, y, 68, y, SSD1306_WHITE);  
  display.drawLine(68, y, 72, y + 3, SSD1306_WHITE);  
  break;  

case 3:  
  display.drawCircle(cx, y, 3, SSD1306_WHITE);  
  break;  

case 4:  
  display.drawLine(59, y, 69, y, SSD1306_WHITE);  
  break;  

case 5:  
  display.drawCircle(cx, y, 2, SSD1306_WHITE);  
  display.drawPixel(cx + 5, y - 1, SSD1306_WHITE);  
  break;  

default:  
  display.drawLine(58, y, 70, y, SSD1306_WHITE);  
  break;

}
}

void drawFace(
int pupilX,
int pupilY,
int eyeH,
uint8_t mouth,
bool angryBrows,
bool sadBrows
) {
display.clearDisplay();

const int leftX = 18;
const int rightX = 79;
const int eyeW = 31;
const int centerY = 29;

eyeH = constrain(eyeH, 3, 29);
int eyeY = centerY - eyeH / 2;

display.fillRoundRect(
leftX, eyeY, eyeW, eyeH, 8, SSD1306_WHITE
);

display.fillRoundRect(
rightX, eyeY, eyeW, eyeH, 8, SSD1306_WHITE
);

if (eyeH >= 9) {
int py = constrain(
centerY + pupilY,
eyeY + 5,
eyeY + eyeH - 5
);

int px1 = constrain(  
  leftX + 15 + pupilX,  
  leftX + 6,  
  leftX + eyeW - 6  
);  

int px2 = constrain(  
  rightX + 15 + pupilX,  
  rightX + 6,  
  rightX + eyeW - 6  
);  

display.fillCircle(px1, py, 5, SSD1306_BLACK);  
display.fillCircle(px2, py, 5, SSD1306_BLACK);

}

if (angryBrows) {
display.drawLine(18, 10, 48, 16, SSD1306_WHITE);
display.drawLine(80, 16, 110, 10, SSD1306_WHITE);
}
else if (sadBrows) {
display.drawLine(18, 16, 48, 10, SSD1306_WHITE);
display.drawLine(80, 10, 110, 16, SSD1306_WHITE);
}

drawMouth(mouth);
display.display();
}

void showSleepFace() {
display.clearDisplay();

display.drawLine(23, 29, 46, 29, SSD1306_WHITE);
display.drawLine(82, 29, 105, 29, SSD1306_WHITE);

drawMouth(4);

display.setTextSize(1);
display.setTextColor(SSD1306_WHITE);
display.setCursor(94, 3);
display.print("zZ");

display.display();
}

unsigned long durationFor(FaceMode m) {
switch (m) {
case BLINK: return 380;
case SLOW_BLINK: return 1200;
case SLEEP: return random(4500, 7500);
case WAKE: return 1100;
case LOOK_LEFT:
case LOOK_RIGHT: return 1200;
case SURPRISE: return 900;
case HAPPY: return 1500;
case SAD: return 1800;
case SCAN: return 1300;
case DOUBLE_BLINK: return 950;
case WANDER: return 1900;
case TIRED: return 2200;
case FUNNY: return 1600;
case SECRET: return 2600;
default: return 2200;
}
}

void startMode(FaceMode m) {
mode = m;
modeStarted = millis();
modeLength = durationFor(m);
}

void startRandomMode() {
int pick;

if (random(0, 35) == 0) {
pick = SECRET;
} else {
pick = random(BLINK, SECRET);
}

if (pick == lastMode) {
pick = BLINK + ((pick - BLINK + 1) % (SECRET - BLINK));
}

lastMode = pick;
startMode((FaceMode)pick);
}

void renderMode(unsigned long now) {
float p = (float)(now - modeStarted) / (float)modeLength;
p = clamp01(p);

float e = easeInOut(p);

int px = 0;
int py = 0;
int eyeH = 24;

uint8_t mouth = 0;
bool angry = false;
bool sad = false;

switch (mode) {
case NORMAL:
px = gazeX;
py = gazeY;
break;

case BLINK:  
case SLOW_BLINK:  
  eyeH = 24 - (int)(21 * sin(p * 3.14159f));  
  break;  

case SLEEP:  
  showSleepFace();  
  return;  

case WAKE:  
  eyeH = 3 + (int)(21 * e);  
  break;  

case LOOK_LEFT:  
  px = -(int)(7 * sin(p * 3.14159f));  
  break;  

case LOOK_RIGHT:  
  px = (int)(7 * sin(p * 3.14159f));  
  break;  

case SURPRISE:  
  eyeH = 29;  
  mouth = 3;  
  break;  

case HAPPY:  
  eyeH = 19 + (int)(5 * sin(p * 6.28318f));  
  mouth = 1;  
  break;  

case SAD:  
  eyeH = 20;  
  py = 2;  
  mouth = 2;  
  sad = true;  
  break;  

case SCAN:  
  if (p < 0.5f) {  
    px = -(int)(8 * easeInOut(p * 2));  
  } else {  
    px = -8 + (int)(16 * easeInOut((p - 0.5f) * 2));  
  }  
  break;  

case DOUBLE_BLINK:  
  if (p < 0.25f) {  
    eyeH = 24 - (int)(21 * easeInOut(p / 0.25f));  
  }  
  else if (p < 0.45f) {  
    eyeH = 3 + (int)(21 * easeInOut((p - 0.25f) / 0.20f));  
  }  
  else if (p < 0.70f) {  
    eyeH = 24 - (int)(21 * easeInOut((p - 0.45f) / 0.25f));  
  }  
  else {  
    eyeH = 3 + (int)(21 * easeInOut((p - 0.70f) / 0.30f));  
  }  
  break;  

case WANDER:  
  px = (int)(7 * sin(p * 6.28318f));  
  py = (int)(3 * cos(p * 6.28318f));  
  break;  

case TIRED:  
  eyeH = 15;  
  mouth = 4;  
  break;  

case FUNNY:  
  px = (p < 0.5f) ? -7 : 7;  
  eyeH = 22;  
  mouth = 5;  
  break;  

case SECRET:  
  eyeH = 20;  
  px = (int)(3 * sin(p * 6.28318f));  
  mouth = 5;  
  break;

}

drawFace(px, py, eyeH, mouth, angry, sad);
}

void setup() {
randomSeed((uint32_t)micros());

Wire.begin(4, 5);
Wire.setClock(100000);

// Standard Adafruit SSD1306 begin() call
if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
while (true) {
delay(100);
}
}

display.clearDisplay();
display.display();

startMode(WAKE);
nextModeAt = millis() + 1200;
}

void loop() {
unsigned long now = millis();

if (now - lastDrawAt >= 30) {
lastDrawAt = now;
renderMode(now);
}

if (now - modeStarted >= modeLength) {
if (mode == SLEEP) {
startMode(WAKE);
nextModeAt = now + modeLength;
}
else if (mode == WAKE) {
startMode(NORMAL);
nextModeAt = now + random(1200, 3500);
}
else if (mode == NORMAL) {
if (now >= nextModeAt) {
gazeX = random(-5, 6);
gazeY = random(-2, 3);
startRandomMode();
}
}
else {
startMode(NORMAL);
nextModeAt = now + random(1200, 3500);
}
}
}
