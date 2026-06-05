#include "Encoder.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Функция для проверки, является ли строка бинарной
bool isBinaryString(const string& str) {
    for (char c : str) {
        if (c != '0' && c != '1') {
            return false;
        }
    }
    return true;
}

// Функция для преобразования строки в бинарный вид (для тестирования)
string stringToBinary(const string& text) {
    string binary = "";
    for (char c : text) {
        for (int i = 7; i >= 0; i--) {
            binary += ((c >> i) & 1) ? '1' : '0';
        }
    }
    return binary;
}

int main() {
    setlocale(LC_ALL, "Russian");

    while (true) {
        cout << "\nВыберите алгоритм:" << endl;
        cout << "1. Алгоритм Хаффмана" << endl;
        cout << "2. Алгоритм Фано" << endl;
        cout << "3. Алгоритм Шеннона" << endl;
        cout << "4. Алгоритм Хэмминга (помехоустойчивое кодирование)" << endl;
        cout << "5. Выход" << endl;
        cout << "Ваш выбор: ";

        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 5) {
            cout << "До свидания!" << endl;
            break;
        }

        switch (choice) {
            case 1:
            case 2:
            case 3: {
                cout << "\nВведите фразу (можно только английские слова): ";
                string phrase;
                getline(cin, phrase);

                if (phrase.empty()) {
                    cout << "Ошибка: фраза не может быть пустой!" << endl;
                    break;
                }

                Encoder encoder(phrase);
                string algoName;

                switch (choice) {
                    case 1:
                        encoder.huffman();
                        algoName = "Хаффмана";
                        break;
                    case 2:
                        encoder.fano();
                        algoName = "Фано";
                        break;
                    case 3:
                        encoder.shannon();
                        algoName = "Шеннона";
                        break;
                }

                encoder.printCodingScheme(algoName);
                break;
            }

            case 4: {
                cout << "\nВведите бинарный код (не менее 30 символов, только 0 и 1):" << endl;
                string binaryData;
                getline(cin, binaryData);

                // Удаляем пробелы
                binaryData.erase(remove(binaryData.begin(), binaryData.end(), ' '), binaryData.end());

                // Проверка на бинарность
                if (!isBinaryString(binaryData)) {
                    cout << "Ошибка: строка должна содержать только 0 и 1!" << endl;
                    break;
                }

                if (binaryData.length() < 30) {
                    cout << "Ошибка: длина кода должна быть не менее 30 символов!" << endl;
                    cout << "Текущая длина: " << binaryData.length() << endl;
                    break;
                }

                cout << "Алгоритм Хэмминга" << endl;
                cout << "Исходные данные (информационные биты):" << endl;
                cout << binaryData << endl;
                cout << "Длина: " << binaryData.length() << " бит" << endl;

                string encoded = Encoder::hammingEncode(binaryData);
                if (!encoded.empty()) {
                    cout << "\nКод Хэмминга (с контрольными разрядами):" << endl;

                    // Красиво выводим, выделяя контрольные биты
                    for (size_t i = 0; i < encoded.length(); i++) {
                        // Проверяем, является ли позиция степенью двойки
                        bool isParity = ((i + 1) & (i)) == 0;
                        if (isParity) {
                            cout << "\033[1;33m" << encoded[i] << "\033[0m"; // Желтый цвет для контрольных
                        } else {
                            cout << encoded[i];
                        }
                    }
                    cout << endl;
                    cout << "Длина: " << encoded.length() << " бит" << endl;
                    cout << "Добавлено контрольных битов: " << encoded.length() - binaryData.length() << endl;

                    // Демонстрация обнаружения и исправления ошибки
                    cout << "\n--- Демонстрация помехоустойчивости ---" << endl;
                    string corrupted = encoded;
                    int errorPos = 3; // Вносим ошибку в 3-й бит
                    corrupted[errorPos] = (corrupted[errorPos] == '0') ? '1' : '0';
                    cout << "Код с ошибкой в бите " << errorPos + 1 << ": " << corrupted << endl;

                    string decoded = Encoder::hammingDecode(corrupted);
                    cout << "Восстановленные данные: " << decoded << endl;

                    if (decoded == binaryData) {
                        cout << "✓ Данные успешно восстановлены!" << endl;
                    } else {
                        cout << "✗ Ошибка восстановления данных" << endl;
                    }
                }
                break;
            }

            default:
                cout << "Неверный выбор. Пожалуйста, выберите 1-5." << endl;
                break;
        }

        cout << "\nНажмите Enter для продолжения...";
        cin.get();
    }

    return 0;
}