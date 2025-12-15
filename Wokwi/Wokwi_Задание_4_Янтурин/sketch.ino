// Объявление массива
int numbers[10] = {10, 7, 0, 13, 1, 24, 17, 19, 44, 3};
int size = sizeof(numbers) / sizeof(numbers[0]); // расчет размера массива

void setup() {
  Serial.begin(9600);
  Serial.print("До сортировки: ");
  printArray(numbers, size);
  int iter_kol = 0;
  Serial.println("Пузырьковая сортировка: ");
  bubbleSort(numbers, size, iter_kol);
  Serial.print("После сортировки: ");
  printArray(numbers, size);
  Serial.print("Количество итераций: ");
  Serial.println(iter_kol);
}

void loop() {}

// Функция печати массива в консоль
void printArray(int* arr, int size) {
  for (int i = 0; i < size; ++i) {
    Serial.print(arr[i]);
    Serial.print(" ");
  }
  Serial.println();
}

// Функция пузырьковой сортировки
void bubbleSort(int* arr, int size, int& iter_kol) {
  for (int i = 0; i < size - 1; ++i) {
    bool swap = false;
    ++iter_kol; // один проход – одна итерация
    for (int j = 0; j < size - i - 1; ++j) {
      if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
        swap = true;
      }
    }
    // печатаем массив после каждой итерации
    Serial.print("После итерации ");
    Serial.print(iter_kol);
    Serial.print(": ");
    printArray(arr, size);
    if (!swap) { //если обменов не было – массив отсортирован
      break;
    }
  }
}