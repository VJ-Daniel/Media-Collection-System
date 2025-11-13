/*
Citation and Sources...
Assignment 3
Module: Movie
Filename: movie.h
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_MOVIE_H
#define SENECA_MOVIE_H
#include <string>
#include "mediaItem.h"

namespace seneca {
	class Movie : public MediaItem {
		Movie();
		Movie(const std::string& title, unsigned short year, const std::string& summary);
		//add any constructors that are necessary for your design
		//this class will not offer any public constructors
		//add any other private members that is required by your design
	public:
		void display(std::ostream& out) const override;
		static Movie* createItem(const std::string& strMovie);
	};
}
#endif // !SENECA_MOVIE_H
