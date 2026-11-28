
void animationLookRight(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    int pupilX = 41 + (int)(6.0f * sin(progress * PI));

    display.fillRoundRect(28, 18, 25, 25, 8, SSD1306_WHITE);
    display.fillRoundRect(76, 18, 25, 25, 8, SSD1306_WHITE);

    display.fillCircle(pupilX, 31, 5, SSD1306_BLACK);
    display.fillCircle(pupilX + 48, 31, 5, SSD1306_BLACK);

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);
    display.display();
}
