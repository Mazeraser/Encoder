#include "Encoder.h"
#include <iostream>
#include <algorithm>
#include <queue>
#include <cmath>
#include <iomanip>

using namespace std;

// Конструктор
Encoder::Encoder(const string& text) : phrase(text), cost(0.0) {
    calculateProbabilities();
}

// Вычисление вероятностей символов
void Encoder::calculateProbabilities() {
    probabilities.clear();
    int totalLength = phrase.length();

    for (char c : phrase) {
        probabilities[c]++;
    }

    for (auto& pair : probabilities) {
        pair.second /= totalLength;
    }
}

// Очистка кодов
void Encoder::clearCodes() {
    codes.clear();
    cost = 0.0;
}

// АЛГОРИТМ ХАФФМАНА
struct HuffmanNode {
    char ch;
    double prob;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char c, double p) : ch(c), prob(p), left(nullptr), right(nullptr) {}
    HuffmanNode(double p, HuffmanNode* l, HuffmanNode* r) : ch('\0'), prob(p), left(l), right(r) {}

    ~HuffmanNode() {
        delete left;
        delete right;
    }
};

struct CompareNode {
    bool operator()(HuffmanNode* a, HuffmanNode* b) {
        return a->prob > b->prob;
    }
};

void buildHuffmanCodes(HuffmanNode* root, string code, unordered_map<char, string>& codes) {
    if (!root) return;

    if (root->ch != '\0') {
        codes[root->ch] = code;
    }

    buildHuffmanCodes(root->left, code + "0", codes);
    buildHuffmanCodes(root->right, code + "1", codes);
}

unordered_map<char, string> Encoder::huffman() {
    clearCodes();

    priority_queue<HuffmanNode*, vector<HuffmanNode*>, CompareNode> pq;

    // Создаем узлы для каждого символа
    for (auto& pair : probabilities) {
        pq.push(new HuffmanNode(pair.first, pair.second));
    }

    // Строим дерево Хаффмана
    while (pq.size() > 1) {
        HuffmanNode* left = pq.top(); pq.pop();
        HuffmanNode* right = pq.top(); pq.pop();

        HuffmanNode* parent = new HuffmanNode(left->prob + right->prob, left, right);
        pq.push(parent);
    }

    // Строим коды
    if (!pq.empty()) {
        buildHuffmanCodes(pq.top(), "", codes);
        delete pq.top();
    }

    // Вычисляем стоимость
    for (auto& pair : probabilities) {
        cost += pair.second * codes[pair.first].length();
    }

    return codes;
}

// АЛГОРИТМ ФАНО
void buildFanoCodes(vector<pair<char, double>>& symbols, int start, int end, string code, unordered_map<char, string>& codes) {
    if (start >= end) return;

    if (start == end - 1) {
        codes[symbols[start].first] = code;
        return;
    }

    // Находим точку разделения
    double total = 0;
    for (int i = start; i < end; i++) {
        total += symbols[i].second;
    }

    double half = total / 2;
    double sum = 0;
    int split = start;

    for (int i = start; i < end; i++) {
        if (sum + symbols[i].second <= half) {
            sum += symbols[i].second;
            split = i + 1;
        } else {
            break;
        }
    }

    // Рекурсивно строим коды для двух частей
    buildFanoCodes(symbols, start, split, code + "0", codes);
    buildFanoCodes(symbols, split, end, code + "1", codes);
}

unordered_map<char, string> Encoder::fano() {
    clearCodes();

    vector<pair<char, double>> symbols(probabilities.begin(), probabilities.end());

    // Сортируем по убыванию вероятности
    sort(symbols.begin(), symbols.end(), [](auto& a, auto& b) {
        return a.second > b.second;
    });

    buildFanoCodes(symbols, 0, symbols.size(), "", codes);

    // Вычисляем стоимость
    for (auto& pair : probabilities) {
        cost += pair.second * codes[pair.first].length();
    }

    return codes;
}

// АЛГОРИТМ ШЕННОНА
unordered_map<char, string> Encoder::shannon() {
    clearCodes();

    vector<pair<char, double>> symbols(probabilities.begin(), probabilities.end());

    // Сортируем по убыванию вероятности
    sort(symbols.begin(), symbols.end(), [](auto& a, auto& b) {
        return a.second > b.second;
    });

    double cumulativeProb = 0;

    for (auto& sym : symbols) {
        // Вычисляем длину кода: ceil(log2(1/p))
        int codeLength = ceil(log2(1.0 / sym.second));

        // Преобразуем накопленную вероятность в двоичную дробь
        double cum = cumulativeProb;
        string code = "";

        for (int i = 0; i < codeLength; i++) {
            cum *= 2;
            if (cum >= 1.0) {
                code += "1";
                cum -= 1.0;
            } else {
                code += "0";
            }
        }

        codes[sym.first] = code;
        cumulativeProb += sym.second;
    }

    // Вычисляем стоимость
    for (auto& pair : probabilities) {
        cost += pair.second * codes[pair.first].length();
    }

    return codes;
}

// Кодирование фразы
string Encoder::encodePhrase() {
    string encoded = "";
    for (char c : phrase) {
        if (codes.find(c) != codes.end()) {
            encoded += codes[c];
        }
    }
    return encoded;
}

// Вывод схемы кодирования
void Encoder::printCodingScheme(const string& algorithmName) {
    cout << "Алгоритм: " << algorithmName << endl;
    cout << "Исходная фраза: " << phrase << endl;
    cout << "\nСхема кодирования:" << endl;
    cout << "Символ | Вероятность | Код" << endl;

    for (auto& pair : probabilities) {
        cout << "  '" << pair.first << "'   |    " << fixed << setprecision(3)
             << pair.second << "     | " << codes[pair.first] << endl;
    }

    cout << "\nСтоимость кодирования: " << fixed << setprecision(4) << cost << " бит/символ" << endl;
    cout << "\nЗакодированная фраза: " << encodePhrase() << endl;
}

// АЛГОРИТМ ХЭММИНГА
string Encoder::hammingEncode(const string& binaryData) {
    if (binaryData.length() < 30) {
        cerr << "Ошибка: длина данных должна быть не менее 30 бит" << endl;
        return "";
    }

    // Определяем количество контрольных битов
    int m = binaryData.length(); // информационные биты
    int r = 0;
    while (pow(2, r) < m + r + 1) {
        r++;
    }

    int totalBits = m + r;
    vector<int> hammingCode(totalBits, 0);

    // Заполняем информационные биты
    int dataIndex = 0;
    for (int i = 1; i <= totalBits; i++) {
        // Проверяем, является ли степенью двойки (контрольный бит)
        if ((i & (i - 1)) == 0) {
            continue; // пропускаем контрольные биты
        }
        hammingCode[i - 1] = binaryData[dataIndex++] - '0';
    }

    // Вычисляем контрольные биты
    for (int i = 0; i < r; i++) {
        int parityPos = (1 << i) - 1;
        int parity = 0;

        for (int j = parityPos + 1; j <= totalBits; j++) {
            if (j & (1 << i)) {
                parity ^= hammingCode[j - 1];
            }
        }
        hammingCode[parityPos] = parity;
    }

    // Преобразуем в строку
    string result = "";
    for (int bit : hammingCode) {
        result += to_string(bit);
    }

    return result;
}

string Encoder::hammingDecode(const string& encodedData) {
    int totalBits = encodedData.length();
    int r = 0;
    while (pow(2, r) < totalBits) {
        r++;
    }

    vector<int> received(totalBits);
    for (int i = 0; i < totalBits; i++) {
        received[i] = encodedData[i] - '0';
    }

    // Вычисляем синдром
    int syndrome = 0;
    for (int i = 0; i < r; i++) {
        int parity = 0;
        for (int j = 1; j <= totalBits; j++) {
            if (j & (1 << i)) {
                parity ^= received[j - 1];
            }
        }
        if (parity) {
            syndrome += (1 << i);
        }
    }

    // Исправляем ошибку, если есть
    if (syndrome != 0 && syndrome <= totalBits) {
        cout << "Обнаружена ошибка в бите " << syndrome << ". Исправляем..." << endl;
        received[syndrome - 1] ^= 1;
    }

    // Извлекаем информационные биты
    string result = "";
    for (int i = 1; i <= totalBits; i++) {
        if ((i & (i - 1)) != 0) { // не контрольный бит
            result += to_string(received[i - 1]);
        }
    }

    return result;
}