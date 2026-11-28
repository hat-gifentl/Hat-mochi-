
void animationBlink(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    if (progress < 0.0f) progress = 0.0f;
    if (progress > 1.0f) progress = 1.0f;

    float eyeHeight = 25.0f;

    if (progress < 0.5f) {
        eyeHeight = 25.0f - (progress * 2.0f * 22.0f);
    } else {
        eyeHeight = 3.0f + ((progress - 0.5f) * 2.0f * 22.0f);
    }

    int h = (int)eyeHeight;
    int y = 18 + (25 - h) / 2;

    display.fillRoundRect(28, y, 25, h, 5, SSD1306_WHITE);
    display.fillRoundRect(76, y, 25, h, 5, SSD1306_WHITE);

    if (h > 8) {
        display.fillCircle(41, y + h / 2, 5, SSD1306_BLACK);
        display.fillCircle(89, y + h / 2, 5, SSD1306_BLACK);
    }

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);

    display.display();
}
