#ifndef SENECA_MOVIE_H
#define SENECA_MOVIE_H
#include <string>
#include "mediaItem.h"

namespace seneca {
	class Movie : public MediaItem {
		Movie();
		Movie(const std::string& title, const std::string& summary, unsigned short year);
		//add any constructors that are necessary for your design
		//this class will not offer any public constructors
		//add any other private members that is required by your design
	public:
		void display(std::ostream& out) const override;
		static Movie* createItem(const std::string& strMovie);
	};
}
#endif // !SENECA_MOVIE_H
