
void animationSurprise(Adafruit_SSD1306 &display) {
    display.clearDisplay();

    display.fillRoundRect(26, 14, 29, 32, 9, SSD1306_WHITE);
    display.fillRoundRect(74, 14, 29, 32, 9, SSD1306_WHITE);

    display.fillCircle(40, 30, 5, SSD1306_BLACK);
    display.fillCircle(88, 30, 5, SSD1306_BLACK);

    display.drawCircle(64, 52, 5, SSD1306_WHITE);

    display.display();
}
