#ifndef SENECA_TVSHOW_H
#define SENECA_TVSHOW_H
#include <list>
#include "mediaItem.h"

namespace seneca {
	class TvShow : public MediaItem {
		unsigned m_id;
		unsigned m_numEps;
		std::string m_episodes[];

		//add any constructors that are necessary for your design
		//Add any other private member that is required by your design!

	public:
		void display(std::ostream& out) const override;
		TvShow* createItem(const std::string& strShow);

		template<typename Collection_t> 
		void addEpisode(Collection_t& col, const std::string& strEpisode);

		double getEpisodeAverageLength() const;
		std::list<std::string> getLongEpisodes() const;
	};
}

#endif // !SENECA_TVSHOW_H
