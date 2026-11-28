
void animationFunny(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    int leftX = 41 + (int)(5.0f * sin(progress * TWO_PI));
    int rightX = 89 - (int)(5.0f * sin(progress * TWO_PI));

    display.fillRoundRect(28, 18, 25, 25, 8, SSD1306_WHITE);
    display.fillRoundRect(76, 18, 25, 25, 8, SSD1306_WHITE);

    display.fillCircle(leftX, 31, 5, SSD1306_BLACK);
    display.fillCircle(rightX, 31, 5, SSD1306_BLACK);

    display.drawCircle(64, 51, 5, SSD1306_WHITE);

    display.display();
}
