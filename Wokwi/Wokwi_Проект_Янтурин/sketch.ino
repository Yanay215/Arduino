// Подключение библиотек
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Настройка экрана
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BLOCK_SIZE 4 

// Поле 32x16
#define FIELD_WIDTH (SCREEN_WIDTH / BLOCK_SIZE)
#define FIELD_HEIGHT (SCREEN_HEIGHT / BLOCK_SIZE)

// Инициализация дисплея
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Инициализация пинов
const int PIN_UP = 2;
const int PIN_LEFT = 3;
const int PIN_RIGHT = 4;
const int PIN_DOWN = 5;

// Инициализация глобальных переменных
// Координаты змеи и ее длина
byte snakeX[50]; 
byte snakeY[50]; 
int snakeLength = 3;

byte foodX, foodY; // координаты еды
int dir = 1; // Направление: 0-Вверх, 1-Вправо, 2-Вниз, 3-Влево
bool gameOver = false;

// Таймер
unsigned long lastMoveTime = 0; // Время последнего движения
int gameSpeed = 500; // Скорость игры

void setup() {
  Serial.begin(9600);
  // Настройка кнопок
  pinMode(PIN_UP, INPUT_PULLUP);
  pinMode(PIN_DOWN, INPUT_PULLUP);
  pinMode(PIN_LEFT, INPUT_PULLUP);
  pinMode(PIN_RIGHT, INPUT_PULLUP);

  delay(100);

  // Старт дисплея
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 Alloc Failed"));
    for(;;);
  }

  display.clearDisplay();
  display.display();
  
  // Запуск игры
  resetGame();
}

void loop() {
  // Экран проигрыша
  if (gameOver) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(WHITE);
    display.setCursor(10, 20);
    display.println(F("GAME OVER"));
    display.setTextSize(1);
    display.setCursor(20, 45);
    display.println(F("Press Button"));
    display.display();

    // Ждем нажатия любой кнопки для рестарта
    if (digitalRead(PIN_UP) == LOW || digitalRead(PIN_DOWN) == LOW || 
        digitalRead(PIN_LEFT) == LOW || digitalRead(PIN_RIGHT) == LOW) {
      delay(200);
      resetGame();
    }
    return;
  }

  // Считывание кнопок
  if (digitalRead(PIN_UP) == LOW && dir != 2) dir = 0;
  else if (digitalRead(PIN_DOWN) == LOW && dir != 0) dir = 2;
  else if (digitalRead(PIN_LEFT) == LOW && dir != 1) dir = 3;
  else if (digitalRead(PIN_RIGHT) == LOW && dir != 3) dir = 1;

  // Движение змейки
  if (millis() - lastMoveTime > gameSpeed) {
    lastMoveTime = millis(); // Сбрасываем таймер

    // Движение хвоста
    for (int i = snakeLength - 1; i > 0; i--) {
      snakeX[i] = snakeX[i - 1];
      snakeY[i] = snakeY[i - 1];
    }

    // Движение головы
    if (dir == 0) snakeY[0]--;
    if (dir == 1) snakeX[0]++;
    if (dir == 2) snakeY[0]++;
    if (dir == 3) snakeX[0]--;

    // Столкновения
    // с границами
    if (snakeX[0] >= FIELD_WIDTH || snakeX[0] == 255 || 
        snakeY[0] >= FIELD_HEIGHT || snakeY[0] == 255) {
      gameOver = true;
    }

    // со своим телом
    for (int i = 1; i < snakeLength; i++) {
      if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
        gameOver = true;
      }
    }

    // Логика еды
    if (snakeX[0] == foodX && snakeY[0] == foodY) {
      snakeLength++;
      gameSpeed -= 10;
      if (snakeLength >= 50) snakeLength = 50; 
      spawnFood();
    }

    // Отрисовка
    display.clearDisplay();
    display.fillCircle(foodX * BLOCK_SIZE + 2, foodY * BLOCK_SIZE + 2, 2, WHITE);
    for (int i = 0; i < snakeLength; i++) {
      display.fillRect(snakeX[i] * BLOCK_SIZE, snakeY[i] * BLOCK_SIZE, BLOCK_SIZE - 1, BLOCK_SIZE - 1, WHITE);
    }
    display.display();
  }
}

// Функция старта игры
void resetGame() {
  snakeLength = 3;
  gameSpeed = 500;
  dir = 1; 
  snakeX[0] = 5; snakeY[0] = 5;
  snakeX[1] = 4; snakeY[1] = 5;
  snakeX[2] = 3; snakeY[2] = 5;
  spawnFood();
  gameOver = false;
  lastMoveTime = millis(); // Сброс времени при старте
}

// Функция случайного появления еды 
void spawnFood() {
  foodX = random(0, FIELD_WIDTH);
  foodY = random(0, FIELD_HEIGHT);
}