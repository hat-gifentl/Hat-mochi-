
void animationSleep(Adafruit_SSD1306 &display) {
    display.clearDisplay();

    display.drawLine(28, 31, 53, 31, SSD1306_WHITE);
    display.drawLine(76, 31, 101, 31, SSD1306_WHITE);

    display.drawLine(49, 49, 79, 49, SSD1306_WHITE);

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(94, 5);
    display.print("zZ");

    display.display();
}
