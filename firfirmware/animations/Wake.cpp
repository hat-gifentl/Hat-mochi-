
void animationWake(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    float eased = progress * progress * (3.0f - 2.0f * progress);
    int eyeHeight = 3 + (int)(22.0f * eased);
    int eyeY = 18 + (25 - eyeHeight) / 2;

    display.fillRoundRect(28, eyeY, 25, eyeHeight, 6, SSD1306_WHITE);
    display.fillRoundRect(76, eyeY, 25, eyeHeight, 6, SSD1306_WHITE);

    if (eyeHeight > 8) {
        display.fillCircle(41, eyeY + eyeHeight / 2, 5, SSD1306_BLACK);
        display.fillCircle(89, eyeY + eyeHeight / 2, 5, SSD1306_BLACK);
    }

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);
    display.display();
}
