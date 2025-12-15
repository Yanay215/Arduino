// Подключение библиотеки и объявление элемента SevSeg
#include <SevSeg.h>
SevSeg sevseg;

void setup() {
  byte numDigits = 1; // одноразрядный
  byte digitPins[] = {10}; // Пин для управления общим выводом
  byte segPins[] = {2, 3, 4, 5, 6, 7, 8, 9}; //Пины для управления A, B, C, D, E, F, G, DP
  
  sevseg.begin(COMMON_ANODE, numDigits, digitPins, segPins); // общий анод для 5V
}

void loop() {
  // обход цифр в цикле
  for (int i = 0; i < 10; ++i) {
    // Установка значения
    sevseg.setNumber(i);
    unsigned long startTime = millis();
    // если секунда прошла, меняем обновляем значение
    while (millis() - startTime < 1000) {
      sevseg.refreshDisplay();
    }
  }
}
