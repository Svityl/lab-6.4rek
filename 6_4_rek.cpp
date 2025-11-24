#include <iostream>
#include <iomanip>      // Для setw, setprecision, fixed
#include <cstdlib>      // Для rand(), srand()
#include <ctime>        // Для time()
#include <cmath>        // Для abs() (працює з double)
#include <algorithm>    // Для std::min, std::max, std::sort
#include <vector>       // Для зручності сортування
#include <functional>   // Для std::greater

using namespace std;

// === Допоміжні функції ===

/**
 * @brief Генерує випадкове дійсне число у діапазоні [min, max].
 */
double getRandomDouble(double min, double max) {
    double r = (double)rand() / (double)RAND_MAX; // 0.0 ... 1.0
    return min + r * (max - min);
}

/**
 * @brief Перевіряє, чи є ціла частина числа непарною.
 */
bool isOdd(double val) {
    // (int)-3.7 -> -3. -3 % 2 -> -1 (не 0), отже непарне.
    return static_cast<int>(val) % 2 != 0;
}

// === Основні функції (Рекурсивні) ===

/**
 * @brief Заповнює 'n' елементів масиву (рекурсивно).
 */
void fillArrayRecursive(double* arr, int n, double min, double max) {
    if (n <= 0) return; // Базовий випадок

    arr[n - 1] = getRandomDouble(min, max);
    fillArrayRecursive(arr, n - 1, min, max); // Рекурсивний крок
}

/**
 * @brief Виводить масив, починаючи з індексу 'i' (рекурсивно).
 */
void printArrayRecursive(const double* arr, int n, int i) {
    if (i == n) { // Базовий випадок
        cout << endl;
        return;
    }
    cout << fixed << setprecision(2) << setw(8) << arr[i];
    printArrayRecursive(arr, n, i + 1); // Рекурсивний крок
}

/**
 * @brief 1.1. Обчислює суму додатних елементів (рекурсивно).
 * (Обробляє n елементів, рухаючись з кінця)
 */
double sumPositiveRecursive(const double* arr, int n) {
    if (n <= 0) return 0.0; // Базовий випадок

    double currentVal = (arr[n - 1] > 0) ? arr[n - 1] : 0.0;
    return currentVal + sumPositiveRecursive(arr, n - 1);
}

/**
 * @brief 1.2. Рекурсивний помічник для findIdxMaxMod.
 */
int findIdxMaxModRecursiveHelper(const double* arr, int n, int i, int bestIdx) {
    if (i == n) return bestIdx; // Базовий випадок

    if (abs(arr[i]) > abs(arr[bestIdx])) {
        bestIdx = i;
    }
    return findIdxMaxModRecursiveHelper(arr, n, i + 1, bestIdx);
}

/**
 * @brief 1.2. Знаходить індекс максимального за модулем елемента (рекурсивно).
 */
int findIdxMaxModRecursive(const double* arr, int n) {
    if (n <= 0) return -1;
    // Починаємо пошук з індексу 0, вважаючи його найкращим
    return findIdxMaxModRecursiveHelper(arr, n, 0, 0);
}

/**
 * @brief 1.2. Рекурсивний помічник для findIdxMinMod.
 */
int findIdxMinModRecursiveHelper(const double* arr, int n, int i, int bestIdx) {
    if (i == n) return bestIdx; // Базовий випадок

    if (abs(arr[i]) < abs(arr[bestIdx])) {
        bestIdx = i;
    }
    return findIdxMinModRecursiveHelper(arr, n, i + 1, bestIdx);
}

/**
 * @brief 1.2. Знаходить індекс мінімального за модулем елемента (рекурсивно).
 */
int findIdxMinModRecursive(const double* arr, int n) {
    if (n <= 0) return -1;
    // Починаємо пошук з індексу 0, вважаючи його найкращим
    return findIdxMinModRecursiveHelper(arr, n, 0, 0);
}

/**
 * @brief 1.2. Обчислює добуток елементів (рекурсивно).
 * @param start Початковий індекс (включно).
 * @param end Кінцевий індекс (виключно).
 */
double productBetweenRecursive(const double* arr, int start, int end) {
    if (start >= end) { // Базовий випадок
        return 1.0;
    }
    return arr[start] * productBetweenRecursive(arr, start + 1, end);
}

// --- Рекурсивне сортування (Завдання 2) ---

/**
 * @brief 2. Рекурсивно збирає непарні елементи та їх індекси.
 */
void collectOddRecursive(double* arr, int n, int i,
    vector<double>& values, vector<int>& indices) {
    if (i == n) return; // Базовий випадок

    if (isOdd(arr[i])) {
        values.push_back(arr[i]);
        indices.push_back(i);
    }
    collectOddRecursive(arr, n, i + 1, values, indices);
}

/**
 * @brief 2. Рекурсивно повертає посортовані значення на їх місця.
 */
void replaceOddRecursive(double* arr, const vector<double>& values,
    const vector<int>& indices, int i) {
    if (i == (int)values.size()) return; // Базовий випадок

    int originalIndex = indices[i];
    arr[originalIndex] = values[i];

    replaceOddRecursive(arr, values, indices, i + 1);
}

/**
 * @brief 2. Головна функція для рекурсивного сортування.
 */
void sortOddDescendingRecursive(double* arr, int n) {
    vector<double> oddValues;
    vector<int> oddIndices;

    // 1. Рекурсивно збираємо
    collectOddRecursive(arr, n, 0, oddValues, oddIndices);

    if (oddValues.empty()) return;

    // 2. Сортуємо (допоміжний ітераційний крок)
    sort(oddValues.begin(), oddValues.end(), std::greater<double>());

    // 3. Рекурсивно повертаємо
    replaceOddRecursive(arr, oddValues, oddIndices, 0);
}

// === Головна функція ===

int main() {
    setlocale(LC_ALL, "Ukrainian");
    srand(static_cast<unsigned int>(time(NULL)));

    int n;
    cout << "Введіть кількість елементів (n): ";
    cin >> n;

    if (n <= 0) {
        cout << "Розмір має бути додатним." << endl;
        return 1;
    }

    // Створюємо динамічний масив
    double* arr = new double[n];

    cout << "--- Спосіб 2: Рекурсивний ---" << endl;

    // 1. Сформувати масив
    fillArrayRecursive(arr, n, -20.0, 20.0);

    // 2. Вивести його на екран
    cout << "Початковий масив:" << endl;
    printArrayRecursive(arr, n, 0); // Починаємо друк з 0

    // 3. Виконати обчислення (Завдання 1)

    // 1.1. Сума додатних
    double sumPos = sumPositiveRecursive(arr, n);

    // 1.2. Добуток між...
    int idxMaxMod = findIdxMaxModRecursive(arr, n);
    int idxMinMod = findIdxMinModRecursive(arr, n);

    // Визначаємо межі для рекурсивного добутку
    int start = min(idxMaxMod, idxMinMod) + 1;
    int end = max(idxMaxMod, idxMinMod);
    double product = productBetweenRecursive(arr, start, end);

    // 4. Вивести результати (Завдання 1)
    cout << "\n--- Результати обчислень ---" << endl;
    cout << "1.1. Сума додатних елементів: " << fixed << setprecision(2) << sumPos << endl;
    cout << "1.2. Індекс max за модулем: " << idxMaxMod << " (значення " << arr[idxMaxMod] << ")" << endl;
    cout << "1.2. Індекс min за модулем: " << idxMinMod << " (значення " << arr[idxMinMod] << ")" << endl;
    cout << "1.2. Добуток елементів між ними: " << fixed << setprecision(2) << product << endl;

    // 5. Виконати сортування (Завдання 2)
    sortOddDescendingRecursive(arr, n);

    // 6. Вивести модифікований масив
    cout << "\n--- Модифікований масив (Завдання 2) ---" << endl;
    cout << "Непарні елементи відсортовані за спаданням:" << endl;
    printArrayRecursive(arr, n, 0);

    // Очищуємо динамічну пам'ять
    delete[] arr;

    return 0;
}