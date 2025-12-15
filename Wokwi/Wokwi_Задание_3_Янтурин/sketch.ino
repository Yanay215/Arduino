// Объявление массива
int numbers[10] = {10, 7, 0, 13, 1, 24, 17, 19, 44, 3};

void setup() {
  Serial.begin(9600);
  int size = sizeof(numbers) / sizeof(numbers[0]); // расчет размера массива
  Serial.print("Массив: ");
  for (int i = 0; i < size; ++i) {
    Serial.print(numbers[i]);
    Serial.print(" ");
  }
  Serial.println();
  Serial.print("Минимальное значение массива: ");
  Serial.println(fMin(numbers, size));
  Serial.print("Максимальное значение массива: ");
  Serial.println(fMax(numbers, size));
  Serial.print("Среднее арифметическое массива: ");
  Serial.println(fAvg(numbers, size));
}

// Печать массива, а также все функции представляют собой полный перебор элементов массива 

void loop() {}

// Функция для нахождения минимума
int fMin(int* numbers, int size) {
  int minVal = 10e6;
  for (int i = 0; i < size; ++i) {
    if (numbers[i] < minVal) {
      minVal = numbers[i];
    }
  }
  return minVal;
}

// Функция для нахождения максимума
int fMax(int* numbers, int size) {
  int maxVal = -10e6;
  for (int i = 0; i < size; ++i) {
    if (numbers[i] > maxVal) {
      maxVal = numbers[i];
    }
  }
  return maxVal;
}

// Функция для нахождения среднего арифметического
float fAvg(int* numbers, int size) {
  float sum = 0;
  for (int i = 0; i < size; ++i) {
    sum += numbers[i];
  }
  float avg = sum / size;
  return avg;
}