
void animationTired(Adafruit_SSD1306 &display) {
    display.clearDisplay();

    display.fillRoundRect(28, 23, 25, 15, 5, SSD1306_WHITE);
    display.fillRoundRect(76, 23, 25, 15, 5, SSD1306_WHITE);

    display.fillCircle(41, 31, 4, SSD1306_BLACK);
    display.fillCircle(89, 31, 4, SSD1306_BLACK);

    display.drawLine(49, 51, 79, 51, SSD1306_WHITE);

    display.display();
}
