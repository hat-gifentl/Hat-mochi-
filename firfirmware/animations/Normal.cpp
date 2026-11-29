
void animationNormal(Adafruit_SSD1306 &display) {
    display.clearDisplay();

    int eyeY = 18;
    int eyeHeight = 25;
    int leftEyeX = 28;
    int rightEyeX = 76;

    display.fillRoundRect(leftEyeX, eyeY, 25, eyeHeight, 8, SSD1306_WHITE);
    display.fillRoundRect(rightEyeX, eyeY, 25, eyeHeight, 8, SSD1306_WHITE);

    display.fillCircle(leftEyeX + 13, eyeY + 13, 5, SSD1306_BLACK);
    display.fillCircle(rightEyeX + 13, eyeY + 13, 5, SSD1306_BLACK);

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);

    display.display();
}
