#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Повертає індекс першого пробілу (або npos)
size_t FindFirstSpace(const string& s) {
    return s.find(' ');
}

// Форматує число: integerPart + optional fractionPart
// - прибирає ведучі нулі в integerPart (залишає "0", якщо результат пустий)
// - обрізає завершаючі нулі в fractionPart; якщо fraction стає пустою — прибирає крапку
string FormatNumber(const string& integerPart, const string& fractionPart) {
    // видаляємо ведучі нулі з цілої частини
    size_t i = 0;
    while (i < integerPart.size() && integerPart[i] == '0') ++i;
    string intP = (i == integerPart.size()) ? string("0") : integerPart.substr(i);

    // обробка дробової частини: обрізаємо нулі справа
    if (fractionPart.empty()) return intP;

    size_t last = fractionPart.size();
    while (last > 0 && fractionPart[last - 1] == '0') --last;
    if (last == 0) return intP;            // дробова стала пустою -> повертаємо тільки цілу
    return intP + "." + fractionPart.substr(0, last);
}

// Обробляє префікс (символи до першого пробілу)
// Проста ітеративна логіка: якщо бачимо цифру — виявляємо всю групу цифр,
// перевіряємо, чи йде за нею ".<цифри>", і форматуємо відповідно
string ProcessPrefix(const string& prefix) {
    string out;
    size_t n = prefix.size();
    size_t pos = 0;

    while (pos < n) {
        if (!isdigit(static_cast<unsigned char>(prefix[pos]))) {
            out.push_back(prefix[pos]);
            ++pos;
            continue;
        }

        // початок групи цифр
        size_t intStart = pos;
        while (pos < n && isdigit(static_cast<unsigned char>(prefix[pos]))) ++pos;
        size_t intEnd = pos; // [intStart, intEnd)

        // перевіряємо, чи є дробова частина формату ".<цифри>"
        if (pos < n && prefix[pos] == '.' && pos + 1 < n && isdigit(static_cast<unsigned char>(prefix[pos + 1]))) {
            // є дробова частина
            ++pos; // пропускаємо '.'
            size_t fracStart = pos;
            while (pos < n && isdigit(static_cast<unsigned char>(prefix[pos]))) ++pos;
            size_t fracEnd = pos; // [fracStart, fracEnd)

            string integerPart = prefix.substr(intStart, intEnd - intStart);
            string fractionPart = prefix.substr(fracStart, fracEnd - fracStart);
            out += FormatNumber(integerPart, fractionPart);
        }
        else {
            // просто цілі числа без крапки
            string integerPart = prefix.substr(intStart, intEnd - intStart);
            out += FormatNumber(integerPart, "");
        }
    }

    return out;
}

int main() {
    string str;
    cout << "Enter string:" << endl;
    getline(cin, str);

    size_t sp = FindFirstSpace(str);
    string prefix = (sp == string::npos) ? str : str.substr(0, sp);
    string suffix = (sp == string::npos) ? string() : str.substr(sp); // з пробілом і далі

    string processed = ProcessPrefix(prefix);
    string result = processed + suffix;

    cout << "Result: " << result << endl;
    return 0;
}
