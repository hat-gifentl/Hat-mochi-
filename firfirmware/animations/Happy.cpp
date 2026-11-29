
void animationHappy(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    int eyeHeight = 22 + (int)(3.0f * sin(progress * TWO_PI));

    int eyeY = 18 + (25 - eyeHeight) / 2;

    display.fillRoundRect(28, eyeY, 25, eyeHeight, 8, SSD1306_WHITE);
    display.fillRoundRect(76, eyeY, 25, eyeHeight, 8, SSD1306_WHITE);

    display.fillCircle(41, eyeY + eyeHeight / 2, 5, SSD1306_BLACK);
    display.fillCircle(89, eyeY + eyeHeight / 2, 5, SSD1306_BLACK);

    display.drawLine(49, 48, 56, 53, SSD1306_WHITE);
    display.drawLine(56, 53, 64, 55, SSD1306_WHITE);
    display.drawLine(64, 55, 72, 53, SSD1306_WHITE);
    display.drawLine(72, 53, 79, 48, SSD1306_WHITE);

    display.display();
}
