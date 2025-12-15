// Объявление номеров контактов
#define GREEN_LED_PIN 2
#define RED_LED_PIN 4
#define SWITCH_1_PIN 7
#define SWITCH_2_PIN 8
#define SWITCH_3_PIN 12

// Объявление глобальных переменных состояния переключателей
bool switch1State = false;
bool switch2State = false;
bool switch3State = false;

void setup() {
  // Настройка светодиодов как выходы
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  // Настройка переключателей как входы
  pinMode(SWITCH_1_PIN, INPUT_PULLUP);
  pinMode(SWITCH_2_PIN, INPUT_PULLUP);
  pinMode(SWITCH_3_PIN, INPUT_PULLUP);

  // Первоначальное значение "выключено" светодиодов
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  // Задержка для стабилизации системы
  delay(50);
}

void loop() {
  // Чтение значений переключателей: инвертировано из-за использования INPUT_PULLUP
  switch1State = !digitalRead(SWITCH_1_PIN);
  switch2State = !digitalRead(SWITCH_2_PIN);
  switch3State = !digitalRead(SWITCH_3_PIN);

  // Если работа светодиодов разрешена, проверяем другие переключатели
  if (switch1State) {
    // Если включен второй переключатель, включаем зеленый светодиод, иначе – выключаем
    if (switch2State) {
      digitalWrite(GREEN_LED_PIN, HIGH);
    } else {
      digitalWrite(GREEN_LED_PIN, LOW);
    }

    // Если включен третий переключатель, включаем красный светодиод, иначе – выключаем
    if (switch3State) {
      digitalWrite(RED_LED_PIN, HIGH);
    } else {
      digitalWrite(RED_LED_PIN, LOW);
    }
    // Если работа светодиодов запрещена, выключаем оба светодиода
  } else {
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, LOW);
  }

  // Задержка для стабилизации системы
  delay(100);
}
