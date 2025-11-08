#ifndef SENECA_MOVIE_H
#define SENECA_MOVIE_H
#include "mediaItem.h"

namespace seneca {
	class Movie : public MediaItem {
		//add any constructors that are necessary for your design
		//This class will not offer any public constructors.
		//Add any other private member that is required by your design!v
	public:
		void display(std::ostream& out) const override;
		Movie* createItem(const std::string& strMovie);
	};
}
#endif // !SENECA_MOVIE_H
