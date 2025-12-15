// Объявление номеров контактов
#define GREEN_LED_PIN 2
#define YELLOW_LED_PIN 3
#define RED_LED_PIN 4
#define TEMP_SENSOR A1

// Объявление глобальных переменных
const float normal_min = 10.0;
const float normal_max = 15.0;
const float warning_max = 20.0;
const float delta_celcius = 273.15; // перевод из Кельвинов в Цельсии
const float beta = 3950.0; // бета-коэффициент термистора

void setup() {
  // Инициализация вывода данных
  Serial.begin(9600);

  // Настройка светодиодов как выходы и их первоначальное выключение
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(YELLOW_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
}

void loop() {
  // Чтение аналогового сигнала с датчика
  int analogValue = analogRead(TEMP_SENSOR);
  
  // Преобразование в температуру (в градусах Цельсия)
  float temp = readTemperature(analogValue);
  
  // Печать температуры в консоль
  Serial.print("Температура: ");
  Serial.print(temp);
  Serial.println(" °C");
  
  // Контроль состояния башни
  controlTowerLight(temp);
  
  // Задержка
  delay(1000);
}

// Функция преобразования аналогового сигнала в температуру
float readTemperature(int analogValue) {
  float U = analogValue * (5.0 / 1023.0); // напряжение
  float R = 1.0 / ((5.0 / U) - 1); // сопротивление
  float steinhart = 1.0 / ((1.0 / beta ) * log(R) + (1.0 / 298.15)); // уравнение Стейнхарта
  float celcius = steinhart - delta_celcius; // преобразование в Цельсии
  return celcius;
}

// Функция контроля состояния световой башни в зависимости от температуры
void controlTowerLight(float temp) {
  // Сброс предыдущего измерения
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(YELLOW_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  // Задержка
  delay(1000);

  // Определение состояния по температуре
  if (temp >= normal_min && temp <= normal_max) {  
    digitalWrite(GREEN_LED_PIN, HIGH);
    Serial.println("Состояние: НОРМА");
  } else if (temp > normal_max && temp <= warning_max) {
    digitalWrite(YELLOW_LED_PIN, HIGH);
    Serial.println("Состояние: ПРЕДУПРЕЖДЕНИЕ");
  } else if (temp > warning_max) {
    digitalWrite(RED_LED_PIN, HIGH);
    Serial.println("Состояние: ТРЕВОГА");
  } else {
    Serial.println("Состояние: НЕ ОПРЕДЕЛЕНО. Значение ниже минимума");
    // Если значение не укладывается в заданные уставки
  }
}