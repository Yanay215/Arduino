// Подключение библиотек
#include <Servo.h>
#include <SevSeg.h>

// Объявление глобальных переменных
#define SERVO_PIN 9
#define TEMP_PIN A0
#define BUTTON_PIN 2

Servo servo;
SevSeg sevseg;

const float BETA = 3950; // Коэффициент Beta

const float min_temp = -24.0;
const float max_temp = 80.0;
const int min_angle = 0;
const int max_angle = 90;

int cur_angle = 0;

// Таймер для обновления данных (чтобы не опрашивать датчик слишком часто)
unsigned long lastUpdate = 0;
const unsigned long updateInterval = 100; // Обновляем данные каждые 100 мс

void setup() {
  Serial.begin(9600);
  servo.attach(SERVO_PIN);
  
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Настройка дисплея
  byte numDigits = 2;
  byte digitPins[] = {A1, A2}; // Пины управления разрядами
  // Пины сегментов: A, B, C, D, E, F, G
  byte segPins[] = {3, 4, 5, 6, 7, 8, 12}; 
  byte hardwareConfig = COMMON_ANODE;
  
  sevseg.begin(hardwareConfig, numDigits, digitPins, segPins);
}

// Функция преобразования аналогового сигнала в температуру
float getTemperature() {
  int analogValue = analogRead(TEMP_PIN);
  float celsius = 1 / (log(1 / (1023. / analogValue - 1)) / BETA + 1.0 / 298.15) - 273.15;
  return celsius;
}

void loop() {
  // Обновление дисплея
  sevseg.refreshDisplay();

  // Чтения датчиков и сервопривода (раз в 100 мс)
  if (millis() - lastUpdate >= updateInterval) {
    lastUpdate = millis();
    
    // Считываем кнопку
    // Если кнопка нажата (LOW при INPUT_PULLUP), сбрасываем в 0
    if (digitalRead(BUTTON_PIN) == LOW) {
      cur_angle = 0;
    } else {
      // Иначе читаем температуру
      float temp = getTemperature();
      
      // Ограничиваем температуру диапазоном задания
      temp = constrain(temp, min_temp, max_temp);
      
      // Преобразуем температуру в угол
      // Используем map для float или ручной расчет
      cur_angle = map((long)(temp * 100), (long)(min_temp * 100), (long)(max_temp * 100), min_angle, max_angle);
      
      // Дополнительная защита границ
      cur_angle = constrain(cur_angle, min_angle, max_angle);
    }

    // Двигаем сервопривод
    servo.write(cur_angle);
    
    // Выводим угол на экран
    sevseg.setNumber(cur_angle);
  }
}