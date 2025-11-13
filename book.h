/*
Citation and Sources...
Assignment 3
Module: Book
Filename: book.h
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_BOOK_H
#define SENECA_BOOK_H
#include "mediaItem.h"
namespace seneca {
	class Book : public MediaItem {
		std::string m_author;
		char m_country[3];
		double m_price;

		Book();
		Book(const std::string& author, const std::string& title, const char country[3], double price, unsigned short year, const std::string& summary);
		//add any constructors that are necessary for your design
		//this class will not offer any public constructors
		//add any other private members that is required by your design

	public:
		void display(std::ostream& out) const override;
		static Book* createItem(const std::string& strBook);
	};
}
#endif // !SENECA_BOOK_H
