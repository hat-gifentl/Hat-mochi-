
void animationSad(Adafruit_SSD1306 &display) {
    display.clearDisplay();

    display.fillRoundRect(28, 18, 25, 25, 8, SSD1306_WHITE);
    display.fillRoundRect(76, 18, 25, 25, 8, SSD1306_WHITE);

    display.fillCircle(41, 34, 5, SSD1306_BLACK);
    display.fillCircle(89, 34, 5, SSD1306_BLACK);

    display.drawLine(49, 55, 56, 51, SSD1306_WHITE);
    display.drawLine(56, 51, 64, 50, SSD1306_WHITE);
    display.drawLine(64, 50, 72, 51, SSD1306_WHITE);
    display.drawLine(72, 51, 79, 55, SSD1306_WHITE);

    display.display();
}
