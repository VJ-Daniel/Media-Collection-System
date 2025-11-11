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
