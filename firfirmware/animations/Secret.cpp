
void animationSecret(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    int pupilX = 41 + (int)(3.0f * sin(progress * TWO_PI));
    int pupilY = 30 + (int)(2.0f * cos(progress * TWO_PI));

    display.fillRoundRect(28, 20, 25, 20, 7, SSD1306_WHITE);
    display.fillRoundRect(76, 20, 25, 20, 7, SSD1306_WHITE);

    display.fillCircle(pupilX, pupilY, 4, SSD1306_BLACK);
    display.fillCircle(pupilX + 48, pupilY, 4, SSD1306_BLACK);

    display.drawLine(56, 51, 61, 54, SSD1306_WHITE);
    display.drawLine(61, 54, 67, 54, SSD1306_WHITE);
    display.drawLine(67, 54, 72, 51, SSD1306_WHITE);

    display.display();
}
