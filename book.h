#ifndef SENECA_BOOK_H
#define SENECA_BOOK_H
#include "mediaItem.h"
namespace seneca {
	class Book : public MediaItem {
		std::string m_author;
		std::string m_country;
		double price;

		//add any constructors that are necessary for your design
		//This class will not offer any public constructors.
		//Add any other private member that is required by your design!

	public:
		void display(std::ostream& out) const override;
		Book* createItem(const std::string& strBook);

	};
}
#endif // !SENECA_BOOK_H
