#ifndef SENECA_BOOK_H
#define SENECA_BOOK_H
#include "mediaItem.h"
namespace seneca {
	class Book : public MediaItem {
		std::string m_author;
		char m_country[3];
		double m_price;

		//add any constructors that are necessary for your design
		//This class will not offer any public constructors.
		//Add any other private member that is required by your design!
		Book();
		Book(const std::string& author, const std::string& title, const char country[3], double price, unsigned short year, const std::string& summary);

	public:
		void display(std::ostream& out) const override;
		Book* createItem(const std::string& strBook);

	};
}
#endif // !SENECA_BOOK_H
