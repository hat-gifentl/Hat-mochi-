
void animationScan(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    float x;

    if (progress < 0.5f) {
        float p = progress * 2.0f;
        p = p * p * (3.0f - 2.0f * p);
        x = 35.0f + 12.0f * p;
    } else {
        float p = (progress - 0.5f) * 2.0f;
        p = p * p * (3.0f - 2.0f * p);
        x = 47.0f - 12.0f * p;
    }

    display.fillRoundRect(28, 18, 25, 25, 8, SSD1306_WHITE);
    display.fillRoundRect(76, 18, 25, 25, 8, SSD1306_WHITE);

    display.fillCircle((int)x, 31, 5, SSD1306_BLACK);
    display.fillCircle((int)x + 48, 31, 5, SSD1306_BLACK);

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);
    display.display();
}
