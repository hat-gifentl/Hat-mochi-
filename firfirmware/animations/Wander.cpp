
void animationWander(Adafruit_SSD1306 &display, float progress) {
    display.clearDisplay();

    progress = constrain(progress, 0.0f, 1.0f);

    float angle = progress * TWO_PI;

    int pupilX = 41 + (int)(5.0f * sin(angle));
    int pupilY = 31 + (int)(3.0f * cos(angle));

    display.fillRoundRect(28, 18, 25, 25, 8, SSD1306_WHITE);
    display.fillRoundRect(76, 18, 25, 25, 8, SSD1306_WHITE);

    display.fillCircle(pupilX, pupilY, 5, SSD1306_BLACK);
    display.fillCircle(pupilX + 48, pupilY, 5, SSD1306_BLACK);

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);
    display.display();
}
