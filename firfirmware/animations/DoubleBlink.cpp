
void animationDoubleBlink(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    float h = 25.0f;

    if (progress < 0.25f) {
        h = 25.0f - 22.0f * progress * 4.0f;
    } else if (progress < 0.5f) {
        h = 3.0f + 22.0f * (progress - 0.25f) * 4.0f;
    } else if (progress < 0.75f) {
        h = 25.0f - 22.0f * (progress - 0.5f) * 4.0f;
    } else {
        h = 3.0f + 22.0f * (progress - 0.75f) * 4.0f;
    }

    int eyeHeight = (int)h;
    int eyeY = 18 + (25 - eyeHeight) / 2;

    display.fillRoundRect(28, eyeY, 25, eyeHeight, 5, SSD1306_WHITE);
    display.fillRoundRect(76, eyeY, 25, eyeHeight, 5, SSD1306_WHITE);

    if (eyeHeight > 8) {
        display.fillCircle(41, eyeY + eyeHeight / 2, 5, SSD1306_BLACK);
        display.fillCircle(89, eyeY + eyeHeight / 2, 5, SSD1306_BLACK);
    }

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);
    display.display();
}
