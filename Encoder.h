#ifndef ENCODER_H
#define ENCODER_H

#include <string>
#include <vector>
#include <map>
#include <unordered_map>

struct Symbol {
    char ch;
    double probability;
    std::string code;
};

class Encoder {
private:
    std::string phrase;
    std::map<char, double> probabilities;
    std::unordered_map<char, std::string> codes;
    double cost;

    void calculateProbabilities();
    void clearCodes();

public:
    Encoder(const std::string& text);

    // Алгоритм Хаффмана
    std::unordered_map<char, std::string> huffman();
    double getCost() const { return cost; }

    // Алгоритм Фано
    std::unordered_map<char, std::string> fano();

    // Алгоритм Шеннона
    std::unordered_map<char, std::string> shannon();

    // Закодировать фразу по текущим кодам
    std::string encodePhrase();

    // Получить информацию о кодировании
    void printCodingScheme(const std::string& algorithmName);

    // Статический метод для кода Хэмминга
    static std::string hammingEncode(const std::string& binaryData);
    static std::string hammingDecode(const std::string& encodedData);
};

#endif