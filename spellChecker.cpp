#define CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <sstream>
#include <iomanip>
#include "spellChecker.h"

using namespace std;
using namespace seneca;

SpellChecker::SpellChecker(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw "Bad file name!";
    }

    string bad, good;
    int index = 0;

    while (index < MAX_WORDS && file >> bad >> good) {
        m_badWords[index] = bad;
        m_goodWords[index] = good;
        index++;
    }
}

void SpellChecker::operator()(std::string& text) {
    for (int i = 0; i < MAX_WORDS; i++) {
        size_t pos = 0;

        // Search for the bad word repeatedly in the text
        while ((pos = text.find(m_badWords[i], pos)) != std::string::npos) {
            text.replace(pos, m_badWords[i].length(), m_goodWords[i]);
            m_replaceCount[i]++;   // Count the replacement
            pos += m_goodWords[i].length(); // Move past the replaced word
        }
    }
}

void SpellChecker::showStatistics(std::ostream& out) const {
    out << "Spellchecker Statistics\n";
    for (int i = 0; i < MAX_WORDS; i++) {
        out << std::setw(15) << std::left << m_badWords[i]
            << " : " << m_replaceCount[i] << " replacements" << std::endl;
    }
}