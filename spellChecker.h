/*
Citation and Sources...
Assignment 3
Module: SpellChecker
Filename: spellChecker.h
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_SPELLCHECKER_H
#define SENECA_SPELLCHECKER_H
#include <string>

static const int MAX_WORDS = 6;

namespace seneca {
	class SpellChecker {
		std::string m_badWords[MAX_WORDS];
		std::string m_goodWords[MAX_WORDS];
		size_t m_replaceCount[MAX_WORDS]{};
		//any other member required by your design to accomplish the goals described below.

	public:
		SpellChecker(const char* filename);
		void operator()(std::string& text);
		void showStatistics(std::ostream& out) const;

		//You will have to design a method to remember how many times each bad word has been replaced.

	};
}
#endif // !SENECA_SPELLCHECKER_H
