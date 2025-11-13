/*
Citation and Sources...
Assignment 3
Module: SpellChecker
Filename: spellChecker.cpp
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#define _CRT_SECURE_NO_WARNINGS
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

        while ((pos = text.find(m_badWords[i], pos)) != std::string::npos) {
            text.replace(pos, m_badWords[i].length(), m_goodWords[i]);
            m_replaceCount[i]++;
            pos += m_goodWords[i].length();
        }
    }
}

void SpellChecker::showStatistics(std::ostream& out) const {
    out << "Spellchecker Statistics\n";
    for (int i = 0; i < MAX_WORDS; i++) {
        out << std::setw(15) << std::left << m_badWords[i]
            << ": " << m_replaceCount[i] << " replacements" << std::endl;
    }
}